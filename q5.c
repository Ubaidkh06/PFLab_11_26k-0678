#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
typedef struct Seat
{
	char *studentName;
	char rollNumber[15];
	char seatNumber[12];
	int hallNumber;
} Seat;

// prototypes:
int isValidRoll(const char *roll);
void sort(Seat *array, int N);
display(Seat *array, int N, int capacity);

int main(void)
{
	int capacity;
	int N;
	
	printf("Enter capacity of each hall: ");
	scanf("%d", &capacity);
	printf("\nEnter initial number of students: ");
	scanf("%d", &N);
	
	Seat *array = malloc(sizeof(Seat) * N);
	if (array == NULL)
	{
		printf("malloc failed");
		return 1;
	}
	int i, j;
	int currentHallNumber = 1;
	int currentSeatNumber = 1;
	char name[100];
	int flag;
	
	for (i = 0; i < N; i++)
	{
		printf("\nFor student %d: \n", i + 1);
		
		do
		{
			flag = 1;
			printf("\tEnter rollNmber (6-12 alphanumeric): ");
			scanf("%s", array[i].rollNumber);
			
			for (j = 0; j < i; j++)
			{
				if (strcasecmp(array[i].rollNumber, array[j].rollNumber) == 0)
				{
					flag = 0;
				}
			}
		}
		while (!isValidRoll(array[i].rollNumber) || flag == 0);

		printf("\tEnter Name: ");
		scanf("%s", name);
		
		array[i].studentName = malloc(sizeof(char) * (strlen(name) + 1));
		strcpy(array[i].studentName, name);
	}
	
	sort(array, N);
	
	for (i = 0; i < N; i++)
	{
		if (currentSeatNumber > capacity)
		{
			currentHallNumber++;
			currentSeatNumber = 1;
		}
		
		snprintf(array[i].seatNumber, sizeof(array[i].seatNumber), "H%d-S%02d", currentHallNumber, currentSeatNumber);
		currentSeatNumber++;
		array[i].hallNumber = currentHallNumber;
		printf("%s\n", array[i].seatNumber);
	}
	
	
	int addStudents;
	printf("\nEnter number of additional students: ");
	scanf("%d", &addStudents);
	
	Seat *temp = realloc(array, sizeof(Seat) * (N + addStudents));
	if (temp == NULL)
	{
		printf("malloc failed");
		return 1;
	}
	array = temp;
	
	char id[15];
	printf("Enter student rollNumber to remove: ");
	scanf("%s", id);
	flag = 0;
	char temp_seat[12];
	for (i = 0; i < N; i++)
	{
		if (strcasecmp(array[i].rollNumber, id) == 0)
		{
			free(array[i].studentName);
			flag = 1;
			for (j = i + 1; j < N; j++)
			{
				strcpy(temp_seat, array[j - 1].seatNumber);
				array[j - 1] = array[j];
				strcpy(array[j - 1].seatNumber, temp_seat);
			}
			N--;
			temp = realloc(array, sizeof(Seat) * (N + addStudents - 1));
			if (temp == NULL)
			{
				printf("malloc failed");
				return 1;
			}
			array = temp;
			break;
		}
	}
	if (flag == 0)
	{
		printf("Not found");
	}	
	
	printf("\nEnter roll number to search the students seat: ");
	scanf("%s", id);
	
	flag = 0;
	for (i = 0; i < N - 1; i++)
	{
		if (strcasecmp(array[i].rollNumber, id) == 0)
		{
			printf("\nSeat: %s", array[i].seatNumber);
			flag = 1;
			break;
		}
	}
	if (flag == 0)
	{
		printf("Not found");
	}
	
	display(array, N, capacity);
	
	for (i = 0; i < N - 1; i++)
	{
		free(array[i].studentName);
	}
	free(array);
	return 0;
}





int isValidRoll(const char *roll)
{
	int i;
	if (strlen(roll) > 12 || strlen(roll) < 6)
	{
		return 0; // not valid
	}
	
	for (i = 0; i < strlen(roll); i++)
	{
		if (isalnum(roll[i]) == 0)
		{
			return 0; // the character is not alphanumeric to not valid
		}
	}
	return 1;
}


void sort(Seat *array, int N)
{
	int i, j;
	Seat temp;
	for (i = 0; i < N - 1; i++)
	{
		for (j = 0; j < N - 1 - i; j++)
		{
			if (strcasecmp(array[j].rollNumber, array[j + 1].rollNumber) > 0)
			{
				temp = array[j];
				array[j] = array[j + 1];
				array[j + 1] = temp;
			}
		}
	}
}


display(Seat *array, int N, int capacity)
{
	int i, j;
	int count = 0;
	for (i = 0; i < ceil(N / capacity); i++)
	{
		printf("\n\n----- Hall %d -----\n\n", i + 1);
		for (j = 0; j < capacity; j++)
		{
			if (count < N)
			{
				printf("Roll: %s, Seat: %s, Name: %s\n", array[count].rollNumber, array[count].seatNumber, array[count].studentName);
				count++;
			}
		}
	}
			
			
}
