#include <stdio.h>
#include "project.h"
#include "state.h"
int main(void) {
    int c;
    float a, b;
    if (scanf("%d", &c) != 1) return 0;
    load_state();
    if (c == 3) findHighestConsumption();
    else if (c == 4) suggestEnergySaving();
    else if (c == 5) displayLoadTable();
    else if (scanf("%f%f", &a, &b) != 2 || a < 0 || b < 0) puts("Invalid input.");
    else if (c == 1) printf("Energy = %.2f kWh\n", calculateEnergy(a, b));
    else if (c == 2) detectOverload(a, b);
    return 0;
}
