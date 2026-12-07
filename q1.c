#include <stdio.h>



typedef struct
{
	char customerName[30];
	int cardNumber;
	int cupsBought;
	float totalSpent;
} loyaltyCard;

void addCups(loyaltyCard *c, int cups, float pricePerCup);
void printCard(loyaltyCard c);

int main(void)
{
	loyaltyCard c1;
	loyaltyCard c2;
	
	printf("For customer 1: \n");
	printf("	Enter name: ");
	scanf("%s", c1.customerName);
	printf("	Enter card number: ");
	scanf("%d", &c1.cardNumber);
	printf("	Enter cups bought: ");
	scanf("%d", &c1.cupsBought);
	printf("	Enter total spent: ");
	scanf("%f", &c1.totalSpent);
	
	
	printf("\nFor customer 2: \n");
	printf("	Enter name: ");
	scanf("%s", c2.customerName);
	printf("	Enter card number: ");
	scanf("%d", &c2.cardNumber);
	printf("	Enter cups bought: ");
	scanf("%d", &c2.cupsBought);
	printf("	Enter total spent: ");
	scanf("%f", &c2.totalSpent);
	
	if (c1.cupsBought > c2.cupsBought)
	{
		printf("\n%s (id: %d) has bought more cups\n", c1.customerName, c1.cardNumber);
	}
	else if (c1.cupsBought < c2.cupsBought)
	{
		
		printf("\n%s (id: %d) has bought more cups\n", c2.customerName, c2.cardNumber);
	}
	else
	{
		printf("\nboth of them bougght equal number of cups\n");
	}
	
	printCard(c1);
	
	printCard(c2);
	
	float c1_avg = c1.totalSpent / c1.cupsBought;
	printf("\n\naverage for c1: %0.2f\n", c1_avg);
	
	float c2_avg = c2.totalSpent / c2.cupsBought;
	printf("\n\naverage for c2: %0.2f\n", c2_avg);
	
	int tier_i;
	if (c1.cupsBought > 0)
	{
		if (c1.cupsBought > 9)
		{
			if (c1.cupsBought > 24)
			{
				if (c1.cupsBought > 49)
				{
					tier_i = 4;
				}
				else
				{
					tier_i = 3;
				}
			}
			else
			{
				tier_i = 2;
			}
		}
		else
		{
			tier_i = 1;
		}	
	}
	else
	{
		tier_i = -1;
	}
	
	char *tier = NULL;
	switch(tier_i)
	{
		case 1:
			tier = "bronze";
			break;
		case 2:
			tier = "silver";
			break;
		case 3:
			tier = "gold";
			break;
		case 4:
			tier = "platinum";
			break;
		default:
			printf("\nerror: incorrect number of cups");
			return 1;	
	}
	
	printf("\nTier for c1: %s\n", tier);
	
	
	if (c2.cupsBought > 0)
	{
		if (c2.cupsBought > 9)
		{
			if (c2.cupsBought > 24)
			{
				if (c2.cupsBought > 49)
				{
					tier_i = 4;
				}
				else
				{
					tier_i = 3;
				}
			}
			else
			{
				tier_i = 2;
			}
		}
		else
		{
			tier_i = 1;
		}	
	}
	else
	{
		tier_i = -1;
	}
	
	tier = NULL;
	switch(tier_i)
	{
		case 1:
			tier = "bronze";
			break;
		case 2:
			tier = "silver";
			break;
		case 3:
			tier = "gold";
			break;
		case 4:
			tier = "platinum";
			break;
		default:
			printf("\nerror: incorrect number of cups");
			return 1;	
	}
	printf("\nTier for c2: %s\n", tier);
	
	int cups;
	printf("add more cups to c1: ");
	scanf("%d", &cups);
	addCups(&c1, cups, c1_avg);
	
	printf("add more cups to c2: ");
	scanf("%d", &cups);
	addCups(&c2, cups, c2_avg);
	
	int temp = c1.cupsBought;
	while (temp / 10 != 0) // loop if cups/10 not 0
	{
		c1.cupsBought += 1;
		temp -= 10;
	}
	
	temp = c2.cupsBought;
	while (temp / 10 != 0) // loop if cups/10 not 0
	{
		c2.cupsBought += 1;
		temp -= 10;
	}
	
	printCard(c1);
	printCard(c2);

	
	
	return 0;
}


void printCard(loyaltyCard c)
{
	printf("\n\n\n\n====================================\n\n");
	printf("	BREW HAVEN LOYALTY CARD	");
	printf("\n\n====================================\n\n");
	printf("Name: %s\n", c.customerName);
	printf("Card #: %d\n", c.cardNumber);
	printf("Cups: %d\n", c.cupsBought);
	printf("Spent: Rs. %0.2f", c.totalSpent);
	printf("\n\n====================================\n\n");
}


void addCups(loyaltyCard *c, int cups, float pricePerCup)
{
	c->cupsBought += cups;
	c->totalSpent += cups * pricePerCup;
}
