//FUNCTION DECLARATIONs TO BE ADDED TO project.

/*float calculateRMS(float peak);                        -------already present
float calculateAverage(float peak);                        -------add
float singlePhasePower(float V, float I, float pf);         -------already present
float threePhasePower(float V, float I, float pf);          -------already present
void compareSingleAndThreePhase(float V1, float I1, float V3, float I3, float pf);      --------add
*/

//#include "project.h"
//RMS VALUE
float calculateRMS(float peak)
{
    float rms;
    rms = peak / 1.41421356; //peak/root2
    return rms;
}

//AVERAGE VALUE
float calculateAverage(float peak) //calculates the half-cycle average (also called average rectified value)
{
    float average;
    average = (2 * peak) / 3.14159265; //(2*peak)/pi
    return average;
}

//ACTIVE POWER
float singlePhasePower(float V, float I, float pf)
{
    float power;
    power = V * I * pf; //active P = V*I*cos(phi)
    return power;
}

//THREE PHASE POWER
float threePhasePower(float V, float I, float pf)
{
    float power;
    power = 1.732 * V * I * pf; //power = root 3 * V * I * cos(phi)
    return power;
}

//COMPARING SINGLE PHASE AND THREE PHASE POWER
void compareSingleAndThreePhase(float V1, float I1, float V3, float I3, float pf)
{
    float singlePower, threePower;
    singlePower = singlePhasePower(V1, I1, pf);
    threePower = threePhasePower(V3, I3, pf);
    printf("\n--- POWER COMPARISON ---\n");
    printf("Single Phase Power = %.2f W\n", singlePower);
    printf("Three Phase Power = %.2f W\n", threePower);
}


#include <stdio.h>
//#include "project.h"

void runACCalculations(void)
{
    int choice;
    float peak, rms;
    float V, I, pf;
    float V1, I1, V3, I3;
    do
    {
        printf("\n======= AC CALCULATION MENU =======\n");
        printf("1. Calculate RMS Value\n");
        printf("2. Calculate Average Value\n");
        printf("3. Single Phase Active Power\n");
        printf("4. Three Phase Active Power\n");
        printf("5. Compare Single Phase and Three Phase Power\n");
        printf("0. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                printf("Enter peak value: ");
                scanf("%f", &peak);
                rms = calculateRMS(peak);
                printf("RMS Value = %.2f\n", rms);
                break;

            case 2:
                printf("Enter peak value: ");
                scanf("%f", &peak);
                printf("Average Value = %.2f\n", calculateAverage(peak));
                break;

            case 3:
                printf("Enter voltage: ");
                scanf("%f", &V);
                printf("Enter current: ");
                scanf("%f", &I);
                printf("Enter power factor (0 to 1): ");
                scanf("%f", &pf);
                if(pf < 0 || pf > 1)
                {
                    printf("Invalid power factor!\n");
                    break;
                }
                printf("Single Phase Active Power = %.2f W\n", singlePhasePower(V, I, pf));
                break;

            case 4:
                printf("Enter line voltage: ");
                scanf("%f", &V);
                printf("Enter line current: ");
                scanf("%f", &I);
                printf("Enter power factor (0 to 1): ");
                scanf("%f", &pf);
                if(pf < 0 || pf > 1)
                {
                    printf("Invalid power factor!\n");
                    break;
                }
                printf("Three Phase Active Power = %.2f W\n", threePhasePower(V, I, pf));
                break;

            case 5:
                printf("Enter single phase voltage: ");
                scanf("%f", &V1);
                printf("Enter single phase current: ");
                scanf("%f", &I1);
                printf("Enter three phase line voltage: ");
                scanf("%f", &V3);
                printf("Enter three phase line current: ");
                scanf("%f", &I3);
                printf("Enter power factor (0 to 1): ");
                scanf("%f", &pf);
                if(pf < 0 || pf > 1)
                {
                    printf("Invalid power factor!\n");
                    break;
                }
                compareSingleAndThreePhase(V1, I1, V3, I3, pf);
                break;

            case 0:
                printf("Exiting AC Calculations...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 0);
}


#include <stdio.h>
//#include "project.h"
int main()
{
    runACCalculations();
    return 0;
}