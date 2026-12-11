#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	int month;
	int year;
} Date;

typedef struct
{
	char medicineName[40];
	int quantityAvailable;
	float unitPrice;
	int reorderLevel;
	Date expiry;
} Medicine;

int main(void)
{
	int N;
	printf("input initial number of different medicines in stock: ");
	scanf("%d", &N);
	Medicine *array = malloc(sizeof(Medicine) * N);
	if (array == NULL)
	{
		printf("mallc failed");
		return 1;
	}
	
	int i;
	for (i = 0; i< N; i++)
	{
		addMedicine(array, i);
	}
	
	int option;
	int exit = 0;
	int flag;
	Medicine *temp = NULL;
	do
	{
		printf("\n1) add medicine\n");
		printf("2) remove medicine\n");
		printf("3) compute total inventory value\n");
		printf("4) sell a medicine\n");
		printf("5) Restock medicine\n");
		printf("6) list expiring medicines and those within 3 months\n");
		printf("7) display medicine with highest stock value\n");
		printf("8) Display details of a specific medicine\n");
		printf("9) Display complete inventory and exit\n");
		printf("\nSelect an option: ");
		scanf("%d", &option);
		
		switch (option)
		{
			case 1:
				N++;
				temp = realloc(array, sizeof(Medicine) * N);
				if (temp == NULL)
				{
					printf("malloc failed\n");
					free(array);
					return 1;
				}
				array = temp;
				addMedicine(array, N - 1);
				break;
			
			case 2:
				flag = removeMedicine(array, N);
				if (flag == 0)
				{
					break;
				}
				N--;
				temp = realloc(array, sizeof(Medicine) * N);
				if (temp == NULL)
				{
					printf("malloc failed\n");
					free(array);
					return 1;
				}
				array = temp;
				break;
				 
			case 3:
				totalValue(array, N);
				break;
				
			case 4:
				sellMedicine(array, N);
				break;
			
			case 5:
				restockMedicine(array, N);
				break;
				
			case 6:
				expireIn3(array, N);
				break;
				
			case 7:
				highestStock(array, N);
				break;
				
			case 8:
				displaySpecific(array, N);
				break;
				
			case 9:
				displayInventory(array, N);
				exit = 1;
				break;
			
			default:
				printf("enter a valid option\n");
		}
	}
	while (exit == 0);	
	free(array);
	return 0;
}

void addMedicine(Medicine *array, int i)
{
	printf("\nfor medicine %d: \n", i + 1);
	
	int flag;
	int j;
	do
	{
		flag = 0;
		printf("enter medicine name: ");
		scanf("%s", array[i].medicineName);
		for (j = 0; j < i; j++)
		{
			if (strcasecmp(array[i].medicineName, array[j].medicineName) == 0)
			{
				printf("\nerror: dupelicates nota allowed, retry\n");
				flag = 1;
			}
		}
	}
	while (flag == 1);
	
	do
	{
		printf("Enter quantity available: ");
		scanf("%d", &array[i].quantityAvailable);
	} while (array[i].quantityAvailable < 0);
	
	do
	{
		printf("Enter unit price: ");
		scanf("%f", &array[i].unitPrice);
	} while (array[i].unitPrice <= 0);

	do
	{
		printf("Enter reorder level: ");
		scanf("%d", &array[i].reorderLevel);
	} while (array[i].reorderLevel < 0);
	
	do
	{
		printf("Enter expiary date (month year): ");
		scanf("%d %d", &array[i].expiry.month, &array[i].expiry.year);
	} while (array[i].expiry.month > 12 || array[i].expiry.month < 1 || array[i].expiry.year < 1);


}
	
int removeMedicine(Medicine *array, int N)
{
	char name[40];
	printf("enter medicine name to remove: ");
	scanf("%s", name);
	
	int i, j;
	int flag = 0;
	for (i = 0; i < N; i++)
	{
		if (strcasecmp(array[i].medicineName, name) == 0)
		{
			flag = 1;
			for (j = i; j < N - 1; j++)
			{
				array[j] = array[j + 1];
			}
			printf("medicine %s remmoved", name);
			return 1;
		}
	}
	
	printf("medicine %s not found", name);
	return 0;
}

