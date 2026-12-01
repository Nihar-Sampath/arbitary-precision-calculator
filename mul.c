#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    if(tail1==NULL || tail2==NULL)
    {
        insert_first(headR, tailR, 0);
        return;
    }
    node *current_tail=NULL;
    node *temp2=tail2;

    while(temp2)
    {
        node *temp1=tail1;
        node *res_ptr=current_tail;
        int carry=0;

        while(temp1!=NULL || carry!=0)
        {
            int mul=carry;
            if(temp1!=NULL)
            {
                mul+=(temp1->data)*(temp2->data);
                temp1=temp1->prev;
            }

            if(res_ptr==NULL)
            {
                insert_first(headR, tailR, mul%10);
                carry=mul/10;

                if(current_tail==NULL)
                    current_tail=*tailR;
                res_ptr=*headR;
            }
            else
            {
                int total=(res_ptr->data)+mul;
                res_ptr->data=total%10;
                carry=total/10;
            }
            res_ptr=res_ptr->prev;
        }

        if(current_tail!=NULL)
            current_tail=current_tail->prev;
        temp2=temp2->prev;
    }
} 