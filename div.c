
#include <stdlib.h>
#include "div.h"
#include "common.h"
#include "sub.h"

// Free all nodes of a linked list 
void free_div_list(Dlist **head, Dlist **tail)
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

// Remove leading zeros 
void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    if (*head == NULL)
        *tail = NULL;
}

// Check whether divisor is zero 
int is_zero(Dlist *head)
{
    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

// Division function 
int division(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **head_res, Dlist **tail_res)
{
    Dlist *r_head = NULL;
    Dlist *r_tail = NULL;

    Dlist *temp = head1;

    Dlist *new_head = NULL;
    Dlist *new_tail = NULL;

    int count;
    int sign;
    int cmp;

    // Initialize quotient list 
    *head_res = NULL;
    *tail_res = NULL;

    // Check division by zero 
    if (is_zero(head2))
        return FAILURE;

    // Process dividend digits one by one 
    while (temp != NULL)
    {
        // Bring down the next dividend digit 
        if (insert_last(&r_head, &r_tail, temp->data) == FAILURE)
        {
            free_div_list(&r_head, &r_tail);
            free_div_list(head_res, tail_res);
            return FAILURE;
        }

        // Remove unnecessary leading zeros 
        remove_leading_zeros(&r_head, &r_tail);

        // Initialize quotient digit count 
        count = 0;

        // Compare remainder with divisor 
        cmp = compare_lists(r_head, head2);

        while (cmp >= 0)
        {
            new_head = NULL;
            new_tail = NULL;

            // Subtract divisor from remainder 
            if (subtraction(r_head, r_tail,
                            head2, tail2,
                            &new_head, &new_tail,
                            &sign) == FAILURE)
            {
                free_div_list(&r_head, &r_tail);
                free_div_list(&new_head, &new_tail);
                free_div_list(head_res, tail_res);
                return FAILURE;
            }

            // Free old remainder 
            free_div_list(&r_head, &r_tail);

            // Transfer new remainder 
            r_head = new_head;
            r_tail = new_tail;

            new_head = NULL;
            new_tail = NULL;

            // Increase quotient digit count 
            count++;

            // Remove leading zeros 
            remove_leading_zeros(&r_head, &r_tail);

            // Compare updated remainder again 
            cmp = compare_lists(r_head, head2);
        }

        // Insert quotient digit 
        if (insert_last(head_res, tail_res, count) == FAILURE)
        {
            free_div_list(&r_head, &r_tail);
            free_div_list(head_res, tail_res);
            return FAILURE;
        }

        // Move to next dividend digit 
        temp = temp->next;
    }

    // Remove leading zeros from quotient 
    remove_leading_zeros(head_res, tail_res);

    // Free temporary remainder list 
    free_div_list(&r_head, &r_tail);

    return SUCCESS;
}
