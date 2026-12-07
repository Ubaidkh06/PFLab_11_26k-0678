#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

typedef struct Address
{
	char street[40];
	char city[30];
	char postalCode[10];
} Address;

typedef struct TimeStamp
{
	int hour;
	int minute;
	int second;
} TimeStamp;

struct PizzaOrder
{
	int orderID;
	char customerName[30];
	Address address;
	TimeStamp orderTime;
	TimeStamp deliveryTime;
	char pizzaSize;
	float price;
};


// prototyoes:
int citycmp(char *c1, char *c2);
void printComparison(struct PizzaOrder *a, struct PizzaOrder *b);

int main(void)
{
	struct PizzaOrder o1;
	struct PizzaOrder o2;

	printf("enter details for order 1:\n");
	printf("\torder ID: ");
	scanf("%d", &o1.orderID);

	printf("\tCustomer Name: ");
	scanf(" %29s", o1.customerName);

	printf("\tAddress (street city postalCode): ");
	scanf(" %39s %29s %9s", o1.address.street, o1.address.city, o1.address.postalCode);

	printf("\torderTime(hour minute second): ");
	scanf("%d %d %d", &o1.orderTime.hour, &o1.orderTime.minute, &o1.orderTime.second);

	printf("\tdeliveryTime(hour minute second): ");
	scanf("%d %d %d", &o1.deliveryTime.hour, &o1.deliveryTime.minute, &o1.deliveryTime.second);

	printf("\tPizza size: ");
	scanf(" %c", &o1.pizzaSize);

	printf("\tprice: ");
	scanf("%f", &o1.price);


	printf("\nenter details for order 2:\n");
	printf("\torder ID: ");
	scanf("%d", &o2.orderID);

	printf("\tCustomer Name: ");
	scanf(" %29s", o2.customerName);

	printf("\tAddress (street city postalCode): ");
	scanf(" %39s %29s %9s", o2.address.street, o2.address.city, o2.address.postalCode);

	printf("\torderTime(hour minute second): ");
	scanf("%d %d %d", &o2.orderTime.hour, &o2.orderTime.minute, &o2.orderTime.second);

	printf("\tdeliveryTime(hour minute second): ");
	scanf("%d %d %d", &o2.deliveryTime.hour, &o2.deliveryTime.minute, &o2.deliveryTime.second);

	printf("\tPizza size: ");
	scanf(" %c", &o2.pizzaSize);

	printf("\tprice: ");
	scanf("%f", &o2.price);

	int first = citycmp(o1.address.city, o2.address.city);
	
	if (first == 0)
	{
		printf("both are same cities\n");
	}
	else if (first == 1)
	{
		printf("city 1 comes first alphabetucally\n");
	}
	else if (first == 2)
	{
		printf("city 2 comes first alphabetically\n");
	}
	else
	{
		printf("error: wrong value of greater returned;\n");
		return 1;
	}
	
	// verifying postal code:
	int flag = 0;
	int i = 0;
	
	// for o1
	while (flag == 0 && i < strlen(o1.address.postalCode))
	{
		if (o1.address.postalCode[i] < 48 || o1.address.postalCode[i] > 57)
		{
			flag = 1;
			printf("error: Wrong postal code for city 1");
			return 1;
		}
		i++;
	}
	
	// for o2
	flag = 0;
	i = 0;
	
	while (flag == 0 && i < strlen(o2.address.postalCode))
	{
		if (o2.address.postalCode[i] < 48 || o2.address.postalCode[i] > 57)
		{
			flag = 1;
			printf("error: Wrong postal code for city 2");
			return 1;
		}
		i++;
	}
	
	int total_sec_1 = (o1.orderTime.hour * 60 * 60) + (o1.orderTime.minute * 60) + (o1.orderTime.second);
	int total_sec_2 = (o2.orderTime.hour * 60 * 60) + (o2.orderTime.minute * 60) + (o2.orderTime.second);
	
	if (total_sec_1 < total_sec_2)
	{
		printf("order 1 was placed earlier\n");
	}
	else if (total_sec_2 < total_sec_1)
	{
		printf("order 2 was placed earlier\n");
	}
	else
	{
		printf("both orders placed at same time\n");
	}
	
	// before swap:
	printf("\n\n-----BEFORE SWAP-----\n\n");
	printf("\n\n-----ORDER 1-----\n");
	printf("Customer name: %s\n", o1.customerName);
	
	printf("\n\n-----ORDER 2-----\n");
	printf("Customer name: %s\n", o2.customerName);
	
	// after swap:
	
	swapOrders(&o1, &o2);
	
	printf("\n\n-----AFTER SWAP-----\n\n");
	printf("\n\n-----ORDER 1-----\n");
	printf("Customer name: %s\n", o1.customerName);
	
	printf("\n\n-----ORDER 2-----\n");
	printf("Customer name: %s\n", o2.customerName);
	
	int addMin;
	do
	{
		printf("add minutes for order 1 (enter -1 to stop adding further): ");
		scanf("%d", &addMin);
		
		if (addMin == -1)
		{
			break;
		}
		
		o1.orderTime.minute += addMin;
		o1.deliveryTime.minute += addMin;
		if (o1.orderTime.minute > 59)
		{
			o1.orderTime.hour += o1.orderTime.minute / 60;
			o1.orderTime.minute %= 60;
		}
		
		
		if (o1.deliveryTime.minute > 59)
		{
			o1.deliveryTime.hour += o1.deliveryTime.minute / 60;
			o1.deliveryTime.minute %= 60;
		}
		
		
		if (o1.deliveryTime.hour >= 24)
		{
			o1.deliveryTime.hour = 0;
			printf("Next day delivery\n");
		}
		
		if (o1.orderTime.hour >= 24)
		{
			o1.orderTime.hour = 0;
		}
		
		// Order 2
		
		
		printf("add minutes for order 2 (enter -1 to stop adding further): ");
		scanf("%d", &addMin);
		if (addMin == -1)
		{
			break;
		}
		
		o2.orderTime.minute += addMin;
		o2.deliveryTime.minute += addMin;
		if (o2.orderTime.minute > 59)
		{
			o2.orderTime.hour += o2.orderTime.minute / 60;
			o2.orderTime.minute %= 60;
		}

		if (o2.deliveryTime.minute > 59)
		{
			o2.deliveryTime.hour += o2.deliveryTime.minute / 60;
			o2.deliveryTime.minute %= 60;
		}

		if (o2.deliveryTime.hour >= 24)
		{
			o2.deliveryTime.hour = 0;
			printf("Next day delivery\n");
		}

		if (o2.orderTime.hour >= 24)
		{
			o2.orderTime.hour = 0;
		}
		
		
	}
	while (1);
		
	printComparison(&o1, &o2);

	
	
	if (o1.price == o2.price)
	{
		printf("both equal price\n");
	}
	else
	{
		struct PizzaOrder *array = malloc(sizeof(struct PizzaOrder) * 2);
		array[0] = o1;
		array[1] = o2;
		int high_index = 0;
		for (i = 0; i < 2; i++)
		{
			if (array[i].price > array[high_index].price)
			{
				high_index = i;
			}
		}
		
		printf("order id: %d has higher price\n", array[high_index].orderID);
		printf("difference: %f", fabs(o1.price - o2.price));
		
		free(array);
	}




	return 0;
}


