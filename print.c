#include"struct.h"

void pf(int ,char*,char *,int);

void pf(int id,char*book,char*author,int copy)
{
	short int len=strlen(book);
	char j=0;
	if((id>=10)&&(id<=99))
		j=1;
	else if(id==100)
		j=0;
	else
		j=2;

	printf("\t\t\t|%d",id);//id
	for(int i=0;i<13-j;i++)
		printf(" ");
	printf("|");

	printf("%s",book);//book
	for(int i=0;i<31-len;i++)
		printf(" ");
	printf("|");
	
	len=strlen(author);
	printf("%s",author);//author
	for(int i=0;i<31-len;i++)
		printf(" ");
	printf("|");
	
	if((copy>=10)&&(copy<=99))
		j=1;
	else if(copy>=100)
		j=-1;
	else
		j=2;
	
	printf("%d",copy);//copy
	for(int i=0;i<14+j;i++)
		printf(" ");
	printf("|");
	
	printf("\n\t\t\t+");
	for(int i=0;i<97;i++)
		printf("-");
	printf("+\n");

}
