#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_handler.h"
#include "transaction.h"
#include "list.h"

Transaction* load_from_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }
    
    Transaction* head = NULL;
    char line[256];
    char type_str[10];
    char description[DESC_LEN];
    double amount;
    
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '#') continue;
        
        if (sscanf(line, "%[^|]|%[^|]|%lf", type_str, description, &amount) == 3) {
            TransactionType type;
            if (strcmp(type_str, "INC") == 0) {
                type = INCOME;
            } else if (strcmp(type_str, "EXP") == 0) {
                type = EXPENSE;
                amount = -amount;
            } else {
                continue;
            }
            
            Transaction* new_trans = create_transaction(type, description, amount);
            if (new_trans) {
                new_trans->is_new = 0;
                new_trans->is_deleted = 0;
                head = insert_transaction(head, new_trans, get_list_size(head) + 1);
            }
        }
    }
    
    fclose(file);
    return head;
}

int save_to_file(const char* filename, Transaction* head) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Cannot open file for writing!\n");
        return 0;
    }
    
    fprintf(file, "# Format: TYPE|DESCRIPTION|AMOUNT\n");
    fprintf(file, "# TYPE: INC (Income) or EXP (Expense)\n");
    fprintf(file, "# AMOUNT: Positive decimal number\n\n");
    
    Transaction* current = head;
    while (current) {
        if (!current->is_deleted) {
            if (current->type == INCOME) {
                fprintf(file, "INC|%s|%.2f\n", current->description, current->amount);
            } else {
                fprintf(file, "EXP|%s|%.2f\n", current->description, current->amount);
            }
        }
        current = current->next;
    }
    
    fclose(file);
    return 1;
}

int file_exists(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}
