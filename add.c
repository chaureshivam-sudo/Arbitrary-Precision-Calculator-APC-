#include <stdio.h>
#include <stdlib.h>

#include "common.h"
#include "add.h"
#include "sub.h"


//Insert result digit at begginning
// int insert_first(Dlist **head, Dlist **tail, int data)
// {
//     Dlist *new = malloc(sizeof(Dlist));
    
//     if(new == NULL)
//     {
//         return FAILURE;
//     }

//     new->data = data;
//     new->prev = NULL;
//     new->next = *head;

//     if(*head == NULL)
//     {
//         *head = new;
//         *tail = new;
//     }
//     else
//     {
//         (*head)->prev = new;
//         *head = new;
//     }
//     return SUCCESS;
// }

//Addition Operation
int addition(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **head_res, Dlist **tail_res,
             int sign1, int sign2, int *result_sign)
{
    int res;
    int carry = 0;

    Dlist *T1 = tail1 ;
    Dlist *T2 = tail2 ;

    /*
    while(T1 != NULL || T2 != NULL)
    {
        res = 0;

        if(T1 != NULL)
            res = res + T1->data;

        if(T2 != NULL)
            res = res + T2->data;

        // Add previous carry
        res = res + carry;

        // Reset carry
        carry = 0;

        // Check carry condition
        if(res >= 10)
        {
            res = res % 10;
            carry = 1;
        }

        // Insert result at beginning
        if(insert_first(head_res, tail_res, res) == FAILURE)
        {
            return FAILURE;
        }

        // Move backwards
        if(T1 != NULL)
            T1 = T1->prev;

        if(T2 != NULL)
            T2 = T2->prev;
    }

    // Handle remaining carry
    if(carry == 1)
    {
        if(insert_first(head_res, tail_res, carry) == FAILURE)
        {
            return FAILURE;
        }
    }
        */
    
    //CASE 1 -> Both no. have same sign
    if(sign1 == sign2)
    {
        *result_sign = sign1;     //any sign same will get any one of them

        while(T1 != NULL || T2 != NULL)
        {
            res = 0;            //making res again to 0 for next iteration

            if(T1 != NULL)      //untill end of operand 1
            {
                res = res + T1->data;
            }
            if(T2 != NULL)      //until end of OP2
            {
                res = res + T2->data;            
            }
            
            //add previous carry
            res = res + carry;
            
            //reset carry
            carry = 0;

            //Check carry condition
            if(res >= 10)
            {
                res = res % 10;
                carry = 1; 
            }

            //insert result at beggining
            if(insert_first(head_res, tail_res, res) == FAILURE)
            {
                return FAILURE;
            }
            //move backwards
            if(T1 != NULL)
            {
                T1 = T1->prev;
            }
            if(T2 != NULL)
            {
                T2 = T2->prev;
            }
        }
        //handels remaining carry
        if(carry == 1)
        {
            if(insert_first(head_res, tail_res, carry) == FAILURE)
            {
                return FAILURE;
            }
        }
        return SUCCESS;
    }  
    //CASE 2 -> Both No have diff signs 
    else
    {
        //positive - Negative
        if(sign1 == 1)
        {
            if(subtraction(head1, tail1, head2, tail2, head_res, tail_res, result_sign) == FAILURE)
            {
                return FAILURE;
            }
        }
        //Negative + Positive
        else
        {
            if(subtraction(head2, tail2, head1, tail1, head_res, tail_res, result_sign) == FAILURE)
            {
                return FAILURE;
            }
        }
        return SUCCESS;
    }
}