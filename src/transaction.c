#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "transaction.h"

Transaction* create_transaction(TransactionType type, const char* desc, double amount) {
    Transaction* new_trans = (Transaction*)malloc(sizeof(Transaction));
    if (!new_trans) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    new_trans->type = type;
    strncpy(new_trans->description, desc, DESC_LEN - 1);
    new_trans->description[DESC_LEN - 1] = '\0';
    new_trans->amount = amount;
    new_trans->is_new = 1;
    new_trans->is_deleted = 0;
    new_trans->next = NULL;
    
    return new_trans;
}

void free_transaction(Transaction* trans) {
    if (trans) {
        free(trans);
    }
}
