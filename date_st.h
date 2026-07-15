#include"struct.h"
struct tm* date_st()
{
	time_t now =time(NULL);	
	struct tm *t=(localtime(&now));
	t->tm_year+=1900;
	t->tm_mon+=1;
	return t;
}
