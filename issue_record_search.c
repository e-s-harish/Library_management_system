#include"struct.h"
static unsigned int arr[10],i,j,id=0;
static unsigned int st=0;
static char op;

int issue_search()
{
	printf("\n\t\t\t\t\tISSUE BOOK");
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
			issue_id_search();
			return id;
			break;
		case 'B' : 
		case 'b' :
			issue_name_search();
			return id;
			break;
		case 'C' : 
		case 'c' :
			issue_author_search();
			return id;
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
				main();
			else
				exit(0);
	}

}
void issue_id_search()
{
		struct add *ptr=hptr;
		struct add *prev=hptr;

		unsigned int rn;
		unsigned char op;
		
		printf("\nEnter the Book ID : ");

		while(scanf("%d",&rn)!=1)
		{
			printf("\nEnter the vaild ID : ");
			scanf("%*s");
		}

		while(ptr)
		{
			if(rn==ptr->id)
			{
				printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
				printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
				printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");

				pf(ptr->id,ptr->book,ptr->author,ptr->copy);
				id=ptr->id;
				break;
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
				issue_search();
			else
				return;
		}
		printf("\nData is correct ? y or n : ");
		scanf(" %c",&op);
		if(op=='n')
			issue_id_search();
		else
			return;
}

void issue_name_search()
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

		issue_lower_search(lower_data);
		issue_lower_search(lower_name);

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
			issue_search();
		else
			return;
	}
	issue_id_search();
}

void issue_author_search()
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

		issue_lower_search(lower_data);
		issue_lower_search(lower_name);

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
			issue_search();
		else
			return;
	}
	issue_id_search();

}
void issue_lower_search(unsigned char *str)
{
	for (int i = 0; str[i] != '\0'; i++) 
	{
		str[i] = tolower((unsigned char)str[i]);
	}
}

int student_data_read()
{
	int id,copy,st_id;
	char student_name[20];
	int flag=0;
	FILE *fb =fopen("student_record.txt","r");


	printf("\nEnter the Student ID : ");
	while(scanf("%d",&st_id)!=1)
	{
		printf("\nEnter the vaild ID : ");
		scanf("%*s");
	}
	if(fb==NULL)
	{
		printf("No Student Data Found\n");
		sleep(2);
		return 0;
	}

	else
	{
		printf("\n\t\t\t\t\tStudent Details\n");
		while((fscanf(fb,"%d %s",&id,student_name))==2)
		{
			if(id==st_id)
			{
				printf("\nSTUDENT ID : %d\nSTUDENT NAME : %s\n\n",id,student_name);
				st=id;
				flag=1;

			}
		}
		if(flag==0)
		{
			printf("\nSTUDENT ID : Null\nSTUDENT NAME : Null\n\n");
		}
	}
	fclose(fb);
	return st;
}


void student_connect_book(int book_id,int student_id)
{
	struct tm *t=date_st();
	
	int copy,st_id,id;
	char student_name[20],date[10],due_date[10];
	int flag=0;
	
	struct add *ptr=hptr;
	struct Return *rt_ptr;
	
	FILE *fb =fopen("student_record.txt","r");
	FILE *fp =fopen("student_issue.txt","r+");
	
	if(fp==NULL)
	{
		printf("No Data\n");
		sleep(2);
	}

	if(fb==NULL)
	{
		printf("No Student Data Found\n");
		sleep(2);
		return ;
	}

	else
	{
		printf("\n\t\t\t\t\t\t\t\t\t\tStudent Details\n");
		
		printf("+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+\n");
	        printf("|ID\t\t|Student\t\t\t\t| Book ID\t\t| Name\t\t\t\t|Author\t\t\t\t|Issue Date\t|Due Date\t|\n");
	        printf("+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+\n");
		
		while((fscanf(fb,"%d %s",&id,student_name))==2)
		{
			if(id==student_id)
			{
			     while(ptr)
		             {
			          if(book_id==ptr->id)
			          {
					  if(ptr->copy<=0)
					  {
						  flag=2;
						  break;
					  }
				       	sprintf(date,"%d/%d/%d",t->tm_mday,t->tm_mon,t->tm_year);
					
					t->tm_mday+=15;
					mktime(t);
					
					sprintf(due_date,"%d/%d/%d",t->tm_mday,t->tm_mon,t->tm_year);
					//fprintf(fp,"%d %s %d %s %s %s %s\n",student_id,student_name,book_id,ptr->book,ptr->author,date,due_date);

					struct Return *temp=(struct Return*)malloc(sizeof(struct Return));

					temp->student_id=student_id;
					temp->book_id=book_id;

					strcpy(temp->student_name,student_name);
					strcpy(temp->book,ptr->book);
					strcpy(temp->author,ptr->author);
					strcpy(temp->date,date);
					strcpy(temp->due_date,due_date);
			              
				       	temp->next=NULL;	
					if(rt_hptr==0)
						rt_hptr=temp;
					else
					{
						rt_ptr=rt_hptr;
						while(rt_ptr->next!=0)
							rt_ptr=rt_ptr->next;
						rt_ptr->next=temp;	
					}

					issue_store();
					issue_print(student_id,student_name,book_id,ptr->book,ptr->author,date,due_date);
			               
				       	if(ptr->copy>0)
				       	{
						ptr->copy-=1;
				       		flag=1;
			       	      		data_store();
		               			break;
				       	}
				       	else
				       	{
						flag=2;
					      	break;
				       }
			          }
			          else
			          {
			                ptr=ptr->next;
			          }
		     	    }
		     	    break;
			}
		}
		if(flag==0)
		{
			printf("\nSTUDENT ID : Null\nSTUDENT NAME : Null\n\n");
		}
		else if(flag==2)
		{
			printf("\nThere is no Other Copy Left\n");
		}
	}
	fclose(fb);
	fclose(fp);

	printf("Return To Main Menu y or n : ");
	scanf(" %c",&op);
	if(op=='y')
		main();
	else
		exit(0);
}


void issue_print(int student_id,char * student_name,int book_id,char *book,char *author,char *date,char *due_date)
{
	short int len=strlen(student_name);
	char j=0;	
	
	if((student_id>=10)&&(student_id<=99))
		j=1;
	else if(student_id==100)
		j=0;
	else
		j=2;
	printf("|%d",student_id);//student_id
	for(int i=0;i<16-j;i++)
		printf(" ");
	printf("|");
	
	printf("%s",student_name);//student_name
	for(int i=0;i<39-len;i++)
		printf(" ");
	printf("|");
	
	
	if((book_id>=10)&&(book_id<=99))
		j=1;
	else if(book_id==100)
		j=0;
	else
		j=2;
	printf("%d",book_id);//book_id
	for(int i=0;i<21-j;i++)
		printf(" ");
	printf("|");


        len=strlen(book);
	printf("%s",book);//book
	for(int i=0;i<31-len;i++)
		printf(" ");
	printf("|");
	
	len=strlen(author);
	printf("%s",author);//author
	for(int i=0;i<31-len;i++)
		printf(" ");
	printf("|");
	
	len=strlen(date);
	printf("%s",date);//issue_book
	for(int i=0;i<15-len;i++)
		printf(" ");
	printf("|");		
	
	len=strlen(due_date);
	printf("%s",due_date);//due_book
	for(int i=0;i<15-len;i++)
		printf(" ");
	printf("|");
	
	printf("\n+");
	for(int i=0;i<175;i++)
		printf("-");
	printf("+\n");

}
