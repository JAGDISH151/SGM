#include "project.h"
#include <stdio.h>

extern float load[5];   /* campus data, defined in simplified.c */
extern int status[5];
extern char building[5][30];   /* campus building names, defined in simplified.c */

// Rated capacity of five buildings (kW), shared by the functions below
float ratedLoad[5] = {40, 15, 15, 20, 10};

float calculateEnergy(float power, float hours) {
    float energy;
    energy = power * hours; // Energy consumption in kil0-watt-hours
    return energy; // Energy consumption in kil0-watt-hours
}

void detectOverload(float actual, float rated)
{
    float excess;

    if (actual > rated)
    {
        excess = actual - rated;

        printf("\n!!! OVERLOAD WARNING !!!\n");
        printf("Actual Load: %.2f kW\n", actual);
        printf("Rated Capacity: %.2f kW\n", rated);
        printf("Excess Load: %.2f kW\n", excess);
    }
    else if(actual == rated)
    {
        printf("\nSystem Operating at Full Capacity.\n");
        printf("Actual Load: %.2f kW\n", actual);
        printf("Rated Capacity: %.2f kW\n", rated);
    }
    else
    {
        printf("\nSystem Operating Normally.\n");
        printf("Actual Load: %.2f kW\n", actual);
        printf("Rated Capacity: %.2f kW\n", rated);
    }
}

// FUNCTION 3: Find Highest Connected Load
void findHighestConsumption(void)
{
    // Store the connected loads of five buildings
    float loads[5];
    for (int k = 0; k < 5; k++)   /* from campus data; OFF counts as 0 */
        loads[k] = status[k] ? load[k] : 0;

    float maxLoad;
    int maxIndex;
    int i;

    // Assume the first building has the highest load
    maxLoad = loads[0];
    maxIndex = 0;

    // Compare the remaining building loads
    for (i = 1; i < 5; i++)
    {
        if (loads[i] > maxLoad)
        {
            maxLoad = loads[i];
            maxIndex = i;
        }
    }

    // Display the building with the highest load
    printf("\n===== HIGHEST LOAD ANALYSIS =====\n");

    switch (maxIndex)
    {
        case 0:
            printf("Building: Academic Block\n");
            break;

        case 1:
            printf("Building: Computer Laboratory\n");
            break;

        case 2:
            printf("Building: Electrical Laboratory\n");
            break;

        case 3:
            printf("Building: Hostel\n");
            break;

        case 4:
            printf("Building: Library\n");
            break;
    }

    printf("Highest Connected Load: %.2f kW\n", maxLoad);
}

// FUNCTION 5: Energy Saving Suggestions

// FUNCTION 5: Intelligent Energy-Saving Suggestions

void suggestEnergySaving(void)
{
    // Actual power demand of five buildings (kW)
    float actualLoad[5];
    for (int k = 0; k < 5; k++)   /* from campus data; OFF counts as 0 */
        actualLoad[k] = status[k] ? load[k] : 0;

    // Rated capacity of five buildings (kW): see ratedLoad at the top of this file

    int i;
    int overloadCount = 0;

    printf("\n========================================\n");
    printf("     SMART ENERGY MANAGEMENT SYSTEM\n");
    printf("========================================\n");

    // Check each building
    for (i = 0; i < 5; i++)
    {
        printf("\n");

        if (actualLoad[i] > ratedLoad[i])
        {
            overloadCount++;

            printf("STATUS: OVERLOAD DETECTED!\n");

            switch (i)
            {
                case 0:
                    printf("Building: Academic Block\n");
                    printf("Suggestion: Check unnecessary simultaneous use of lights, fans and AC.\n");
                    break;

                case 1:
                    printf("Building: Computer Laboratory\n");
                    printf("Suggestion: Shut down idle computers and unused equipment.\n");
                    break;

                case 2:
                    printf("Building: Electrical Laboratory\n");
                    printf("Suggestion: Switch off unused experimental equipment.\n");
                    break;

                case 3:
                    printf("Building: Hostel\n");
                    printf("Suggestion: Monitor high-power appliances and avoid unnecessary simultaneous usage.\n");
                    break;

                case 4:
                    printf("Building: Library\n");
                    printf("Suggestion: Use occupancy-based lighting and efficient cooling.\n");
                    break;
            }

            printf("Actual Load: %.2f kW\n", actualLoad[i]);
            printf("Rated Capacity: %.2f kW\n", ratedLoad[i]);
            printf("Excess Load: %.2f kW\n",
                   actualLoad[i] - ratedLoad[i]);
        }
        else if (actualLoad[i] == ratedLoad[i])
        {
            printf("STATUS: OPERATING AT RATED CAPACITY\n");
            printf("Building Index: %d\n", i);
            printf("Avoid increasing additional electrical load.\n");
        }
        else
        {
            printf("STATUS: NORMAL OPERATION\n");
            printf("Building Index: %d\n", i);
            printf("No overload detected.\n");
        }
    }

    printf("\n========================================\n");
    printf("       CAMPUS ENERGY SUMMARY\n");
    printf("========================================\n");

    printf("Buildings with overload: %d\n", overloadCount);

    if (overloadCount == 0)
    {
        printf("All buildings are within rated capacity.\n");
    }
    else
    {
        printf("Attention required in %d building(s).\n",
               overloadCount);
    }

    printf("========================================\n");
}



// FUNCTION 6: Load versus rated capacity (used by the website charts)
void displayLoadTable(void)
{
    int i;

    for (i = 0; i < 5; i++)
    {
        printf("%s | %.2f | %.2f\n", building[i], status[i] ? load[i] : 0, ratedLoad[i]);
    }
}
