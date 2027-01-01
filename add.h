
#ifndef ADD_H
#define ADD_H

#include "types.h"

int addition(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **head_res, Dlist **tail_res,
             int sign1, int sign2, int *result_sign);

#endif
