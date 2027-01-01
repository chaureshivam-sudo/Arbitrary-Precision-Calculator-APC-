#include <stdio.h>
#include <stdlib.h>

#include "mul.h"
#include "common.h"
#include "add.h"



//free temprary DLL
void free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *tail = NULL;
}

//function to multiply first number with one digit
int multiply_digit(Dlist *tail1, int digit, int zeros, Dlist **head, Dlist **tail)
{
    int res;
    int carry = 0;

    Dlist *temp = tail1;

    //if digit is zero, partial product is zero
    if(digit == 0)
    {
        if(insert_first(head, tail, 0) == FAILURE)
        {
            return FAILURE;
        }
        return SUCCESS;
    }

    //multiply first number from right to left
    while (temp != NULL)
    {
        res = (temp->data * digit) + carry;

        //insert calculated digit at beginning
        if(insert_first(head, tail, res % 10) == FAILURE)
        {
            return FAILURE;
        }

        //Calculate carry
        carry = res / 10;

        //move to previous digit
        temp = temp->prev;
    }

    //Insert remaining carry
    if(carry != 0)
    {
        if(insert_first(head, tail, carry) == FAILURE)
        {
            return FAILURE;
        }
    }

    //Add positional zeros at the end
    while(zeros > 0)
    {
        if(insert_last(head, tail, 0) == FAILURE)
        {
            return FAILURE;
        }
        zeros--;
    }
    return SUCCESS;
}

int multiplication(Dlist *tail1, Dlist *tail2,
                   Dlist **head_res, Dlist **tail_res)
{
    // r1: Accumulated result
    Dlist *r1_head = NULL;
    Dlist *r1_tail = NULL;

    // r2: Current partial product
    Dlist *r2_head = NULL;
    Dlist *r2_tail = NULL;

    // r3: Result of addition
    Dlist *r3_head = NULL;
    Dlist *r3_tail = NULL;

    // Traverse second number from right to left
    Dlist *t2 = tail2;

    // Required by the existing addition() function
    int add_sign = 1;

    int zeros = 0;

    *head_res = NULL;
    *tail_res = NULL;

    while(t2 != NULL)
    {
        //Multiply first number by current digit
        if(multiply_digit(tail1, t2->data, zeros, &r2_head, &r2_tail) == FAILURE)
        {
            free_list(&r1_head, &r1_tail);
            free_list(&r2_head, &r2_tail);
            free_list(&r3_head, &r3_tail);

            return FAILURE;
        }

        //only for first digit product becomes r1
        if(r1_head == NULL)
        {
            r1_head = r2_head;
            r1_tail = r2_tail;

            r2_head = NULL;
            r2_tail = NULL;
        }
        else
        {
            if(addition(r1_head, r1_tail,
            r2_head, r2_tail,
            &r3_head, &r3_tail,
            1, 1, &add_sign) == FAILURE)
            {
                free_list(&r1_head,&r1_tail);
                free_list(&r2_head,&r2_tail);
                free_list(&r3_head, &r3_tail);

                return FAILURE;
            }

            //free old r1 and r2
            free_list(&r1_head, &r1_tail);
            free_list(&r2_head, &r2_tail);

            //Addition result: r3 -> r1
            r1_head = r3_head;
            r1_tail = r3_tail;

            r3_head = NULL;
            r3_tail = NULL;
        }

        //Move to previous digit of second no.
        t2 = t2->prev;

        //adding zeros as per increse in position to result
        zeros++;
    }
    //Transfer Result to output
    *head_res = r1_head;
    *tail_res = r1_tail;

    return SUCCESS;
}