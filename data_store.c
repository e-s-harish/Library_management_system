#include"struct.h"

void data_store()
{
	struct add *p=hptr;
	FILE *fb =fopen("data.text","w");
	rewind(fb);
	if(fb==NULL)
	{
		printf("\nNo Data\n");
		return;
	}
	if(p==NULL)
	{
		printf("\nNo Data Present\n");
		return;
	}
	while(p)
	{
		fprintf(fb,"%d %s %s %d\n",p->id,p->book,p->author,p->copy);
		p=p->next;
	}
	printf("\nData store successfully\n");
	fclose(fb);
}
void issue_store()
{
	char op;
	struct Return *temp=rt_hptr;
	FILE *fb =fopen("student_issue.txt","w");
	if(fb==NULL)
	{
		printf("\nNo Data\n");
		return;
	}
	if(temp==NULL)
	{
		printf("\nNo Data Present\n");
		return;
	}

	while(temp)
	{
		      //printf("%d %s %d %s %s %s %s\n",temp->student_id,temp->student_name,temp->book_id,temp->book,temp->author,temp->date,temp->due_date);
			fprintf(fb,"%d %s %d %s %s %s %s\n",temp->student_id,temp->student_name,temp->book_id,temp->book,temp->author,temp->date,temp->due_date);
		temp=temp->next;
	}
	fclose(fb);
}



