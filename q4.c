#include <stdio.h>
#include <ctype.h>

typedef struct Device
{
	char deviceName[30];
	char deviceType;
	float powerRating;
	int isOn;
	int level;
	float hoursUsed;
} Device;

// prototypes:
void toggleDevice(Device *d);
void setLevel(Device *d, int newLevel);
float calculatePowerUsage(Device *d, float hours);
void updateHours(Device *d, float hours);
void printDeviceStatus(Device *d);
void masterOff(Device *devices, int n);

int main(void)
{
	int N;
	int i;

	printf("enter number of devices: ");
	scanf("%d", &N);

	Device array[N];
	for (i = 0; i < N; i++)
	{
		printf("\nFor device %d:\n", i + 1);

		printf("\tEnter device name: ");
		scanf(" %29s", array[i].deviceName);

		printf("\tEnter device type ('L' = Light, 'F' = Fan, 'C' = AC): ");
		scanf(" %c", &array[i].deviceType);
		array[i].deviceType = toupper(array[i].deviceType);

		printf("\tEnter power rating (watts when ON): ");
		scanf("%f", &array[i].powerRating);

		printf("\tEnter state (1 = ON, 0 = OFF): ");
		scanf("%d", &array[i].isOn);

		printf("\tEnter level (0-5): ");
		scanf("%d", &array[i].level);

		printf("\tEnter hours used today: ");
		scanf("%f", &array[i].hoursUsed);
	}

	Device *ptr = NULL;
	int onCount = 0;
	int power_high_index = 0;
	int hours_high_index = 0;
	float totalWh = 0.0f;
	float highestUsage = 0.0f;

	for (i = 0; i < N; i++)
	{
		ptr = &array[i];

		if (ptr->isOn)
		{
			onCount++;
		}

		float usage = calculatePowerUsage(ptr, ptr->hoursUsed);
		totalWh += usage;

		if (usage > highestUsage)
		{
			highestUsage = usage;
			power_high_index = i;
		}

		if (ptr->hoursUsed > array[hours_high_index].hoursUsed)
		{
			hours_high_index = i;
		}

		if (ptr->hoursUsed > 8)
		{
			printf("\nWarning: %s has exceeded 8 hours\n", ptr->deviceName);
		}
	}

	printf("\nDevices ON: %d\n", onCount);
	printf("Highest power consumption: %s (%.2f Wh)\n", array[power_high_index].deviceName, highestUsage);
	printf("Highest hours used: %s (%.1f hrs)\n", array[hours_high_index].deviceName, array[hours_high_index].hoursUsed);
	printf("Total energy cost: Rs. %.2f\n", (totalWh / 1000.0f) * 15.0f);

	return 0;
}

void toggleDevice(Device *d)
{
	if (d->isOn == 0) // is off right now
	{
		d->isOn = 1;
		d->level = 3;
	}
	else if (d->isOn == 1)
	{
		d->isOn = 0;
		d->level = 0;
	}
	else
	{
		printf("error: wrong ison value");
	}

	return;
}

void setLevel(Device *d, int newLevel)
{
	if (newLevel > 5 || newLevel < 0)
	{
		printf("error: wrong value for newLevel entered (must be between 0-5)");
		return;
	}

	if (d->isOn == 0)
	{
		printf("error: the devise is off right now, turn it on first to change level");
		return;
	}

	d->level = newLevel;
	return;
}

float calculatePowerUsage(Device *d, float hours)
{
	if (d->isOn == 0)
	{
		return 0;
	}
	else
	{
		return d->powerRating * hours * (d->level / 5.0f);
	}
}

void updateHours(Device *d, float hours)
{
	if (d->isOn == 0)
	{
		return;
	}
	else
	{
		d->hoursUsed += hours;
	}
}

void printDeviceStatus(Device *d)
{
	if (d->deviceType == 'L')
	{
		printf("Living Room Light [Light] : ");
	}
	else if (d->deviceType == 'F')
	{
		printf("Living Room Fan [Fan] : ");
	}
	else if (d->deviceType == 'C')
	{
		printf("Living Room AC [AC] : ");
	}
	else
	{
		printf("\nerror: wrong device type selected\n");
		return;
	}

	if (d->isOn == 1)
	{
		printf("ON ");
	}
	else if (d->isOn == 0)
	{
		printf("OFF ");
	}
	else
	{
		printf("\nerror: wrong ison value entered");
		return;
	}

	printf("(Level %d) : %.0fW : %.1f hrs", d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n)
{
	int i;
	for (i = 0; i < n; i++)
	{
		devices->isOn = 0;
		devices->level = 0;
		devices++;
	}
}
