#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "DC_calculations.h"
#include "state.h"
void campusCircuit(const Building buildings[], int count);
void ohmsLaw(void), seriesCircuit(void), parallelCircuit(void), simulateKCL(void), simulateKVL(void),
     equivalentResistance(void), analyseSources(void), simulateRL(void), simulateRC(void), buildingLoad(void);
void showBuildings(const Building b[], int count) {
    for (int i = 0; i < count; i++) printf("%d. %s\n", i + 1, b[i].name);
}
/* Reads supply voltage and hours, then builds the list from campus data */
static void savedBuilding(void) {
    double v, h;
    int n;
    Building b[5];
    if (scanf("%lf%lf%d", &v, &h, &n) != 3 || v <= 0 || h < 0 || n < 1 || n > 5) { puts("Invalid input."); return; }
    load_state();
    for (int i = 0; i < 5; i++) {
        strcpy(b[i].name, building[i]);
        b[i].power = status[i] ? load[i] * 1000.0 : 0;   /* kW to W */
        b[i].voltage = v;
        b[i].hours = h;
    }
    char text[16];
    snprintf(text, sizeof text, "%d", n);
    char in[48];
    snprintf(in, sizeof in, "run_input_%ld.txt", (long)getpid());
    FILE *f = fopen(in, "w");
    if (!f) return;
    fputs(text, f);
    fclose(f);
    if (freopen(in, "r", stdin)) campusCircuit(b, 5);
    unlink(in);
}
int main(void) {
    void (*run[])(void) = { ohmsLaw, seriesCircuit, parallelCircuit, simulateKCL, simulateKVL,
        equivalentResistance, analyseSources, simulateRL, simulateRC, buildingLoad };
    int c;
    if (scanf("%d", &c) == 1 && c >= 1 && c <= 10) run[c - 1]();
    else if (c == 11) savedBuilding();
    return 0;
}
