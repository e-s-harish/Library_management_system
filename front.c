#include"struct.h"

void add(void);
void show(void);
void print(int,char*,float);
void save(void);

struct add *hptr=NULL;
unsigned char rt_flag=0;

int main()
{
	unsigned short int option;
	char op;
	system("clear");
	data_read();
	Return_book_record();
	printf("\n\t\t\t\t\t+-------------------------------+"
	"\n\t\t\t\t\t|  *** Book Management Menu  ***|"
	"\n\t\t\t\t\t| 1. Add New Book  \t\t|"
	"\n\t\t\t\t\t| 2. Update Book Details\t|"
	"\n\t\t\t\t\t| 3. Remove Book\t\t|"
	"\n\t\t\t\t\t| 4. Search Book\t\t|"
	"\n\t\t\t\t\t| 5. View All Books \t\t|"
	"\n\t\t\t\t\t| 6. Issue Book\t\t\t|"
	"\n\t\t\t\t\t| 7. Return Book\t\t|"
	"\n\t\t\t\t\t| 8. List Issued Books \t\t|"
	"\n\t\t\t\t\t| 9. Save \t\t\t|"	
	"\n\t\t\t\t\t| 10. Exit\t\t\t|"
	"\n\t\t\t\t\t+-------------------------------+"
	"\nEnter Your Choice: ");

	scanf("%hi",&option);

	switch(option)
	{
		case 1 :
			add();
			main();
			break;
		case 2 :
			update();
			main();
			break;
		case 3 :
			remove_data();
			main();
			break;
		case 4:
			search();
			main();
			break;
		case 5 :
			show();
			main();
			break;
		case 6 : 	
			issue_book();
			main();
			break;
		case 7 :
			issue_return();
			break;
		case 8 :
			list_issue();
			break;
		case 9 :
			data_store();
			printf("\nBack to Main Menu y or n : ");
			scanf(" %c",&op);
			if(op=='n')
				exit(0);
			else
				main();
			break;
		case 10 :
			exit(0);
			break;
		default:
			scanf("%*s");
			printf("\nInvalid Input Value\n");
			printf("\nBack to Main Menu y or n : ");
			scanf(" %c",&op);
			if(op=='n')
				exit(0);
			else
				main();
			break;
	}
}