int citycmp(char *c1, char *c2)
{
	int i;
	int len;
	if (strlen(c1) < strlen(c2))
	{
		len = strlen(c1);
	}
	else
	{
		len = strlen(c2);
	}
	
	for (i = 0; i < len; i++)
	{
		if (c1[i] < c2[i])
		{
			return 1;
		}
		else if (c2[i] < c1[i])
		{
			return 2;
		}
		else
		{
			continue;
		}
	}
	return 0;
}


void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
	struct PizzaOrder temp = *a;
	*a = *b;
	*b = temp;
}


void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
	printf("\n%-18s | %-22s | %-22s\n", "Field", "Order 1", "Order 2");
	printf("---------------------------------------------------------------------\n");
	printf("%-18s | %-22d | %-22d\n", "Order ID", a->orderID, b->orderID);
	printf("%-18s | %-22s | %-22s\n", "Customer Name", a->customerName, b->customerName);
	printf("%-18s | %-22s | %-22s\n", "Street", a->address.street, b->address.street);
	printf("%-18s | %-22s | %-22s\n", "City", a->address.city, b->address.city);
	printf("%-18s | %-22s | %-22s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
	printf("%-18s | %02d:%02d:%02d               | %02d:%02d:%02d\n", "Order Time", a->orderTime.hour, a->orderTime.minute, a->orderTime.second, b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
	printf("%-18s | %02d:%02d:%02d               | %02d:%02d:%02d\n", "Delivery Time", a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second, b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
	printf("%-18s | %-22c | %-22c\n", "Pizza Size", a->pizzaSize, b->pizzaSize);
	printf("%-18s | $%-21.2f | $%-21.2f\n", "Price", a->price, b->price);
}
