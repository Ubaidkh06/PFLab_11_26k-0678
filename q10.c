#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	int month;
	int year;
} date_t;

typedef struct
{
	char medicineName[40];
	int quantityAvailable;
	float unitPrice;
	int reorderLevel;
	date_t expiry;
} medicine_t;

int main(void)
{
	int n;
	printf("input number of different medicines in stock: ");
	scanf("%d", &n);
	medicine_t *arr = malloc(sizeof(medicine_t) * n);
	
	printf("--%d--", sizeof(*arr) * n);
}

void addMedicine(medicine_t *arr, int original)
{
	int n;
	printf("how many more medicines to add: ");
	scanf("%d", &n);
	
	medicine_t *temp = realloc(arr, (original + n) * sizeof(*arr));
	
	if (temp == NULL)
	{
		printf("malloc failed");
		return;
	}
	else
	{
		arr = temp;
	}
	printf("--%d--", sizeof(*arr) * (n + original));
	
}
	
