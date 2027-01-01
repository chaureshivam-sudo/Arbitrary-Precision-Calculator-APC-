#ifndef COMMON_H
#define COMMON_H

#include "types.h"

int validate_number(const char *str);

int my_atoi(const char *str, int *result);

int insert_last(Dlist **head, Dlist **tail, int data);

int insert_first(Dlist **head, Dlist **tail, int data);

int compare_lists(Dlist *head1, Dlist *head2);

void print_list(Dlist *head);


#endif