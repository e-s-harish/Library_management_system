#include"struct.h"
void data_read()
{
	struct add *ptr;
	int id,copy;
	char book[20];
	char author[20];
	FILE *fb =fopen("data.text","r");

	if(fb==NULL)
	{
		printf("no data");
		return;
	}
	else
	{
		while((fscanf(fb,"%d %s %s %d",&id,book,author,&copy))==4)
		{
			printf("%d %s %s %d\n",id,book,author,copy);
			
			if(flag==0)
			{
				struct add *temp=(struct add*)malloc(sizeof(struct add));

				temp->id=id;
				strcpy(temp->book,book);
				strcpy(temp->author,author);
				temp->copy=copy;

				temp->next=NULL;
				if(hptr==0)	
					hptr=temp;
				else
				{
					ptr=hptr;
					while(ptr->next!=0)
						ptr=ptr->next;					
					ptr->next=temp;		
				}
			}
		}
		flag=1;
	}
	fclose(fb);
}
