#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "transaction.h"
#include "list.h"
#include "file_handler.h"

#define MAX_INPUT 256

void print_welcome() {
    printf("\n========================================\n");
    printf("  Welcome to Personal Finance Tracker!\n");
    printf("========================================\n\n");
}

void print_menu() {
    printf("\nAvailable Commands:\n");
    printf("  add income    - Add an income transaction\n");
    printf("  add expense   - Add an expense transaction\n");
    printf("  delete <pos>  - Delete transaction at position\n");
    printf("  print         - Display all transactions\n");
    printf("  quit          - Save and exit\n");
    printf("\n");
}

void print_balance_status(double balance) {
    printf("\nCurrent Balance: $%.2f\n", balance);
    if (balance < 0) {
        printf("Budget Status: Over Budget!\n");
    } else {
        printf("Budget Status: Within Budget\n");
    }
}

int is_number(const char* str) {
    if (!str || *str == '\0') return 0;
    
    int dot_count = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] == '.') {
            dot_count++;
            if (dot_count > 1) return 0;
        } else if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

double get_positive_amount(const char* prompt) {
    char input[MAX_INPUT];
    double amount;
    
    while (1) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin)) {
            input[strcspn(input, "\n")] = 0;
            
            if (is_number(input)) {
                amount = atof(input);
                if (amount > 0) {
                    return amount;
                } else {
                    printf("Error: Amount must be positive. Please try again.\n");
                }
            } else {
                printf("Error: Invalid input. Please enter a valid number.\n");
            }
        }
    }
}

void add_transaction(Transaction** head, TransactionType type) {
    char description[DESC_LEN];
    double amount;
    char input[MAX_INPUT];
    
    printf("Enter %s description: ", (type == INCOME) ? "income" : "expense");
    if (fgets(description, sizeof(description), stdin)) {
        description[strcspn(description, "\n")] = 0;
    }
    
    amount = get_positive_amount("Enter amount: ");
    
    Transaction* new_trans = create_transaction(type, description, amount);
    if (!new_trans) return;
    
    int list_size = get_list_size(*head);
    int position;
    
    if (list_size == 0) {
        position = 1;
    } else {
        printf("Insert at position (1-%d, or %d for end): ", list_size + 1, list_size + 1);
        if (fgets(input, sizeof(input), stdin)) {
            input[strcspn(input, "\n")] = 0;
            if (is_number(input)) {
                position = atoi(input);
                if (position < 1) position = 1;
                if (position > list_size + 1) position = list_size + 1;
            } else {
                position = list_size + 1;
            }
        } else {
            position = list_size + 1;
        }
    }
    
    *head = insert_transaction(*head, new_trans, position);
    
    printf("\n%s added at position %d.\n", 
           (type == INCOME) ? "Income" : "Expense", position);
    
    double balance = calculate_balance(*head);
    print_balance_status(balance);
}

void delete_transaction_cmd(Transaction** head) {
    if (!*head) {
        printf("No transactions to delete.\n");
        return;
    }
    
    char input[MAX_INPUT];
    int position;
    
    printf("Enter position to delete: ");
    if (fgets(input, sizeof(input), stdin)) {
        input[strcspn(input, "\n")] = 0;
        
        if (is_number(input)) {
            position = atoi(input);
            int size = get_list_size(*head);
            
            if (position < 1 || position > size) {
                printf("Error: Invalid position. Please enter a number between 1 and %d.\n", size);
                return;
            }
            
            Transaction* to_delete = get_transaction_at(*head, position);
            if (to_delete) {
                to_delete->is_deleted = 1;
                printf("Transaction at position %d marked for deletion.\n", position);
                
                double balance = calculate_balance(*head);
                print_balance_status(balance);
            }
        } else {
            printf("Error: Invalid input. Please enter a valid number.\n");
        }
    }
}

void cleanup_deleted_transactions(Transaction** head) {
    Transaction* current = *head;
    Transaction* prev = NULL;
    
    while (current) {
        if (current->is_deleted) {
            Transaction* to_delete = current;
            if (prev) {
                prev->next = current->next;
                current = current->next;
            } else {
                *head = current->next;
                current = *head;
            }
            free_transaction(to_delete);
        } else {
            prev = current;
            current = current->next;
        }
    }
}

int main() {
    Transaction* head = NULL;
    char input[MAX_INPUT];
    
    print_welcome();
    
    if (file_exists("logs/transaction_log.txt")) {
        char choice[10];
        printf("Would you like to resume your previous session? (y/n): ");
        if (fgets(choice, sizeof(choice), stdin)) {
            choice[strcspn(choice, "\n")] = 0;
            if (tolower(choice[0]) == 'y') {
                printf("\nResuming from last session...\n");
                head = load_from_file("logs/transaction_log.txt");
                if (head) {
                    printf("Previous transactions loaded.\n");
                    double balance = calculate_balance(head);
                    print_balance_status(balance);
                } else {
                    printf("No valid transactions found in log file.\n");
                }
            } else {
                printf("Starting new session...\n");
            }
        }
    } else {
        printf("No previous session found. Starting new session...\n");
    }
    
    print_menu();
    
    while (1) {
        printf("\nEnter command: ");
        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        
        input[strcspn(input, "\n")] = 0;
        
        if (strncmp(input, "add income", 10) == 0) {
            add_transaction(&head, INCOME);
        } 
        else if (strncmp(input, "add expense", 11) == 0) {
            add_transaction(&head, EXPENSE);
        }
        else if (strncmp(input, "delete", 6) == 0) {
            delete_transaction_cmd(&head);
        }
        else if (strcmp(input, "print") == 0) {
            print_transactions(head);
            double balance = calculate_balance(head);
            print_balance_status(balance);
        }
        else if (strcmp(input, "quit") == 0) {
            printf("\nSaving transactions to file...\n");
            cleanup_deleted_transactions(&head);
            
            if (save_to_file("logs/transaction_log.txt", head)) {
                printf("Transactions saved successfully.\n");
            } else {
                printf("Error saving transactions.\n");
            }
            
            printf("Done. Exiting program.\n");
            break;
        }
        else {
            printf("Unknown command. Please use: add income, add expense, delete <pos>, print, or quit\n");
        }
    }
    
    free_all_transactions(head);
    return 0;
}
