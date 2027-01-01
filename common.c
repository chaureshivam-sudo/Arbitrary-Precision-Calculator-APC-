#include <stdio.h>
#include <stdlib.h>

#include "common.h"

//validating string contains only digits
int validate_number(const char *str)
{
    int i=0;

    if(str == NULL || str[0] == '\0')
    {
        return FAILURE;
    }

    while(str[i] != '\0')
    {
        if(str[i] < '0' || str[i] > '9')
        {
            return FAILURE;
        }
        i++;
    }
    return SUCCESS;
}

//atoi manual function
int my_atoi(const char *str, int *result)
{
    int num=0;
    int i=0;

    if(validate_number(str) == FAILURE || result == NULL)
    {
        return FAILURE;
    }

    while(str[i] != '\0')
    {
        int digit = str[i] - '0';
        num = num * 10 + digit;

        i++;
    }
    *result = num;

    return SUCCESS;
}

//Insert node at last position
int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));

    if(new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->prev = *tail; 
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }
    return SUCCESS;
}

//Insert result digit at begginning
int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    
    if(new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }
    return SUCCESS;
}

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
    /*
    return 1 --> First operand is Greater
    return -1 -->Second number is Greater
    return 0 -->Both Numbers are equal
    */
}  

//print Linked List
void print_list(Dlist *head)
{
    while(head != NULL)
    {
        printf("%d",head->data);
        head = head->next;
    }
}