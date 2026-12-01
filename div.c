#include "apc.h"

#define PRECISION 7

/* how many times den fits in cur (0..9); cur becomes the remainder */
static int divide_step(node **ch, node **ct, node *dhead, node *dtail)
{
    int count = 0;
    /* your compare_list: 1 = cur bigger, 0 = cur smaller, 2 = equal */
    while (compare_list(*ch, dhead) != 0)           /* cur >= den */
    {
        node *rh = NULL, *rt = NULL;
        subtraction(*ct, dtail, &rh, &rt);          /* new list = cur - den */
        delete_list(ch, ct);                        /* old cur is garbage now */
        remove_pre_zeros(&rh, &rt);
        if (rh->data == 0 && rh->next == NULL)      /* result is 0 -> empty list */
        {
            delete_list(&rh, &rt);
        }
        *ch = rh;
        *ct = rt;
        count++;
    }
    return count;
}

void division(node *head1, node *tail1, node *head2, node *tail2, node **headR, node **tailR)
{
    (void)tail1;
    
    if (head2 == NULL) { printf("Error: division by zero\n"); exit(0); }
    if (head1 == NULL) { insert_last(headR, tailR, 0); return; }

    node *chead = NULL, *ctail = NULL;
    int q;

    for (node *t = head1; t; t = t->next)
    {
        if (!(chead == NULL && t->data == 0))
            insert_last(&chead, &ctail, t->data);
        q = divide_step(&chead, &ctail, head2, tail2);
        insert_last(headR, tailR, q);
    }

    while (*headR != *tailR && (*headR)->data == 0)
        remove_pre_zeros(headR, tailR);

    if (chead != NULL)
    {
        insert_last(headR, tailR, -1);
        
        for (int i = 0; i < PRECISION && chead != NULL; i++)
        {
            insert_last(&chead, &ctail, 0);
            q = divide_step(&chead, &ctail, head2, tail2);
            insert_last(headR, tailR, q);
        }
    }
    delete_list(&chead, &ctail);
}





// #include "apc.h"

// // Helper function to shift a linked list window left by multiplying it by 10 (adds a trailing zero)
// void shift_left_ten(node **head, node **tail)
// {
//     // If the list is empty or just a single 0, no structural change is needed
//     if (*head == NULL || ((*head)->data == 0 && (*head)->next == NULL))
//     {
//         return; 
//     }
//     insert_last(head, tail, 0); 
// }

// void division(node **head1, node **tail1, node *head2, node *tail2, node **headR, node **tailR)
// {
//     // 1. Division by Zero validation
//     if (head2 == NULL || (head2->data == 0 && head2->next == NULL))
//     {
//         printf("Division not possible with 0\n");
//         exit(0);
//     }

//     // 2. Base case: If entire Numerator < Denominator, Quotient is structurally 0
//     if (compare_list(*head1, head2) == 0)
//     {
//         insert_first(headR, tailR, 0);
//         return;
//     }

//     // This list holds our active sliding window from the numerator
//     node *current_dividend_head = NULL;
//     node *current_dividend_tail = NULL;
    
//     // Start processing digit-by-digit from the head of your numerator list
//     node *curr_num_digit = *head1;

//     while (curr_num_digit != NULL)
//     {
//         // Step A: Shift our window left (multiply current window contents by 10)
//         shift_left_ten(&current_dividend_head, &current_dividend_tail);
        
//         // Clean leading zeros from previous window calculations to keep comparing_list precise
//         while (current_dividend_head && current_dividend_head->data == 0 && current_dividend_head->next != NULL)
//         {
//             node *temp = current_dividend_head;
//             current_dividend_head = current_dividend_head->next;
//             current_dividend_head->prev = NULL;
//             free(temp); 
//         }

//         // Step B: Append the current numerator digit to our working window
//         if (current_dividend_tail && current_dividend_tail->data == 0 && current_dividend_head == current_dividend_tail)
//             current_dividend_tail->data = curr_num_digit->data;
//         else
//             insert_last(&current_dividend_head, &current_dividend_tail, curr_num_digit->data);

//         // Step C: Count how many times the divisor fits into our active window
//         int quotient_digit = 0;
        
//         // Loop runs a maximum of 9 times per numerator digit
//         while (compare_list(current_dividend_head, head2) != 0)
//         {
//             node *sub_res_head = NULL;
//             node *sub_res_tail = NULL;
            
//             // Subtract divisor from our sliding window copy
//             subtraction(current_dividend_tail, tail2, &sub_res_head, &sub_res_tail);
            
//             // Wipe out old window state and assign the remaining value
//             delete_list(&current_dividend_head, &current_dividend_tail);
//             current_dividend_head = sub_res_head;
//             current_dividend_tail = sub_res_tail;
            
//             quotient_digit++;
//         }

//         // Step D: Write the calculated single digit into our result list
//         insert_last(headR, tailR, quotient_digit);

//         // Slide forward to the next node in your numerator
//         curr_num_digit = curr_num_digit->next;
//     }

//     // Step E: Clean up leading zeros that naturally compiled into the Quotient result (e.g., 004 -> 4)
//     while (*headR && (*headR)->data == 0 && (*headR)->next != NULL)
//     {
//         node *temp = *headR;
//         *headR = (*headR)->next;
//         (*headR)->prev = NULL;
//         free(temp);
//     }
    
//     // Free the remaining content left over inside our active sliding window (this is your Modulo/Remainder!)
//     delete_list(&current_dividend_head, &current_dividend_tail);
// }









// // void division(node **head1, node **tail1, node *head2, node *tail2, node **headR, node **tailR)
// // {
// //     printf("Entered division\n");
// //     if(head2==NULL)
// //     {
// //         printf("Division not possible with 0\n");
// //         exit(0);
// //     }

// //     int run=comparing_list(*head1, head2);
// //     if(run==0)
// //         return;
// //     // Loop continues if numerator > denominator (1) OR numerator == denominator (2)
// //     while(run)
// //     {
// //         printf("Entered while loop\n");
// //         node *temph = NULL, *tempt = NULL;
        
// //         // Run your subtraction using the double pointers
// //         subtraction(*tail1, tail2, &temph, &tempt);
        
// //         // Add 1 to your quotient accumulator
// //         increment_one(headR, tailR);
        
// //         // Safely wipe out the old processed numerator layer
// //         delete_list(head1, tail1);
        
// //         // Update the caller's actual pointers to the new remaining value
// //         *head1 = temph;
// //         *tail1 = tempt;

// //         run=comparing_list(*head1, head2);
// //     }
// // }