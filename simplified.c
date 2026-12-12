#include <stdio.h>

char building[5][30] = {
    "Academic Block",
    "Computer Lab",
    "Electrical Lab",
    "Hostel",
    "Library"
};

float load[5] = {30, 15, 12, 25, 10};
int status[5] = {1, 1, 1, 1, 1};

void displayBuildings()
{
    int i;

    printf("\n--- Campus Buildings ---\n");

    for(i = 0; i < 5; i++)
    {
        printf("%d. %s | %.2f kW | ",
               i + 1, building[i], load[i]);

        if(status[i] == 1)
            printf("ON\n");
        else
            printf("OFF\n");
    }
}

void changeBuildingLoad()
{
    int choice;
    float newLoad;

    displayBuildings();

    printf("\nEnter building number (1-5): ");
    if(scanf("%d", &choice) != 1)
        return;

    if(choice >= 1 && choice <= 5)
    {
        printf("Enter new load: ");
        if(scanf("%f", &newLoad) != 1)
            return;

        if(newLoad >= 0)
        {
            load[choice - 1] = newLoad;
            printf("Load updated successfully.\n");
        }
        else
        {
            printf("Invalid load.\n");
        }
    }
    else
    {
        printf("Invalid building number.\n");
    }
}

float calculateTotalLoad()
{
    int i;
    float total = 0;

    for(i = 0; i < 5; i++)
    {
        if(status[i] == 1)
        {
            total = total + load[i];
        }
    }

    return total;
}

void switchBuilding()
{
    int choice;

    displayBuildings();

    printf("\nEnter building number (1-5): ");
    if(scanf("%d", &choice) != 1)
        return;

    if(choice >= 1 && choice <= 5)
    {
        if(status[choice - 1] == 1)
            status[choice - 1] = 0;
        else
            status[choice - 1] = 1;

        printf("Status changed successfully.\n");
    }
    else
    {
        printf("Invalid building number.\n");
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n===== SMART CAMPUS =====\n");
        printf("1. Display Buildings\n");
        printf("2. Change Building Load\n");
        printf("3. Switch Building ON/OFF\n");
        printf("4. Calculate Total Load\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        if(scanf("%d", &choice) != 1)
            return 1;

        switch(choice)
        {
            case 1:
                displayBuildings();
                break;

            case 2:
                changeBuildingLoad();
                break;

            case 3:
                switchBuilding();
                break;

            case 4:
                printf("Total Active Load = %.2f kW\n",
                       calculateTotalLoad());
                break;

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while(choice != 5);

    return 0;
}