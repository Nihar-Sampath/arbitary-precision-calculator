#include "apc.h"

// Function definitions

int insert_first(node **head, node **tail, int data)
{
    node *newnode = malloc(sizeof(node));
    newnode->data=data;
    newnode->prev=NULL;
    if(*head==NULL)
    {
        newnode->next=NULL;
        *head=*tail=newnode;
    }
    else
    {
        newnode->next=*head;
        (*head)->prev=newnode;
        *head=newnode;
    }
    return SUCCESS;
}

int insert_at_pos(node **head, node **tail, int pos, int data)
{
    if(*head == NULL || pos <= 0)
        return insert_first(head, tail, data);

    node *p = *head;
    for(int i = 0; i < pos && p; i++)
        p = p->next;

    if(p == NULL)                       /* pos >= length: append */
        return insert_last(head, tail, data);

    node *newnode = malloc(sizeof(node));
    newnode->data = data;
    newnode->next = p;                  /* new node goes just before p */
    newnode->prev = p->prev;
    p->prev->next = newnode;            /* p->prev exists because pos > 0 */
    p->prev = newnode;
    return SUCCESS;
}

int insert_last(node **head, node **tail, int data)
{
    node *newnode=malloc(sizeof(node));
    newnode->data=data;
    newnode->next=NULL;

    if(*head==NULL)
    {
        newnode->prev=NULL;
        *head=*tail=newnode;
    }
    else
    {
        newnode->prev=*tail;
        (*tail)->next=newnode;
        *tail=newnode;
    }
    // printf("%d - newnode ->data inserted successfully\n", newnode->data);
    return SUCCESS;
}

int delete_list(node **head, node **tail)
{
    // printf("Entered delete list\n");
    if(*head==NULL)
        return FAILURE;
    else
    {
        node *temp=*head, *prev=NULL;
        while(temp)
        {
            prev=temp;
            temp=temp->next;
            free(prev);
        }
        *head=*tail=NULL;
        return SUCCESS;
    }
}

void print_list(node *head)
{
    if(head==NULL)
        printf("0");
    else
    {
        while(head)
        {
            if(head->data==-1)
                printf(".");
            else
                printf("%d", head->data);
            head=head->next;
        }
        // printf("NULL\n");
    }
}

int cla_validation(int argc, char *argv[])
{
    // printf("Entered clas argument validation\n");
    if(argc!=4)
    {
        printf("Not enough number of arguments\n");
        return FAILURE;
    }
    if(argv[2][1]!='\0' || !(argv[2][0]=='+' || argv[2][0]=='-' || argv[2][0]=='/' || argv[2][0]=='x' || argv[2][0]=='X'))
    {
        printf("Argument 2 is invalid\n");
        return FAILURE;
    }

    if(!((argv[1][0]>='0' && argv[1][0]<='9') || ((argv[1][0]=='+' || argv[1][0]=='-') && argv[1][1]!='\0')))
    {
        printf("Invalid operator 1\n");
        return FAILURE;
    }
    if(!((argv[3][0]>='0' && argv[3][0]<='9') || ((argv[3][0]=='+' || argv[3][0]=='-') && argv[3][1]!='\0')))
    {
        printf("Invalid operator 2\n");
        return FAILURE;
    }

    int i=0;
    if(argv[1][0]=='+' || argv[1][0]=='-')
        i=1;
    while(argv[1][i])
    {
        if(!(argv[1][i]>='0' && argv[1][i]<='9'))
            return FAILURE;
        i++;
    }

    i=0;
    if(argv[3][0]=='+' || argv[3][0]=='-')
        i=1;
    while(argv[3][i])
    {
        if(!(argv[3][i]>='0' && argv[3][i]<='9'))
            return FAILURE;
        i++;
    }   
    return SUCCESS;
}

void create_list(char *opr, node **head, node **tail)
{
    if(*opr=='+' || *opr=='-')
        opr++;
    while(*opr)
    {
        insert_last(head, tail, (*opr)-'0');
        opr++;
    }
}

void remove_zeros(char *str)
{
    int i=0, j=0;
    if(*str=='+' || *str=='-')
        j=i=1;
    while(str[j]=='0' && str[j])
        j++;
    while(str[j])
        str[i++]=str[j++];
    str[i]='\0';
}

int comparing_for_largest(char *op1, char *op2)
{
    if(*op1=='+' || *op1=='-')
        op1++;
    if(*op2=='+' || *op2=='-')
        op2++;
    int l1=strlen(op1);
    int l2=strlen(op2);

    if(l1==l2)
    {
        if(strcmp(op1, op2)<0)
            return 1;
        else
            return 0;
    }
    else if(l1>l2)
        return 0;
    else 
        return 1;
}

char operation_type(char *opr1, char *opr2, char *oper, int *sign, int *swap)
{
    int sign1=opr1[0]=='-'?1:0;
    int sign2=opr2[0]=='-'?1:0;

    if(*oper=='+')
    {
        if(sign1==sign2)
        {
            *sign=sign1;
            return '+';
        }
        else
        {
            *swap=comparing_for_largest(opr1, opr2);
            if(*swap)
                *sign=sign2;
            else
                *sign=sign1;

            return '-';
        }
    }
    else if(*oper=='-')
    {
        sign2=!sign2;
        if(sign1==sign2)
        {
            *sign=sign1;
            return '+';
        }
        else
        {
            *swap=comparing_for_largest(opr1, opr2);
            if(*swap)
                *sign=sign2;
            else
                *sign=sign1;

            return '-';
        }
    }
    else if(*oper=='x' || *oper=='X')
    {
        *sign=sign1^sign2;
        return 'x';
    }
    else if(*oper=='/')
    {
        *sign=sign1 ^ sign2;
        return '/';
    }
}

void remove_pre_zeros(node **head, node **tail)
{
    if (head == NULL || *head == NULL) return;

    // Keep removing nodes containing 0 as long as there is a next element
    while ((*head)->next != NULL && (*head)->data == 0)
    {
        node *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

int compare_list(node *head1, node *head2)
{
    // printf("entered compare list\n");
    // 3. Count lengths of the cleaned numbers
    int len1 = 0, len2 = 0;
    node *curr1 = head1, *curr2 = head2;
    while(curr1) { len1++; curr1 = curr1->next; }
    while(curr2) { len2++; curr2 = curr2->next; }
    
    // If one has more digits, it's instantly bigger
    if (len1 > len2) return 1;
    if (len1 < len2) return 0;
    
    // If lengths are identical, compare left-to-right from the head
    curr1 = head1;
    curr2 = head2;
    while(curr1 && curr2)
    {
        if (curr1->data > curr2->data) return 1;
        if (curr1->data < curr2->data) return 0;
        curr1 = curr1->next;
        curr2 = curr2->next;
    }
    
    // If they are perfectly equal
    return 2; 
}




























    // if(((argv[1][0]!='+' && argv[1][0]!='-') && (argv[1][0]>='0' && argv[1][0]<='9')) || !(argv[1][1]>='0' && argv[1][1]<='9'))
    // {
    //     printf("Invalid start of operator 1\n");
    //     return FAILURE;
    // }
    // if(((argv[2][0]!='+' && argv[2][0]!='-') || (argv[2][0]>='0' && argv[2][0]<='9')) || !(argv[2][1]>='0' && argv[2][1]<='9'))
    // {
    //     printf("Invalid start of operator 2\n");
    //     return FAILURE;
    // }