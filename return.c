#include"struct.h"

struct Return *rt_hptr=0;
void Return_book_record()
{
	char op;
	char student_name[20],book[15],author[15],date[10],due_date[10];
	int student_id=0,book_id=0;

	struct Return *ptr;

	FILE *fp =fopen("student_issue.txt","r");
	if(fp==NULL)
	{
		printf("No Data\n");
		sleep(2);
	}

	while(fscanf(fp,"%d %s %d %s %s %s %s\n",&student_id,student_name,&book_id,book,author,date,due_date)==7)
	{

		if(rt_flag==0)
		{
			struct Return *temp=(struct Return*)malloc(sizeof(struct Return));

			temp->student_id=student_id;
			temp->book_id=book_id;

			strcpy(temp->student_name,student_name);
			strcpy(temp->book,book);
			strcpy(temp->author,author);
			strcpy(temp->date,date);
			strcpy(temp->due_date,due_date);

			temp->next=NULL;
			if(rt_hptr==0)	
				rt_hptr=temp;
			else
			{
				ptr=rt_hptr;
				while(ptr->next!=0)
					ptr=ptr->next;					
				ptr->next=temp;		
			}
		}
	}
	rt_flag=1;
}	
void issue_return()
{
	int id=student_data_read();
	struct Return *temp=rt_hptr;
	struct Return *prev;
	int book_id=0,flag=0;
	char op;

	printf("\n\t\t\t\t\t\t\t\t\t\tList of Issued Books\n");	
	printf("+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+\n");
	printf("|ID\t\t|Student\t\t\t\t| Book ID\t\t| Name\t\t\t\t|Author\t\t\t\t|Issue Date\t|Due Date\t|\n");
	printf("+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+\n");

	if(temp==NULL)
	{
		printf("\n\t\t\t\t\t\t\t\t\tNo Data\n");
		printf("\nback to main menu ! y or n : ");
		scanf(" %c",&op);
		if(op=='y')
		{
			main();
		}
		else
		{
			exit(0);
		}
	}	
	while(temp)
	{
		if(id==temp->student_id)
		{
			issue_print(temp->student_id,temp->student_name,temp->book_id,temp->book,temp->author,temp->date,temp->due_date);
			flag==1;
		}
		temp=temp->next;
	}
	if(flag==0)
	{
		printf("\n\t\t\t\t\t\t\t\t\tNo data Found\n\nback to main menu ! y or n : ");
		scanf(" %c",&op);
		if(op=='y')
		{
			main();
		}
		else
		{
			exit(0);
		}
	}	
	printf("\nEnter the Book Id : ");
	scanf("%d",&book_id);
	temp=rt_hptr;
	
	printf("+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+\n");
	printf("|ID\t\t|Student\t\t\t\t| Book ID\t\t| Name\t\t\t\t|Author\t\t\t\t|Issue Date\t|Due Date\t|\n");
	printf("+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+\n");
	
	while(temp)
	{
		if((id==temp->student_id)&&(book_id==temp->book_id))
		{
			issue_print(temp->student_id,temp->student_name,temp->book_id,temp->book,temp->author,temp->date,temp->due_date);
			break;
		}
		
		prev=temp;
		temp=temp->next;
	}
	if(temp==NULL)
	{
		printf("\nNo data found\n");
		sleep(2);
		main();
	}
	
	printf("\nAre you want to return this book ! y or n : ");
	scanf(" %c",&op);
	if(op=='y')
	{
		if(temp==rt_hptr)
		{
			prev=temp->next;
			free(rt_hptr);
			rt_hptr=prev;
			issue_store();
			printf("\nBook returned... \n");
			sleep(3);
			main();
		}
		else
		{
			//printf("%u %u %u",rt_hptr,prev,temp);
			prev->next=temp->next;
			free(temp);
			issue_store();
			printf("\nBook returned... \n");
			sleep(3);
			main();
		}
	}
	else
	{
		printf("\nNo change\n");
		sleep(2);
		main();
	}
}



