#include"struct.h"

void list_issue()
{
	char op;
	char student_name[20],book[15],author[15],date[10],due_date[10];
	int student_id=0,book_id=0;
	
	FILE *fp =fopen("student_issue.txt","r");
	if(fp==NULL)
	{
		printf("No Data\n");
		sleep(2);
	}
	printf("\n\t\t\t\t\t\t\t\t\t\tList of Issued Books\n");	
	printf("+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+\n");
	printf("|ID\t\t|Student\t\t\t\t| Book ID\t\t| Name\t\t\t\t|Author\t\t\t\t|Issue Date\t|Due Date\t|\n");
        printf("+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+\n");

	while(fscanf(fp,"%d %s %d %s %s %s %s\n",&student_id,student_name,&book_id,book,author,date,due_date)==7)
	{
		issue_print(student_id,student_name,book_id,book,author,date,due_date);
	}
	printf("\nReturn to main menu y or n : ");
	scanf(" %c",&op);

	if(op=='y')
		main();
	else
		exit(0);

}
