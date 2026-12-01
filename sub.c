#include "apc.h"

int borrow(node *ptr)
{
    if(ptr==NULL)
        return 0;
    if(ptr->data>0)
    {
        (ptr->data)--;
        return 10;
    }
    else
    {
        int rec=borrow(ptr->prev);
        ptr->data=--rec;
        return 10;
    }
}
void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    // printf("Entered subtraction\n");
    if(tail1==NULL)
    {
        while(tail2!=NULL)
        {
            insert_first(headR, tailR, tail2->data);
            tail2=tail2->prev;
        }
        return;
    }
    if(tail2==NULL)
    {
        while(tail1!=NULL)
        {
            insert_first(headR, tailR, tail1->data);
            tail1=tail1->prev;
        }
        return;
    }

    while(tail1)
    {
        int val=0;
        if(tail2==NULL)
            insert_first(headR, tailR, tail1->data);
        else
        {
            if(tail2->data > tail1->data)
            {
                tail1->data=tail1->data+borrow(tail1->prev);
            }
            insert_first(headR, tailR, tail1->data-tail2->data);
            tail2=tail2->prev;
        }
        tail1=tail1->prev;
    }
}