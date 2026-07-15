#include"struct.h"



static int arr[10],i,j;

void search()
{
	data_read();
	char op;
	
	printf("\n\t\t\t\t+---------------------------+"
	"\n\t\t\t\t|        Search Book        |"
	"\n\t\t\t\t|---------------------------|"
	"\n\t\t\t\t| A. By Book ID             |"
	"\n\t\t\t\t| B. By Book Name           |"
        "\n\t\t\t\t| C. By Author Name         |"
	"\n\t\t\t\t| D. Back to Main Menu      |"
	"\n\t\t\t\t+---------------------------+");

	printf("\nEnter the option : ");
	scanf(" %c",&op);

	switch(op)
	{
		case 'A' :
		case 'a' :
			id_search();
			break;
		case 'B' : 
		case 'b' :
			name_search();
			break;
		case 'C' : 
		case 'c' :
			author_search();
			break;
		case 'D' : 
		case 'd' :
			main();
			break;
		default:
			printf("\nInvalid Option\n");
			printf("\n\nBack to main menu? y or n :");
			scanf(" %c",&op);
			if(op=='y')
				return;
			else
				exit(0);
	}

}
void id_search()
{
	struct add *ptr=hptr;
	struct add *prev=hptr;
	
	unsigned int rn;
	unsigned char op;
	
	printf("\nEnter the Book ID for search : ");
B:	while(scanf("%d",&rn)!=1)
      	{
      		printf("\nEnter the vaild ID : ");
      		scanf("%*s");
      		goto B;
  	}
	
	while(ptr)
	{
		if(rn==ptr->id)
		{
        		printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	                printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	                printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
			
			pf(ptr->id,ptr->book,ptr->author,ptr->copy);
			
			printf("\nBack to Main menu y or n : ");
			scanf(" %c",&op);
			
			if(op=='y')
			{
				return;
			}
			else
			{
			  exit(0);
			}
		}
		else
		{
			prev=ptr;
			ptr=ptr->next;
		}
	}
	if(ptr==0)
	{
		unsigned char op;
		printf("\n\t\t\t\t\t\tNo data Found\n\nDo u want to continue y or n :");
		scanf(" %c",&op);
		if(op=='y')
			search();
		else
			return;
	}return;
}

void name_search()
{

	struct add *ptr=hptr;
	struct add *prev=hptr;
	char name[25];
	char search_flag=0,op;
	unsigned char lower_data[20];
	unsigned char lower_name[20];
	printf("\nEnter the Book Name :");
	scanf(" %[^\n]",name);
        
        printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");

	while(ptr)
	{
		strcpy(lower_data,ptr->book);
		strcpy(lower_name,name);

		lower(lower_data);
		lower(lower_name);
		
		if(((strcmp(lower_data,lower_name))==0))	
		{
			pf(ptr->id,ptr->book,ptr->author,ptr->copy);
			search_flag=1;
		}
		ptr=ptr->next;
	}
	if(search_flag==0)
	{
		
		unsigned char op;
		printf("\n\t\t\t\t\t\tNo Data Found\nDo u want to continue y or n :");
		scanf(" %c",&op);
		if(op=='y')
			search();
		else
			return;
	}
	printf("\nBack to Main menu y or n : ");
	scanf(" %c",&op);
			
	if(op=='y')
        {
		return;
	}
	else
	{
	       exit(0);
	}
}

void author_search()
{

	struct add *ptr=hptr;
	struct add *prev=hptr;
	char name[25];
	char search_flag=0,op;
	unsigned char lower_data[20];
	unsigned char lower_name[20];
	printf("\nEnter the Author Name :");
	scanf(" %[^\n]",name);
        
        printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");

	while(ptr)
	{
		strcpy(lower_data,ptr->author);
		strcpy(lower_name,name);

		lower(lower_data);
		lower(lower_name);
		
		if(((strcmp(lower_data,lower_name))==0))	
		{
			pf(ptr->id,ptr->book,ptr->author,ptr->copy);
			search_flag=1;
		}
		ptr=ptr->next;
	}
	if(search_flag==0)
	{
		
		unsigned char op;
		printf("\n\t\t\t\t\t\tNo Data Found\nDo u want to continue y or n :");
		scanf(" %c",&op);
		if(op=='y')
			search();
		else
			return;
	}
	printf("\nBack to Main menu y or n : ");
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
void lower_search(unsigned char *str)
{
    for (int i = 0; str[i] != '\0'; i++) 
    {
        str[i] = tolower((unsigned char)str[i]);
    }
}
