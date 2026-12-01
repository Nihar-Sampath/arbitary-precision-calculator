#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
	int sign=0, swap=0;
    // Validation
	if(cla_validation(argc, argv)==FAILURE)
	{
		printf("Invalid Input\n");
		return 0;
	}
    // Create 2 lists of operands
	remove_zeros(argv[1]);
	// printf("operand 1 after removing zeros: %s\n", argv[1]);
	remove_zeros(argv[3]);
	// printf("operand 2 after removing zeros: %s\n", argv[3]);

	create_list(argv[1], &head1, &tail1);
	// printf("List 1:\n");
	// print_list(head1);

	create_list(argv[3], &head2, &tail2);
	// printf("List 2:\n");
	// print_list(head2);
    char oper = operation_type(argv[1], argv[3], argv[2], &sign, &swap);

	if(swap)
	{
		node *temp=head1;
		head1=head2;
		head2=temp;

		temp=tail1;
		tail1=tail2;
		tail2=temp;
	}
	
    switch(oper)
    {
	case '+':
	    addition(tail1, tail2, &headR, &tailR);
	    break;

	case '-':
		subtraction(tail1, tail2, &headR, &tailR);
	    break;

	case 'x':
	case 'X':
		multiplication(tail1, tail2, &headR, &tailR);
	    break;

	case '/':
		// division(&head1, &tail1, head2, tail2, &headR, &tailR);
	    division(head1, tail1, head2, tail2, &headR, &tailR);
		break;

	default:
	    printf("Invalid operator\n");
    }

	if(oper!='/')
		remove_pre_zeros(&headR, &tailR);

	printf("\n");
	if(sign && headR!=NULL && !(headR->data==0 && headR->next==NULL))
		printf("-");
	print_list(headR);
	printf("\n");

	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	delete_list(&headR, &tailR);
	return 0;
}

