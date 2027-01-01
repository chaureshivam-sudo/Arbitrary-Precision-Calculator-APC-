
#include <stdio.h>
#include <stdlib.h>

#include "sub.h"
#include "common.h"

/*
//Compare Two Numbers
int compare_lists(Dlist *head1, Dlist *head2)
{
    int size1 = 0;
    int size2 = 0;

    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    //count length of DLL-->1
    while(temp1 != NULL)
    {
        size1++;
        temp1 = temp1->next;
    }

    //count length of DLL-->2
    while(temp2 != NULL)
    {
        size2++;
        temp2 = temp2->next;
    }

    //compare number of digits
    if(size1 > size2)
    {
        return 1;
    }
    else if(size1 < size2)
    {
        return -1;
    }
    else
    {
        temp1 = head1;
        temp2 = head2;

        while(temp1 != NULL)
        {
            if(temp1->data > temp2->data)
            {
                return 1;
            }

            if (temp1->data < temp2->data)
            {
                return -1;
            }
            temp1 = temp1->next;
            temp2 = temp2->next;
        }
        return 0;
    }
}  
*/

int subtraction(Dlist *head1, Dlist *tail1,
                Dlist *head2, Dlist *tail2,
                Dlist **head_res, Dlist **tail_res,
                int *sign)
{
    int res;
    int borrow = 0;
    int cmp;

    Dlist *T1 = tail1;
    Dlist *T2 = tail2;

    // Find which number is greater
    cmp = compare_lists(head1, head2);

    //Both numbers are Equal
    if(cmp == 0)
    {
        *sign = 1;

        if(insert_first(head_res, tail_res, 0) == FAILURE)
        {
            return FAILURE;
        }
        return SUCCESS;
    }

    //If second number is greater, swap the tail pointers
    if(cmp < 0)
    {
        *sign = -1;

        Dlist *temp = T1;
        T1 = T2;
        T2 = temp;

    }
    //1st num is greater
    else
    {
        *sign = 1;
    }

    //perform Substraction from right to left
    while(T1 != NULL)
    {
        //Substract previuos Borrow
        res= T1->data - borrow;

        //checking if second no has digits remaining
        if(T2 != NULL)
        {
            //check if borrowing is reqrd
            if(res < T2->data)
            {
                res = res + 10;
                borrow = 1;
            }
            else
            {
                borrow=0;
            }

            //substract second numbers digit
            res = res - T2->data;

            //move to the previous digit of the second number
            T2 = T2->prev;
        }
        else
        {
            if(res < 0)
            {
                res = res + 10;
                borrow = 1;
            }
            else
            {
                borrow = 0;
            }
        }
        // Insert the result digit at the beginning
        if(insert_first(head_res, tail_res, res) == FAILURE)
            return FAILURE;

        T1 = T1->prev;
    }

    //remove leading zeros from result
    while(*head_res != NULL &&
          (*head_res)->data == 0 &&
          (*head_res)->next != NULL)
    {
        Dlist *temp = *head_res;

        *head_res = (*head_res)->next;
        (*head_res)->prev = NULL;

        free(temp);
    }

    return SUCCESS;
}
