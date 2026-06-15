
#ifndef TRANSACTION_H
#define TRANSACTION_H

#define DESC_LEN 100

typedef enum {
    INCOME,
    EXPENSE
} TransactionType;

typedef struct Transaction {
    TransactionType type;
    char description[DESC_LEN];
    double amount;
    int is_new;
    int is_deleted;
    struct Transaction* next;
} Transaction;

Transaction* create_transaction(TransactionType type, const char* desc, double amount);
void free_transaction(Transaction* trans);

#endif
