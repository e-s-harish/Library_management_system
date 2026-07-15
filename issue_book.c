#include"struct.h"

static unsigned int id=0,st=0;
void issue_book()
{
	char op;
	id=issue_search();
	if(id==0)
	{
		printf("\nNo data found\n Continue or not? Y or N : ");
		scanf(" %c",&op);
		if(op=='y')
			issue_book();
		else
			main();
	}
	do
	{
		st=student_data_read();
		if(st==0)
		{
			printf("\nNo data found\n Continue or not? Y or N : ");
			scanf(" %c",&op);
			if(op=='y')
				issue_book();
			else
				main();
		}
		printf("\nStudent ID is Correct ? y or n : ");
		scanf(" %c",&op);
	}while(op=='n');
			
	printf("\nIssue the book!  y or n : ");
	scanf(" %c",&op);
	if(op=='y')
	{
		student_connect_book(id,st);
		//issue_book();
	}
	else
	{
		printf("\nReturn to main menu\n");
		sleep(3);
		main();
	}

}

