#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<ctype.h>
#include<time.h>
//#include "date_st.h"

int main(void);
void book_id(void);
void name_modify(void);
void pf(int,char*,char *,int);
void id_check(void);
void lower(unsigned char *);

void update(void);
void data_read(void);
void data_store(void);
void remove_data(void);

void search(void);
void id_search(void);
void name_search(void);
void author_search(void);
void lower_search(unsigned char *);

void id_delete(void);
void name_delete(void);
void id_check_delete(void);
void lower_delete(unsigned char *);
struct tm* date_st(void);
void issue_book(void);

int issue_search(void);
void issue_id_search(void);
void issue_name_search(void);
void issue_author_search(void);
void issue_lower_search(unsigned char *);
int student_data_read(void);
void issue_print(int ,char *,int,char *,char *,char*,char*);
void student_connect_book(int ,int );
void list_issue(void);
void Return_book_record(void);
void issue_return(void);
void issue_store(void);
struct Return
{

	int student_id;
	char student_name[15];
	int book_id;
	char book[15];
	char author[15];
	char date[15];
	char due_date[15];
	struct Return *next;
};

struct add
{
	unsigned int id;
	unsigned int copy;
	char book[25];
	char author[25];
	struct add *next;
};

extern struct add *hptr;
extern struct Return *rt_hptr;
extern unsigned char flag,rt_flag;
extern unsigned int x;
