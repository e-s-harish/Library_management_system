#include "struct.h"

void pf(int,char*,char *,int);
void show()
{
	data_read();
	struct add *ptr=hptr;
	char op;
	if(ptr==0)
	{
		printf("\nThere is no Book Present \n");
		printf("\nBack to Main Menu y or n : ");
		scanf(" %c",&op);
		if(op=='n')
			exit(0);
		return;
	}
	printf("\n\t\t\t\t\t\t\tList of Books\n\n");
		
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	while(ptr)
	{
		pf(ptr->id,ptr->book,ptr->author,ptr->copy);
		ptr=ptr->next;
	}
	printf("\nBack to Main Menu y or n : ");
	scanf(" %c",&op);
	if(op=='n')
		exit(0);
	else
		return;
}
