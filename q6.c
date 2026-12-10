#include <stdio.h>
#include <stdlib.h>

typedef struct Reading
{
	int hour;
	int minute;
	float temp;
} Reading;

// prototypes
void addReading(Reading *array, int i);
void removeReading(Reading *array, int N);
void summary(Reading *array, int N);


int main(void)
{
	int N;
	printf("Enter number of initial readings (N): ");
	scanf("%d", &N);
	
	Reading *array = malloc(sizeof(Reading) * N);
	if (array == NULL)
	{
		printf("malloc failed");
		return 1;
	}
	
	int i, j;
	for (i = 0; i < N; i++)
	{
		printf("Enter reading %d: ", i + 1);
		scanf("%f", &array[i].temp);
		
		if (i > 0)
		{
			if (array[i].temp - array[i - 1].temp > 5 || array[i].temp - array[i - 1].temp < -5)
			{
				printf("\nALERT: Sudden change of temperature!!!\n");
			}
		}
		
		int flag;
		do
		{
			flag = 0;
			printf("Enter time of occurance (hour minute): ");
			scanf("%d", &array[i].hour);
			scanf("%d", &array[i].minute);
			
			if (array[i].hour > 23 || array[i].hour < 0)
			{
				printf("incorrect hour entered, retry\n");
				flag = 1;
				continue;
			}
			
			if (array[i].minute > 59 || array[i].minute < 0)
			{
				printf("incorrect minute entered, retry\n");
				flag = 1;
				continue;
			}
			
			for (j = 0; j < i; j++)
			{
				if (array[j].hour > array[i].hour)
				{
					printf("incorect hour entered, time must be greater than previous values\n");
					flag = 1;
					continue;
				}
				else if (array[j].hour == array[i].hour)
				{
					if (array[j].minute >= array[i].minute)
					{
						printf("incorect minute entered, time must be greater than previous values\n");
						flag = 1;
						continue;
					}
				}
			}
			
		}
		while (flag == 1);
	}
	
	
	int exit = 0;
	int option;
	Reading *temp = NULL;
	do 
	{
		printf("\n\n1) Add more readings\n");
		printf("2) Remove a reading\n");
		printf("3) exit and generate summary\n");
		printf("\nSelect option (1-3): ");
		scanf("%d", &option);
		
		switch (option)
		{
			case 1:
				temp = realloc(array, sizeof(Reading) * (N + 1));
				if (temp == NULL)
				{
					printf("malloc failed");
					free(array);
					return 1;
				} 
				array = temp;
				addReading(array, N);
				N++;
				break;
			
			case 2:
				removeReading(array, N);
				N--;
				temp = realloc(array, sizeof(Reading) * N);
				if (temp == NULL)
				{
					printf("malloc failed");
					free(array);
					return 1;
				}
				array = temp;
				break;
				
			case 3:
				summary(array, N);
				exit = 1;
				break;
				
			default:
				printf("\nEnter valid option");
		}
	}
	while (exit == 0);
	free(array);
}




void addReading(Reading *array, int i)
{
	
	printf("Enter reading %d: ", i + 1);
	scanf("%f", &array[i].temp);
	
	int flag;
	int j;
	do
	{
		flag = 0;
		printf("Enter time of occurance (hour minute): ");
		scanf("%d", &array[i].hour);
		scanf("%d", &array[i].minute);
		
		if (array[i].hour > 23 || array[i].hour < 0)
		{
			printf("incorrect hour entered, retry\n");
			flag = 1;
			continue;
		}
		
		if (array[i].minute > 59 || array[i].minute < 0)
		{
			printf("incorrect minute entered, retry\n");
			flag = 1;
			continue;
		}
		
		for (j = 0; j < i; j++)
		{
			if (array[j].hour > array[i].hour)
			{
				printf("incorect hour entered, time must be greater than previous values\n");
				flag = 1;
				break;
			}
			else if (array[j].hour == array[i].hour)
			{
				if (array[j].minute >= array[i].minute)
				{
					printf("incorect minute entered, time must be greater than previous values\n");
					flag = 1;
					break;
				}
			}
		}
		
	}
	while (flag == 1);
	
	printf("\n Reading (%f) added at time (%d:%d)\n", array[i].temp, array[i].hour, array[i].minute);
}




void removeReading(Reading *array, int N)
{
	float reading;
	printf("Enter reading to remove: ");
	scanf("%f", &reading);
	
	int i, j;
	int flag = 0;
	for (i = 0; i < N; i++)
	{
		if (reading == array[i].temp)
		{
			flag = 1;
			for (j = i; j < N - 1; j++)
			{
				array[j] = array[j + 1];
			}
			printf("(%f) reading removed\n", reading);
		}
	}
	
	if (flag == 0)
	{
		printf("this reading was not found\n");
	}
}





void summary(Reading *array, int N)
{
	float Hthreshold, Lthreshold;
	printf("\nEnter high alert threshold: ");
	scanf("%f", &Hthreshold);
	
	printf("\nEnter low alert threshold: ");
	scanf("%f", &Lthreshold);
	
	int HTcount = 0;
	int LTcount = 0;
	int high_index = 0;
	int low_index = 0;
	float temp_sum = 0;
	
	int i;
	for (i = 0; i< N; i++)
	{
		temp_sum += array[i].temp;
		if (array[i].temp > array[high_index].temp)
		{
			high_index = i;
		}
		
		if (array[i].temp < array[low_index].temp)
		{
			low_index = i;
		}
		
		if (array[i].temp > Hthreshold)
		{
			HTcount++;
		}
		
		if (array[i].temp < Lthreshold)
		{
			LTcount++;
		}
	}
	
	printf("\nhighest temperature: (%f) at time (%d:%d)", array[high_index].temp, array[high_index].hour, array[high_index].minute);
	printf("\nlowest temperature: (%f) at time (%d:%d)", array[low_index].temp, array[low_index].hour, array[low_index].minute);
	printf("\nNumber of readings above high threshold: %d", HTcount);
	printf("\nNumber of readings below low threshold: %d", LTcount);
	printf("\nAverage temperature: %f", temp_sum / N);
	printf("\nTemperature range: %f", array[high_index].temp - array[low_index].temp);
	
	
	int current = 0;
	int best = 0;
	int position = 0;
	for (i = 0; i < N; i++)
	{
		if (array[i].temp > Hthreshold)
		{
			current++;
			if (current > best)
			{
				best = current;
				position = i;
			}
		}
		else
		{
			current = 0;
		}
	}
	printf("\n---%d---\n", position);
	printf("\nlongest streak: (%d), from reading (%d) to reading (%d)", best, position - best + 2, position + 1);
}
