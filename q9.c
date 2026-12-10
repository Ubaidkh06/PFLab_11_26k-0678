#include <stdio.h>
#include <stdlib.h>

typedef struct Gate 
{
	int gateID;
	int entries;
	int exits;
	int isOpen;
} Gate;

// prototypes:
void addEntries(Gate *array, int spaceInside);
int totalInside(Gate *array, int N);
void addExits(Gate *g, int total);
void printHighestAttendance(Gate *array, int N);
void gateShare(Gate *array, int N);
void sort(Gate *array, int N);
void display(Gate *array, int N);

int main(void)
{
	int N;
	printf("enter initial number of gates: ");
	scanf("%d", &N);
	
	int capacity;
	printf("enter max capacity for the venue: ");
	scanf("%d", &capacity);
	
	Gate *array = malloc(sizeof(Gate) * N);
	if (array == NULL)
	{
		printf("malloc failed\n");
		return 1;
	}
	int i;
	for (i = 0; i < N; i++)
	{
		printf("For Gate %d, Enter ID: ", i);
		scanf("%d", &array[i].gateID);
		
		printf("open gate (1 = yes, 0 = no):");
		scanf("%d", &array[i].isOpen);

		array[i].entries = 0;
		array[i].exits = 0;
	}
	
	int exit = 0;
	do
	{
		int option;
		printf("\n1) record entries at a gate\n");						// 3 (4) 6 7
		printf("2) record exits at a gate\n");							// 3 8
		printf("3) add another gate\n");									// 2
		printf("4) open a gate\n");
		printf("5) close a gate\n");									// 10
		printf("6) find gate with highest attendance\n");				// 5
		printf("7) show each gates share of attendance\n");				// 9
		printf("8) sort gates from highest to lowest attendance\n");	// 11
		printf("9) display results\n");									// 12
		printf("10) exit\n");
		printf("\nSelect an option: ");
		scanf("%d", &option);
		
		Gate *temp = NULL;
		int total;
		int id;
		int flag;
		switch(option)
		{
			case 1:
				flag = 0;
				printf("enter gate id to add entries: ");
				scanf("%d", &id);
				for (i = 0; i < N; i++)
				{
					if (array[i].gateID == id)
					{
						flag = 1;
						total = totalInside(array, N);
						addEntries(&array[i], capacity - total);
						total = totalInside(array, N);
						if ((float)total / capacity > 0.9)
						{
							printf("\n----- ALERT: attendance has reached beyond 90% capacity -----\n");
						}
						break;
					}
				}
				if (flag == 0)
				{
					printf("\nGate of this id does not exist\n");
				}
				break;
				
			case 2:
				printf("enter gate id to add entries: ");
				scanf("%d", &id);
				for (i = 0; i < N; i++)
				{
					if (array[i].gateID == id)
					{
						total = totalInside(array, N);
						addExits(&array[i], total);
					}
				}
				break;
				
			case 3:
				N++;
				temp = realloc(array, sizeof(Gate) * N);
				if (temp == NULL)
				{
					printf("malloc failed\n");
					free(array);
					return 1;
				}
				array = temp;
				
				printf("For Gate %d, Enter ID: ", N - 1);
				scanf("%d", &array[N - 1].gateID);
				
				printf("open gate (1 = yes, 0 = no):");
				scanf("%d", &array[N - 1].isOpen);
				
				array[N -1].entries = 0;
				array[N - 1].exits = 0;
				
				break;
				
			case 4:
				flag = 0;
				printf("enter gate id to open: ");
				scanf("%d", &id);
				for (i = 0; i < N; i++)
				{
					if (array[i].gateID == id)
					{
						flag = 1;
						array[i].isOpen = 1;
						break;
					}
				}
				if (flag == 0)
				{
					printf("\nGate of this id does not exist\n");
				}
				break;
				
			case 5:
				flag = 0;
				printf("\nenter gate id to close: ");
				scanf("%d", &id);
				for (i = 0; i < N; i++)
				{
					if (array[i].gateID == id)
					{
						flag = 1;
						array[i].isOpen = 0;
						break;
					}
				}
				if (flag == 0)
				{
					printf("\nGate of this id does not exist\n");
				}
				break;
				
			case 6:
				printHighestAttendance(array, N);
				break;
				
			case 7:
				gateShare(array, N);
				break;
				
			case 8:
				sort(array, N);
				break;
				
			case 9:
				display(array, N);
				break;
				
			case 10:
				exit = 1;
				break;
				
			default:
				printf("enter a valid option\n");
		}
	} while (exit == 0);
}

void addEntries(Gate *g, int spaceInside)
{
	if (g->isOpen == 0)
	{
		printf("gate is closed, open it before entering entries\n");
		return;
	}
	
	int entries;
	printf("enter number of entries: ");
	scanf("%d", &entries);
	if (entries > spaceInside)
	{
		printf("entry rejected, not enough space inside");
		return;
	}
	
	g->entries += entries;
	
}

int totalInside(Gate *array, int N)
{
	int i;
	int total = 0;
	for (i = 0; i < N; i++)
	{
		total += array[i].entries - array[i].exits;
	}
	
	return total;
}

void addExits(Gate *g, int total)
{
	int exits;
	if (g->isOpen == 0)
	{
		printf("gate is closed, open it before allowing exits\n");
		return;
	}
	
	printf("enter number of exits: ");
	scanf("%d", &exits);
	
	if (exits > total)
	{
		printf("exits rejected, exits more than people inside\n");
		return;
	}
	
	g->exits += exits;
}



void printHighestAttendance(Gate *array, int N)
{
	int i;
	int high_index = 0;
	for (i = 0; i < N; i++)
	{
		if (array[i].entries > array[high_index].entries)
		{
			high_index = i;
		}
	}
	
	printf("\nGate with highest entries: Gate ID (%d)\n", array[high_index].gateID);
}

void gateShare(Gate *array, int N)
{
	int total = 0;
	int i;
	for (i = 0; i < N; i++)
	{
		total +=array[i].entries;
	}
	printf("\n");
	for (i = 0; i < N; i++)
	{
		printf("Gate %d: %0.2f\n", array[i].gateID, (array[i].entries / (float)total) * 100);
	}
}

void sort(Gate *array, int N)
{
	Gate temp;
	int i, j;
	for (i = 0; i < N - 1; i++)
	{
		for (j = 0; j < N - 1 - i; j++)
		{
			if (array[j + 1].entries > array[j].entries)
			{
				temp = array[j];
				array[j] = array[j + 1];
				array[j + 1] = temp;
			}
		}
	}
	
	printf("\nOrder of gates by highest to lowest entries: \n");
	for (i = 0; i < N; i++)
	{
		printf("Gate %d\n", array[i].gateID);
	}
	printf("\n");
}

void display(Gate *array, int N)
{
	printf("\n\n----- Summary -----\n\n");
	printf("Gate ID \t entries \t exits \n");
	int i;
	for (i = 0; i < N; i++)
	{
		printf("%d \t\t %d \t\t %d \n", array[i].gateID, array[i].entries, array[i].exits);
	}
}
