#include"struct.h"


void show_delete(struct add*);
static int arr[10],i,j;

void remove_data()
{
	data_read();
	char op;
	
	printf("\n\t\t\t\t+---------------------------+"
	"\n\t\t\t\t|        Remove Book        |"
	"\n\t\t\t\t|---------------------------|"
	"\n\t\t\t\t| A. By Book ID             |"
	"\n\t\t\t\t| B. By Book Name           |"
	"\n\t\t\t\t| D. Back to Main Menu      |"
	"\n\t\t\t\t+---------------------------+");

	printf("\nEnter the option : ");
	scanf(" %c",&op);

	switch(op)
	{
		case 'A' :
		case 'a' :
			id_delete();
			break;
		case 'B' : 
		case 'b' :
			name_delete();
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
void id_delete()
{
	struct add *ptr=hptr;
	struct add *prev=hptr;
	
	unsigned int rn;
	unsigned char delete;
	
	printf("\nEnter the Book ID for delete : ");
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
			
			printf("\nAre you want to delete y or n : ");
			scanf(" %c",&delete);
			
			if(delete=='y')
			{
				if(ptr==hptr)
				{
					free(hptr);
					hptr=ptr->next;
				}
				else
				{
					prev->next=ptr->next;
					free(ptr);
				}
				show_delete(hptr);
				data_store();
				return;
			}
			else
			{
				printf("\n\nNo data as been delete\n\n");
				return;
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
			remove_data();
		else
			return;
	}return;
}

void name_delete()
{

	struct add *ptr=hptr;
	struct add *prev=hptr;
	char name[25];
	char data_flag=0;
	unsigned char lower_data[20];
	unsigned char lower_name[20];
	printf("\nEnter the name :");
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
			arr[i++]=ptr->id;
			data_flag=1;
		}
		ptr=ptr->next;
	}
	if(data_flag==1)
	{
		id_check();
	}
	else
	{
		unsigned char op;
		printf("\n\t\t\t\t\t\tNo Data Found\nDo u want to continue y or n :");
		scanf(" %c",&op);
		if(op=='y')
			remove_data();
		else
			return;
	}
}

void show_delete(struct add *ptr)
{
	printf("\n\t\t\t\t\t\tList of Books\n\n");
        printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	while(ptr!=0)
	{
		pf(ptr->id,ptr->book,ptr->author,ptr->copy);
		ptr=ptr->next;
	}
}

void id_check_delete()
{
	struct add *ptr=hptr;
	struct add *prev=hptr;
	
	unsigned int rn;
	unsigned char delete;
	unsigned char op;
	
A:	printf("\nEnter The Book ID for delete : ");
B:	while(scanf("%d",&rn)!=1)
      	{
      		printf("\nEnter the vaild ID : ");
      		scanf("%*s");
      		goto B;
  	}
	
	
	for(j=0;j<i;j++)
	{
		if(arr[j]==rn)
			break;
	}
	if(j>=i)
	{
		printf("\nAs per name list ,Given Rollno is not present try again? y or n\n");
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
	
	while(ptr)
	{
		if(rn==ptr->id)
		{
        		printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
	                printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
	                printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
			
			pf(ptr->id,ptr->book,ptr->author,ptr->copy);
			
			printf("\nAre you want to delete y or n : ");
			scanf(" %c",&delete);
			
			if(delete=='y')
			{
				if(ptr==hptr)
				{
					free(hptr);
					hptr=ptr->next;
				}
				else
				{
					prev->next=ptr->next;
					free(ptr);
				}
				show_delete(hptr);
				data_store();
				return;
			}
			else
			{
				printf("\n\nNo data as been delete\n\n");
				return;
			}
		}
		else
		{
			prev=ptr;
			ptr=ptr->next;
		}
	}
	printf("\n\t\t\t\t\t\tNo data Found\n\nDo u want to continue y or n :");
	scanf(" %c",&op);
	if(op=='y')
		remove_data();
	else
		return;
}
void lower_delete(unsigned char *str)
{
    for (int i = 0; str[i] != '\0'; i++) 
    {
        str[i] = tolower((unsigned char)str[i]);
    }
}
