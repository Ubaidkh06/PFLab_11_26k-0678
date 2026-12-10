#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int monthDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

typedef struct Date
{
	int day;
	int month;
	int year;
} Date;

typedef struct Checkout
{
	char bookTitle[60];
	char memberID[10];
	Date checkoutTime;
	int returnDueDays;
	Date dueDate;
} Checkout;

// prototypes:
void checkoutInput(Checkout *array, int i);
void calculateDueDate(Checkout *c);
void removeBook(Checkout *array, int removeIndex, int N);
void overdueBooks(Checkout *array, Date today, int N);
int getDays(Date d);
void userCheckouts(Checkout *array, int N);
void table(Checkout *array, int N);

int main(void)
{
	int N;
	printf("Enter initial number of checkouts (N): ");
	scanf("%d", &N);
	
	Checkout *array = malloc(sizeof(Checkout) * N);
	if (array == NULL)
	{
		printf("malloc failed\n");
		return 1;
	}
	
	
	
	int i;
	for (i = 0; i < N; i++)
	{
		
		checkoutInput(array, i);
	}
	
	int exit = 0;
	do
	{
		int option;
		printf("\n\n1) add new checkout\n");
		printf("2) return a book\n");
		printf("3) show all overude books\n");
		printf("4) display number of books currently checked out by user\n");
		printf("5) Display all records\n");
		printf("6) exit\n");
		printf("\n select option: ");
		scanf("%d", &option);
		
		Checkout *temp = NULL;
		int removeIndex;
		Date today;
		switch(option)
		{
			case 1:
				// new checkout
				N++;
				temp = realloc(array, sizeof(Checkout) * N);
				if (temp == NULL)
				{
					printf("\nmalloc failed");
					free(array);
					return 1;
				}
				array = temp;
				checkoutInput(array, N - 1);
				break;
			case 2:
				// return book
				printf("enter checkout number to return the respective book: ");
				scanf("%d", &removeIndex);
				removeBook(array, removeIndex - 1, N);
				N--;
				temp = realloc(array, sizeof(Checkout) * N);
				if (temp == NULL)
				{
					printf("\nmalloc failed");
					free(array);
					return 1;
				}
				array = temp;
				break;
			case 3:
				// show all overdue till today
				printf("enter today date (day month year): ");
				scanf("%d", &today.day);
				scanf("%d", &today.month);
				scanf("%d", &today.year);
				overdueBooks(array, today, N);
				break;
			case 4:
				// show all user checkouts
				userCheckouts(array, N);
				break;
			case 5:
				// show all
				table(array, N);
				break;
			case 6:
				exit = 1;
				break;
			default:
				printf("\nerror: enter a valid option\n");
		}
	}
	while (exit == 0);

}



void checkoutInput(Checkout *array, int i)
{
	printf("for checkout %d:\n", i + 1);
	
	int j;
	int count;
	do
	{
		count = 0;
		printf("\tEnter member ID: ");
		scanf("%s", &array[i].memberID);
		
		for (j = 0; j < i; j++)
		{
			if (strcmp(array[i].memberID, array[j].memberID) == 0)
			{
				count++;
			}
		}
		if (count >= 3)
		{
			printf("error: enter another id, members can only checkout upto 3 books\n");
		}
	}
	while (count >= 3);
	
	printf("\tEnter book title: ");
	scanf("%s", array[i].bookTitle);
	printf("\tEnter Checkout time (day month year): ");
	scanf("%d", &array[i].checkoutTime.day);
	scanf("%d", &array[i].checkoutTime.month);
	scanf("%d", &array[i].checkoutTime.year);
	printf("\tEnter return due days: ");
	scanf("%d", &array[i].returnDueDays);
	calculateDueDate(&array[i]);
	printf("\n--- Due date: %d-%d-%d ---\n", array[i].dueDate.day, array[i].dueDate.month, array[i].dueDate.year);
}

void calculateDueDate(Checkout *c)
{
	if ((c->checkoutTime.year % 4 == 0 && c->checkoutTime.year % 100 != 0) || c->checkoutTime.year % 400 == 0) // leap year
	{
		monthDays[1] = 29;
	}

	int days = c->returnDueDays;
	int c_day = c->checkoutTime.day;
	int c_month = c->checkoutTime.month;
	int c_year = c->checkoutTime.year;
	while (days > 0)
	{
		c_day++;
		if (c_day > monthDays[c_month - 1])
		{
			c_day = 1;
			c_month++;
		}
		
		if (c_month > 12)
		{
			c_month = 1;
			c_year++;
		}
		
		days--;
	}
	
	c->dueDate.day = c_day;
	c->dueDate.month = c_month;
	c->dueDate.year = c_year;
	
	monthDays[1] = 28;
}

void removeBook(Checkout *array, int removeIndex, int N)
{
	int i;
	for (i = removeIndex; i < N - 1; i++)
	{
		array[i] = array[i + 1];
	}
	printf("checkout %d removed", removeIndex + 1);
}


void overdueBooks(Checkout *array, Date today, int N)
{
	int i;
	int todayDays = getDays(today);
	int dueDays;
	int difference;
	printf("\n\n");
	for (i = 0; i < N; i++)
	{
		difference = todayDays - getDays(array[i].dueDate);
		if (difference > 0)
		{
			printf("%s is overdue, fine: Rs. %d\n", array[i].bookTitle, difference * 20);
		}
	}
}

int getDays(Date d)
{
	int days = 0;
	
	// years:
	days += (d.year - 1) * 365;
	
	int i;
	for (i = 1; i < d.year; i++)
	{
		if ((i % 4 == 0 && i % 100 != 0) || i % 400 == 0) // leap year
		{
			days++;
		}
	}
	
	// months: 
	for (i = 0; i < d.month - 1; i++)
	{
		if (i == 1)
		{
			if ((d.year % 4 == 0 && d.year % 100 != 0) || d.year % 400 == 0) // leap year
			{
				days++;
			}
		}
		days += monthDays[i];
	}
	// days:
	for (i = 0; i < d.day - 1; i++)
	{
		days++;
	}
	
	return days;
}

void userCheckouts(Checkout *array, int N)
{
	int i, j, k;
	char id[10];
	int flag;
	int count;
	for (i = 0; i < N; i++)
	{
		count = 0;
		flag = 0;
		strcpy(id, array[i].memberID);
		for (j = 0; j < i; j++)
		{
			if (strcmp(array[j].memberID, id) == 0)
			{
				flag = 1;
			}
		}
		if (flag == 1)
		{
			continue;
		}
		
		for (k = 0; k < N; k++)
		{
			if (strcmp(array[k].memberID, id) == 0)
			{
				count++;
			}
		}
		printf("member ID (%s): %d checkouts\n", array[i].memberID, count);
	}
}

void table(Checkout *array, int N)
{
	printf("\n----------------------------------------------------------\n");
	printf("book\tmember ID\tdue Date\n");
	int i;
	for (i = 0; i < N; i++)
	{
		printf("%s\t%s\t\t%d-%d-%d\n", array[i].bookTitle, array[i].memberID, array[i].dueDate);
	}
	printf("\n----------------------------------------------------------\n");
}
