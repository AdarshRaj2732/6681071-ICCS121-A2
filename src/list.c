#include <stdio.h>
#include <stdlib.h>
#include "list.h"
#include "transaction.h"

Transaction* insert_transaction(Transaction* head, Transaction* new_trans, int position) {
    if (!new_trans) return head;
    
    if (position <= 1) {
        new_trans->next = head;
        return new_trans;
    }
    
    Transaction* current = head;
    int index = 1;
    
    while (current && index < position - 1) {
        current = current->next;
        index++;
    }
    
    if (current) {
        new_trans->next = current->next;
        current->next = new_trans;
    } else {
        if (!head) {
            return new_trans;
        }
        current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = new_trans;
    }
    
    return head;
}

Transaction* delete_transaction(Transaction* head, int position, int* deleted) {
    if (!head) {
        *deleted = 0;
        return NULL;
    }
    
    if (position <= 1) {
        Transaction* temp = head;
        head = head->next;
        free_transaction(temp);
        *deleted = 1;
        return head;
    }
    
    Transaction* current = head;
    int index = 1;
    
    while (current->next && index < position - 1) {
        current = current->next;
        index++;
    }
    
    if (current->next) {
        Transaction* to_delete = current->next;
        current->next = to_delete->next;
        free_transaction(to_delete);
        *deleted = 1;
    } else {
        *deleted = 0;
    }
    
    return head;
}

void print_transactions(Transaction* head) {
    if (!head) {
        printf("\n[ No transactions found ]\n");
        return;
    }
    
    printf("\n[ Transactions ]\n");
    int index = 1;
    Transaction* current = head;
    
    while (current) {
        printf("%d. %-20s ", index, current->description);
        
        if (current->type == INCOME) {
            printf("+%.2f     ", current->amount);
        } else {
            printf("-%.2f     ", current->amount);
        }
        
        if (current->is_deleted) {
            printf("--- d");
        } else if (current->is_new) {
            printf("+++ i");
        } else {
            printf("(saved)");
        }
        printf("\n");
        
        current = current->next;
        index++;
    }
}

double calculate_balance(Transaction* head) {
    double balance = 0.0;
    Transaction* current = head;
    
    while (current) {
        if (!current->is_deleted) {
            if (current->type == INCOME) {
                balance += current->amount;
            } else {
                balance -= current->amount;
            }
        }
        current = current->next;
    }
    
    return balance;
}

int get_list_size(Transaction* head) {
    int size = 0;
    Transaction* current = head;
    
    while (current) {
        size++;
        current = current->next;
    }
    
    return size;
}

void free_all_transactions(Transaction* head) {
    Transaction* current = head;
    while (current) {
        Transaction* temp = current;
        current = current->next;
        free_transaction(temp);
    }
}

Transaction* get_transaction_at(Transaction* head, int position) {
    Transaction* current = head;
    int index = 1;
    
    while (current && index < position) {
        current = current->next;
        index++;
    }
    
    return current;
}
