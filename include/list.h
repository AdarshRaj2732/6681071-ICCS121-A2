#ifndef LIST_H
#define LIST_H

#include "transaction.h"

Transaction* insert_transaction(Transaction* head, Transaction* new_trans, int position);
Transaction* delete_transaction(Transaction* head, int position, int* deleted);
void print_transactions(Transaction* head);
double calculate_balance(Transaction* head);
int get_list_size(Transaction* head);
void free_all_transactions(Transaction* head);
Transaction* get_transaction_at(Transaction* head, int position);

#endif
