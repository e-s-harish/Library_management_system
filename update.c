#include"struct.h"


void list(struct add*);
char op=0;
int check,i=0;
int arr[10];
void update()
{
	data_read();
	char op;
	printf("\n\t\t\t\t\t+---------------------------+"
	"\n\t\t\t\t\t|   Update Book Details     |"
	"\n\t\t\t\t\t|---------------------------|"
	"\n\t\t\t\t\t| A. By Book ID             |"
	"\n\t\t\t\t\t| B. By Book Name           |"
	"\n\t\t\t\t\t| D. Back to Main Menu      |"
	"\n\t\t\t\t\t+---------------------------+");

	printf("\nEnter the option : ");
	scanf(" %c",&op);

	switch(op)
	{
		case 'A' :
		case 'a' :
			book_id();
			break;
		case 'B' :
		case 'b' :
			name_modify();
			break;
		case 'D' :
		case 'd' :
			main();
			break;
		default:
			printf("\ninvalid option\n");
			update();
			break;

	}
}
void book_id()
{
	unsigned int id;
	struct add *ptr=hptr;

	printf("\nEnter the Book ID : ");
B:	while(scanf("%d",&id)!=1)
      	{
      		printf("\nEnter the vaild ID : ");
      		scanf("%*s");
      		goto B;
  	}

	printf("\n\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
					

	while(ptr)
	{

		if((ptr->id)==id)
		{
			pf(ptr->id,ptr->book,ptr->author,ptr->copy);
			break;
		}
		ptr=ptr->next;
	}
	if(ptr==0)
	{
		printf("\nNo data found\nDo u want Continue? y or n : ");
		scanf(" %c",&op);
		if(op=='y')
			update();
		else
			return;
	}
	else
	{

		printf("\n\t\t\t\t+------------------------------------------------+\n");

		printf("\t\t\t\t| Enter which record to modification\t\t |"
				"\n\t\t\t\t| N/n :  Book\t\t\t\t\t |"
				"\n\t\t\t\t| P/p : Author\t\t\t\t\t |"
				"\n\t\t\t\t| B/b : Back to Main menu\t\t\t |");
		printf("\n\t\t\t\t+------------------------------------------------+\n");

		printf("\nEnter Your Choice:");
		scanf(" %c",&op);

		switch(op)
		{
			case 'N' :
			case 'n' :
				printf("\nEnter the new Book Name :");
				scanf(" %[^\n]",ptr->book);
				data_store();
				list(ptr);
				return;
			case 'P' :
			case 'p' :
				printf("\nEnter the new Author Name :");
				scanf(" %[^\n]",ptr->author);
				data_store();
				list(ptr);
				return;
			case 'B' :
			case 'b' :
				printf("\nBack to Main Menu\n");
				sleep(2);
				main();
				break;
			default:
				printf("\nWrong Value\n");
				break;
		}
	}
}
void list(struct add *ptr)
{
	printf("\n\t\t\t\t\t\tUpdated List\n");

	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
					

	pf((ptr)->id,(ptr)->book,(ptr)->author,ptr->copy);

	printf("\nDo u want Continue? y or n : ");
	scanf(" %c",&op);

	if(op=='y')
		update();
	else
		return;

}
void name_modify()
{
	unsigned char name[20];
	struct add *ptr=hptr;
	char name_flag=0;
	unsigned char lower_data[20];
	unsigned char lower_name[20];
	printf("\nEnter the Book Name: ");
	scanf(" %[^\n]",name);

	printf("\n\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
					
	while(ptr)
	{
		strcpy(lower_data,ptr->book);
		strcpy(lower_name,name);

		lower(lower_data);
		lower(lower_name);

		//printf("\n%s\t %s\n",lower_data,lower_name);
		
		if(((strcmp(lower_data,lower_name)==0)))
		{
			pf(ptr->id,ptr->book,ptr->author,ptr->copy);
			arr[i++]=ptr->id;
			name_flag=1;
		}
		ptr=ptr->next;
	}
	if(name_flag==1)
	{
		printf("\nDo u want to Modify? y or n : ");
		scanf(" %c",&op);
		if(op=='y')
			id_check();
		else
			return;
	}
	else
	{
		printf("\n\t\t\t\t\tNo data found\nDo u want to continue? y or n : ");
		scanf(" %c",&op);
		if(op=='y')
			update();
		else
			return;
	}
}
void id_check()
{
	int j;
	unsigned int id;
	struct add *ptr=hptr;

A:	printf("\nEnter the ID number : ");
B:	while(scanf("%d",&id)!=1)
      	{
      		printf("\nEnter the vaild ID : ");
      		scanf("%*s");
      		goto B;
  	}
	
	
	for(j=0;j<i;j++)
	{
		if(arr[j]==id)
			break;
	}
	if(j>=i)
	{
		printf("\nAs per name list ,Given ID is not present try again? y or n\n");
		scanf(" %c",&op);
		if(op=='y')
		{
			sleep(1);
			goto A;
		}
		else
		{
			sleep(1);
			main();
		}
	}
	i=0;
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
        printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
					

	while(ptr)
	{

		if(ptr->id==id)
		{
			pf(ptr->id,ptr->book,ptr->author,ptr->copy);
			break;
		}
		ptr=ptr->next;
	}

	printf("\n\t\t\t\t+------------------------------------------------+\n");

	printf("\t\t\t\t| Enter which record to modification\t\t |"
			"\n\t\t\t\t| N/n :  Book\t\t\t\t\t |"
			"\n\t\t\t\t| P/p : Author\t\t\t\t\t |"
			"\n\t\t\t\t| B/b : Back to Main menu\t\t\t |");
	printf("\n\t\t\t\t+------------------------------------------------+\n");

	printf("\nEnter Your Choice:");
	scanf(" %c",&op);

	switch(op)
	{
		case 'N' :
		case 'n' :
				printf("\nEnter the new Book Name :");
				scanf(" %[^\n]",ptr->book);
				list(ptr);
				data_store();
				return;
		case 'P' :
		case 'p' :
				printf("\nEnter the new Author :");
				scanf(" %[^\n]",ptr->author);
				list(ptr);
				data_store();
				return;
		case 'B' :
		case 'b' :
				printf("\nBack to Main Menu\n");
				sleep(3);
				main();
				break;
		default:
				printf("\nWrong Value\n");
				break;
	}

}
void lower(unsigned char *str)
{
    for (int i = 0; str[i] != '\0'; i++) 
    {
        str[i] = tolower((unsigned char)str[i]);
    }
}
