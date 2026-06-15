#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "transaction.h"

Transaction* load_from_file(const char* filename);
int save_to_file(const char* filename, Transaction* head);
int file_exists(const char* filename);

#endif
