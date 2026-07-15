#include "struct.h"
#include "date_st.h"

static struct add *ptr=NULL;
static struct add *id_;
unsigned char flag=0;
unsigned int x;

void add()
{
	srand(getpid());
A:	
	char op;
	int ch;
	do
	{
		flag=1;
		struct add *temp=(struct add*)malloc(sizeof(struct add));

		printf("\nEnter the book name : ");
		scanf(" %[^\n]s",temp->book);

		printf("\nEnter the book author name : ");
		scanf(" %[^\n]s",temp->author);

		printf("\nEnter the copy count : ");
B:		while(scanf("%d",&temp->copy)!=1)
		{
			printf("\nEnter the vaild Number : ");
			scanf("%*s");
			//while ((ch = getchar()) != '\n' && ch != EOF);
			goto B;

		}	

		id_=hptr;
		op=0;	
		temp->next=NULL;
		temp->id=(rand()%10000);

		id_=hptr;
		while(id_)
		{

			if(strcmp(id_->book,temp->book)==0)
			{
				if(strcmp(id_->author,temp->author)==0)
				{
					printf("\nBook is already present, copy increament\n");
					printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
					printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
					printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
					
					id_->copy += temp->copy;
					pf(id_->id,id_->book,id_->author,id_->copy);
					data_store();
					free(temp);

					printf("\nDo u want add New book y or n : ");
					scanf("  %c",&op);
					if(op=='y')
						goto A;
					else
						return ;
				}
			}

			id_=id_->next;
		}

		if(hptr==0)
			hptr=temp;
		else
		{
			ptr=hptr;
			while(ptr->next!=0)
				ptr=ptr->next;

			ptr->next=temp;	

		}

		printf("\n\t\t\t\t\t\tNew Book Record\n\n");

		printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");
		printf("\t\t\t| Book ID\t| Name\t\t\t\t|Author\t\t\t\t| copy\t\t  |\n");
		printf("\t\t\t+-------------------------------------------------------------------------------------------------+\n");

		pf(temp->id,temp->book,temp->author,temp->copy);
		data_store();

		printf("\nDo u want add New Book y or n : ");
		scanf("  %c",&op);
	}while(op=='y'||op=='Y');
	return;
}