void totalValue(Medicine *array, int N)
{
	int i;
	float total = 0;
	
	for (i = 0; i< N; i++)
	{
		total += array[i].quantityAvailable * array[i].unitPrice;
	}
	
	printf("\nCurent stock value: %f\n", total);
}

void sellMedicine(Medicine *array, int N)
{
	char name[40];
	printf("enter medicine name to sell: ");
	scanf("%s", name);
	
	int i;
	int quantity;
	float cost;
	for (i = 0; i< N; i++)
	{
		if (strcasecmp(array[i].medicineName, name) == 0)
		{
			printf("enter quantity to sell: ");
			scanf("%d", &quantity);
			if (quantity > array[i].quantityAvailable)
			{
				printf("error: quantity requested not available in stock\n");
				return;
			}
			
			array[i].quantityAvailable -= quantity;
			cost = quantity * array[i].unitPrice;
			printf("\n--- BILL ---\n");
			printf("Rs. %f\n", cost);
			
			if (array[i].quantityAvailable < array[i].reorderLevel)
			{
				printf("\n--- ALERT: quantity of medicine %s below its reorder level ---\n", array[i].medicineName);
			}
			return;
		}
	}
	
	printf("medicine %s not found\n", name);
	
	
}


void restockMedicine(Medicine *array, int N)
{
	char name[40];
	
	printf("enter medicine name to restock: ");
	scanf("%s", name);
	
	int i;
	int quantity;
	
	for (i = 0; i < N; i++)
	{
		if (strcasecmp(name, array[i].medicineName) == 0)
		{
			do
			{
				printf("enter quantity to restock: ");
				scanf("%d", &quantity);
			}
			while (quantity < 0);
			
			array[i].quantityAvailable += quantity;
			return;
		}
	}
	
	printf("medicine %s not found", name);
	return;
}

void expireIn3(Medicine *array, int N)
{
	int i;
	Date today;
	Date temp;
	printf("enter today (month year): ");
	scanf("%d %d", &today.month, &today.year);
	
	printf("\nList of medicines expired or expiring in next 3 months: \n");
	int j;
	for (i = 0; i < N; i++)
	{
		temp = array[i].expiry;
		for (j = 0; j < 3; j++)
		{
			temp.month--;
			if (temp.month == 0)
			{
				temp.month = 12;
				temp.year--;
			}
		}
		
		if (temp.year < today.year)
		{
			printf("%s\n", array[i].medicineName);
		}
		else if (temp.year == today.year)
		{
			if (temp.month <= today.month)
			{
				printf("%s\n", array[i].medicineName);
			}
		}
	}
}

void highestStock(Medicine *array, int N)
{
	int i;
	int high_index = 0;
	for (i = 0; i < N; i++)
	{
		if (array[i].quantityAvailable > array[high_index].quantityAvailable)
		{
			high_index = i;
		}
	}
	printf("\nMedicine with higehst stock: %s\n", array[high_index].medicineName);
}

void displaySpecific(Medicine *array, int N)
{
	int i; 
	char name[40];
	printf("enter medicine name to search: ");
	scanf("%s", name);
	
	for (i = 0; i < N; i++)
	{
		if (strcasecmp(array[i].medicineName, name) == 0)
		{
			printf("\nName: %s\nQuantity available: %d\nUnit price: %f\nReorder level: %d\nExpiary month, year: %d:%d\n", array[i].medicineName, array[i].quantityAvailable, array[i].unitPrice, array[i].reorderLevel, array[i].expiry.month, array[i].expiry.year);
			return;
		}
	}
	printf("\nmedicine %s not found\n", name);
}

void displayInventory(Medicine *array, int N)
{
	int i;
	for (i = 0; i < N; i++)
	{
		printf("\nmedicine %d\n:", i + 1);
		printf("\tName: %s\n", array[i].medicineName);
		printf("\tQuantity available: %d\n", array[i].quantityAvailable);
		printf("\tUnit price: %f\n", array[i].unitPrice);
		printf("\tReorder Level: %d\n", array[i].reorderLevel);
		printf("\tExpiary: %d:%d\n\n", array[i].expiry.month, array[i].expiry.year);
	}
}
