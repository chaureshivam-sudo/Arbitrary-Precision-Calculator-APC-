#ifndef SUB_H
#define SUB_H

#include "types.h"

int subtraction(Dlist *head1, Dlist *tail1,
                Dlist *head2, Dlist *tail2,
                Dlist **head_res, Dlist **tail_res,
                int *sign);

// int compare_lists(Dlist *head1 , Dlist *head2);

#endif