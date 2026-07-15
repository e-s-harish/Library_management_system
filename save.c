#include "struct.h"

int main(void);
FILE *fp;
static char save_data=0,op;
void save()
{
	struct add *ptr=hptr;

	fp=fopen("data.text","r+");

	printf("\nDo want to Save the data? y or n :");
	scanf(" %c",&op);
	if(op=='y')
	{

	//	fprintf(fp,"\t+----------------------------------------------------------------+\n");
	//	fprintf(fp,"\t| Book ID\t| Name\t\t\t\t| Author\t\t\t\t| copy\t\t |\n");
	//	fprintf(fp,"\t+----------------------------------------------------------------+\n");
		while(ptr!=0)
		{
			save_data=1;		
			pf(ptr->id,ptr->book,ptr->author,ptr->copy);
			ptr=ptr->next;
		}
		if(save_data==1)
		{
			printf("\nData Saved Sussefully\nBack to Main Menu y or n : ");
			scanf(" %c",&op);
			if(op=='n')
				exit(0);
			else
				main();
		}
		else
		{
			printf("\nNo data has been saved!\nCheck the data Persent or Not!\nBack to Main Menu y or n : ");
			scanf(" %c",&op);
			if(op=='n')
				exit(0);
			else
				main();
		}
	}
	else
	{
			printf("\nNo data has been saved!\nBack to Main Menu y or n : ");
			scanf(" %c",&op);
			if(op=='n')
				exit(0);
			else
				main();
	}
}
