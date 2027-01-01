#include <stdio.h>

#include "types.h"
#include "common.h"
#include "add.h"
#include "sub.h"
#include "mul.h"
#include "div.h"

int main(int argc, char *argv[])
{
    // Operand 1
    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;

    // Operand 2
    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;

    // Result
    Dlist *head_res = NULL;
    Dlist *tail_res = NULL;

    int sign1 = 1;
    int sign2 = 1;
    int result_sign = 1;
    int sub_sign = 1;

    int start1 = 0;
    int start2 = 0;

    // Check command line arguments
    if(argc != 4)
    {
        printf("ERROR: ./a.out num1 operator num2\n");
        return FAILURE;
    }

    //Extract sign of first operand
    if(argv[1][0] == '-')
    {
        sign1 = -1;
        start1 = 1;
    }
    else if(argv[1][0] == '+')
    {
        start1 = 1;
    }


    //Extract sign of second operand
    if(argv[3][0] == '-')
    {
        sign2 = -1;
        start2 = 1;
    }
    else if(argv[3][0] == '+')
    {
        start2 = 1;
    }


    // Validate first operand
    if(validate_number(argv[1] + start1) == FAILURE)
    { 
        printf("Invalid first operand\n");
        return FAILURE;
    }

    // Validate second operand
    if(validate_number(argv[3] + start2) == FAILURE)
    {
        printf("Invalid second operand\n");
        return FAILURE;
    }

    // Validate operator
    if(argv[2][1] != '\0')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    // Convert first operand into DLL(skip sign thats whyfrom start1)
    for(int i = start1; argv[1][i] != '\0'; i++)
    {
        int digit = argv[1][i] - '0';

        if(insert_last(&head1, &tail1, digit) == FAILURE)
        {
            printf("Memory allocation failed\n");
            return FAILURE;
        }
    }

    // Convert second operand into DLL
    for(int i = start2; argv[3][i] != '\0'; i++)
    {
        int digit = argv[3][i] - '0';

        if(insert_last(&head2, &tail2, digit) == FAILURE)
        {
            printf("Memory allocation failed\n");
            return FAILURE;
        }
    }

    printf("Result: ");

    // Select operation
    switch(argv[2][0])
    {
        case '+':

            if(addition(head1, tail1, head2, tail2, &head_res, &tail_res, sign1, sign2, &result_sign) == FAILURE)
            {
                printf("Addition failed\n");
                return FAILURE;
            }
            // if(result_sign == -1 && head_res->data !=0)
            // {
            //     printf("-");
            // }

        break;

        case '-':

            if(addition(head1, tail1, head2, tail2,
                &head_res, &tail_res,
                sign1, -sign2, &result_sign) == FAILURE)
            {
                printf("Subtraction failed\n");
                return FAILURE;
            }

        break;   
        
        case 'x':
        case '*':

            if(multiplication(tail1, tail2,
                              &head_res, &tail_res) == FAILURE)
            {
                printf("Multiplication failed\n");
                return FAILURE;
            }

            result_sign = sign1 * sign2;

            break;

        case '/':
            if(division(head1, tail1, head2, tail2, &head_res, &tail_res) == FAILURE)
            {
                printf("Division Failed.!!\n");
                return FAILURE;
            }
             
            result_sign = sign1 * sign2;
            break;

        default:

            printf("Invalid operator\n");
            return FAILURE;
    }

    if(result_sign == -1 && head_res->data !=0)
    {
        printf("-");
    }

    // Print result
    print_list(head_res);
    printf("\n");

    return SUCCESS;
}
