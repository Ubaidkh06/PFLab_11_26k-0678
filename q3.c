#include <stdio.h>
#include <ctype.h>
#include <string.h>

typedef struct Character
{
	char name[30];
	char classType;
	int health;
	int attack;
	int defense;
	int speed;
	float powerScore;
} Character;

// prototypes:
int case_insensitive_strcmp(char *str1, char *srt2);
void printRoster(Character *arr, int n);
void printCharacterCard(Character *c);





int main(void)
{
	int N;
	printf("enter number of characters: ");
	scanf("%d", &N);
	
	Character array[N];
	
	int i, j;
	int flag;
	for (i = 0; i < N; i++)
	{
		printf("\nFor chacacter %d: \n", i + 1);
		do
		{
			flag = 1;
			printf("\tEnter name: ");
			scanf(" %29s", array[i].name);
			
			for (j = 0; j < i; j++)
			{
				if (strlen(array[i].name) == strlen(array[j].name))
				{
					flag = case_insensitive_strcmp(array[i].name, array[j].name); // 0 if same
					
					if (flag == 0)
					{
						break;
					}
				}
			}
			
		}
		while (flag == 0);
		
		do
		{
			printf("\tEnter class type (W, M, or A): ");
			scanf(" %c", &array[i].classType);
			array[i].classType = toupper(array[i].classType);
		}
		while (array[i].classType != 'W' && array[i].classType  != 'M' && array[i].classType  != 'A');

		do
		{
			printf("\tEnter health (100-1000): ");
			scanf("%d", &array[i].health);
		}
		while(array[i].health > 1000 || array[i].health < 100);
		
		
		do
		{
			printf("\tEnter attack (10-100): ");
			scanf("%d", &array[i].attack);
		}
		while(array[i].attack > 100 || array[i].attack < 10);

		do
		{
			printf("\tEnter defense (10-100): ");
			scanf("%d", &array[i].defense);
		}
		while(array[i].defense > 100 || array[i].defense < 10);

		do
		{
			printf("\tEnter speed (10-100): ");
			scanf("%d", &array[i].speed);
		}
		while(array[i].speed > 100 || array[i].speed < 10);
	}

	for (i = 0; i < N; i++)
	{
		array[i].powerScore = (array[i].health * 0.3) + (array[i].attack * 0.3) + (array[i].defense * 0.2) + (array[i].speed * 0.2);
		printf("%f\n", array[i].powerScore);
	}
	
	int high_index = 0;
	
	for (i = 0; i < N; i++)
	{
		if (array[i].powerScore > array[high_index].powerScore)
		{
			high_index = i;
		}
	}
	
	printf("%s has the highest score (%0.2f)\n", array[high_index].name, array[high_index].powerScore);
		
	int mcount = 0;
	int wcount = 0;
	int acount = 0;
	
	for (i = 0; i < N; i++)
	{
		if (array[i].classType == 'W')
		{
			wcount++;
		}
		else if (array[i].classType == 'A')
		{
			acount++;
		}
		else if (array[i].classType == 'M')
		{
			mcount++;
		}
		else
		{
			printf("error: wrong typr");
			return 1;
		}
		
		if (array[i].powerScore > 700 && array[i].attack > 80)
		{
			printf("warning: %s is overpowered", array[i].name);
		}
	}
	
	printRoster(array, N);
	printCharacterCard(&array[high_index]);
	
	return 0;
}


int case_insensitive_strcmp(char *str1, char *str2)
{
	int i;
	int len = strlen(str1);
	
	for (i = 0; i < len; i++)
	{
		if (tolower(str1[i]) != tolower(str2[i]))
		{
			return 1;
		}
	}
	return 0;
}



void printRoster(Character *arr, int n)
{
	printf("\n%-30s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s \n", "name", "classType", "health", "attack", "defense", "speed", "powerScore");
	printf("------------------------------------------------------------------------------------------------------------\n");
	int i;
	for (i = 0; i < n; i++)
	{
		printf("%-30s | %-10c | %-10d | %-10d | %-10d | %-10d | %-10.2f \n", arr[i].name, arr[i].classType, arr[i].health, arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
	}
}



void printCharacterCard(Character *c)
{
	printf("\n\n+--------------------------------------------+\n");
	printf("|	Strongest Card			     |\n");
	printf("|%-11s | %30s|\n", "name", c->name);
	printf("|%-11s | %30c|\n", "classType", c->classType);
	printf("|%-11s | %30d|\n", "health", c->health);
	printf("|%-11s | %30d|\n", "attack", c->attack);
	printf("|%-11s | %30d|\n", "defense", c->defense);
	printf("|%-11s | %30d|\n", "speed", c->speed);
	printf("|%-11s | %30d|\n", "powerScore", c->powerScore);
	printf("+--------------------------------------------+\n");
}
