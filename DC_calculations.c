#include <stdio.h>
#include <math.h>
#include "DC_calculations.h"
void ohmsLaw(void);
void seriesCircuit(void);
void parallelCircuit(void);
void simulateKCL(void);
void simulateKVL(void);
void equivalentResistance(void);
void analyseSources(void);
void simulateRL(void);
void simulateRC(void);
void buildingLoad(void);
void campusCircuit(const Building buildings[], int count);


void ohmsLaw(void) {
    int choice;
    double v, i, r;
    printf("\n1 Voltage  2 Current  3 Resistance\nChoose: ");
    if (scanf("%d", &choice) != 1) return;
    if (choice == 1) {
        printf("Current (A) and resistance (ohm): ");
        if (scanf("%lf%lf", &i, &r) != 2 || r <= 0) { puts("Invalid input."); return; }
        printf("Voltage = %.3f V\n", i * r);
    } else if (choice == 2) {
        printf("Voltage (V) and resistance (ohm): ");
        if (scanf("%lf%lf", &v, &r) != 2 || r <= 0) { puts("Invalid input."); return; }
        printf("Current = %.3f A\n", v / r);
    } else if (choice == 3) {
        printf("Voltage (V) and current (A): ");
        if (scanf("%lf%lf", &v, &i) != 2 || i == 0) { puts("Invalid input."); return; }
        printf("Resistance = %.3f ohm\n", v / i);
    } else puts("Invalid choice.");
}

void seriesCircuit(void) {
    int n, k;
    double r, total = 0, v;
    printf("Number of resistors (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) { puts("Invalid count."); return; }
    for (k = 1; k <= n; k++) {
        printf("R%d (ohm): ", k);
        if (scanf("%lf", &r) != 1 || r <= 0) { puts("Invalid resistance."); return; }
        total += r;
    }
    printf("Supply voltage (V): ");
    if (scanf("%lf", &v) != 1 || v < 0) { puts("Invalid voltage."); return; }
    printf("Equivalent resistance = %.3f ohm\n", total);
    printf("Circuit current = %.3f A\n", v / total);
    printf("Total power = %.3f W\n", v * v / total);
}

void parallelCircuit(void) {
    int n, k;
    double r, sum = 0, v, total;
    printf("Number of resistors (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) { puts("Invalid count."); return; }
    for (k = 1; k <= n; k++) {
        printf("R%d (ohm): ", k);
        if (scanf("%lf", &r) != 1 || r <= 0) { puts("Invalid resistance."); return; }
        sum += 1.0 / r;
    }
    printf("Supply voltage (V): ");
    if (scanf("%lf", &v) != 1 || v < 0) { puts("Invalid voltage."); return; }
    total = 1.0 / sum;
    printf("Equivalent resistance = %.3f ohm\n", total);
    printf("Total current = %.3f A\n", v / total);
    printf("Total power = %.3f W\n", v * v / total);
}

void simulateKCL(void) {
    int n, k;
    double current, incoming = 0, outgoing = 0;
    printf("KCL: sum of entering currents equals sum of leaving currents.\n");
    printf("Number of known entering branches (0-100): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 100) { puts("Invalid count."); return; }
    for (k = 1; k <= n; k++) {
        printf("Entering current %d (A): ", k);
        if (scanf("%lf", &current) != 1 || current < 0) { puts("Invalid current."); return; }
        incoming += current;
    }
    printf("Number of known leaving branches (0-100): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 100) { puts("Invalid count."); return; }
    for (k = 1; k <= n; k++) {
        printf("Leaving current %d (A): ", k);
        if (scanf("%lf", &current) != 1 || current < 0) { puts("Invalid current."); return; }
        outgoing += current;
    }
    current = incoming - outgoing;
    printf("Known entering total = %.3f A\n", incoming);
    printf("Known leaving total = %.3f A\n", outgoing);
    if (current >= 0) printf("Unknown branch: %.3f A LEAVING node\n", current);
    else printf("Unknown branch: %.3f A ENTERING node\n", -current);
}

void simulateKVL(void) {
    int n, k;
    double supply, drop, total = 0;
    printf("KVL: voltage rises equal voltage drops in a closed loop.\n");
    printf("Number of known voltage drops (0-100): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 100) { puts("Invalid count."); return; }
    for (k = 1; k <= n; k++) {
        printf("Voltage drop %d (V): ", k);
        if (scanf("%lf", &drop) != 1 || drop < 0) { puts("Invalid drop."); return; }
        total += drop;
    }
    printf("Supply voltage rise (V): ");
    if (scanf("%lf", &supply) != 1 || supply < 0) { puts("Invalid supply."); return; }
    printf("Known voltage drops = %.3f V\n", total);
    printf("Remaining signed voltage drop = %.3f V\n", supply - total);
    printf("KVL check: %.3f - %.3f - (%.3f) = 0 V\n", supply, total, supply-total);
    if (supply < total) puts("Negative result means the assumed unknown drop is actually a rise.");
}

void equivalentResistance(void) {
    int type, n, k;
    double r, sum = 0;
    printf("1 Series  2 Parallel\nChoose: ");
    if (scanf("%d", &type) != 1 || (type != 1 && type != 2)) { puts("Invalid choice."); return; }
    printf("Number of resistors (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) { puts("Invalid count."); return; }
    for (k = 1; k <= n; k++) {
        printf("R%d (ohm): ", k);
        if (scanf("%lf", &r) != 1 || r <= 0) { puts("Invalid resistance."); return; }
        if (type == 1) sum += r;
        else sum += 1.0 / r;
    }
    printf("Equivalent resistance = %.3f ohm\n", type == 1 ? sum : 1.0 / sum);
}

void analyseSources(void) {
    int choice;
    double source, r;
    printf("Ideal source connected to a resistive load.\n");
    printf("1 Voltage source  2 Current source\nChoose: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) { puts("Invalid choice."); return; }
    printf("Load resistance (ohm): ");
    if (scanf("%lf", &r) != 1 || r <= 0) { puts("Invalid resistance."); return; }
    if (choice == 1) {
        printf("Source voltage (V): ");
        if (scanf("%lf", &source) != 1 || source < 0) { puts("Invalid voltage."); return; }
        printf("Load current = %.3f A\n", source / r);
        printf("Load power = %.3f W\n", source * source / r);
    } else {
        printf("Source current (A): ");
        if (scanf("%lf", &source) != 1 || source < 0) { puts("Invalid current."); return; }
        printf("Load voltage = %.3f V\n", source * r);
        printf("Load power = %.3f W\n", source * source * r);
    }
}

void simulateRL(void) {
    double v, r, l, tau, t, current;
    int k;
    printf("Series RL DC step response (initial current = 0).\n");
    printf("DC step voltage (V), resistance (ohm), inductance (H): ");
    if (scanf("%lf%lf%lf", &v, &r, &l) != 3 || v < 0 || r <= 0 || l <= 0) {
        puts("Invalid values."); return;
    }
    tau = l / r;
    printf("Time constant = %.6f s\n", tau);
    printf("Time (s)\tCurrent (A)\n");
    for (k = 0; k <= 10; k++) {
        t = k * tau / 2.0;
        current = (v / r) * (1.0 - exp(-t / tau));
        printf("%.6f\t%.6f\n", t, current);
    }
}

void simulateRC(void) {
    double v, r, c, tau, t, capacitorVoltage, current;
    int k;
    printf("Series RC charging from zero volts using a DC step.\n");
    printf("DC step voltage (V), resistance (ohm), capacitance (F): ");
    if (scanf("%lf%lf%lf", &v, &r, &c) != 3 || v < 0 || r <= 0 || c <= 0) {
        puts("Invalid values."); return;
    }
    tau = r * c;
    printf("Time constant = %.6f s\n", tau);
    printf("Time (s)\tCapacitor voltage (V)\tCurrent (A)\n");
    for (k = 0; k <= 10; k++) {
        t = k * tau / 2.0;
        capacitorVoltage = v * (1.0 - exp(-t / tau));
        current = (v / r) * exp(-t / tau);
        printf("%.6f\t%.6f\t\t%.6f\n", t, capacitorVoltage, current);
    }
}

void buildingLoad(void) {
    double power, voltage, hours, rate, current, energy;
    printf("Building load (W), supply voltage (V): ");
    if (scanf("%lf%lf", &power, &voltage) != 2 || power < 0 || voltage <= 0) {
        puts("Invalid load or voltage."); return;
    }
    printf("Operating hours, electricity rate (Rs/kWh): ");
    if (scanf("%lf%lf", &hours, &rate) != 2 || hours < 0 || rate < 0) {
        puts("Invalid hours or rate."); return;
    }
    current = loadCurrent(power, voltage);
    energy = power * hours / 1000.0;
    printf("Current (DC or unity-power-factor AC) = %.3f A\n", current);
    if (power > 0) printf("Equivalent resistive load = %.3f ohm\n", voltage * voltage / power);
    else puts("Equivalent resistive load = infinite (no load)");
    printf("Energy = %.3f kWh\n", energy);
    printf("Estimated cost = Rs %.2f\n", energy * rate);
}

void module2Menu(const Building buildings[], int count) {
    int choice;
    do {
        printf("\n=== SMART CAMPUS: MODULE B ===\n");
        printf("1. Ohm's law\n2. Series circuit\n3. Parallel circuit\n");
        printf("4. KCL\n5. KVL\n6. Equivalent resistance\n");
        printf("7. Electrical sources\n8. RL step response\n");
        printf("9. RC charging response\n10. Building load and energy\n");
        printf("11. Analyse saved campus building\n");
        printf("0. Exit Module B\nChoice: ");
        if (scanf("%d", &choice) != 1) { puts("Invalid input. Exiting."); return; }
        switch (choice) {
            case 1: ohmsLaw(); break;
            case 2: seriesCircuit(); break;
            case 3: parallelCircuit(); break;
            case 4: simulateKCL(); break;
            case 5: simulateKVL(); break;
            case 6: equivalentResistance(); break;
            case 7: analyseSources(); break;
            case 8: simulateRL(); break;
            case 9: simulateRC(); break;
            case 10: buildingLoad(); break;
            case 11: campusCircuit(buildings, count); break;
            case 0: puts("Leaving Module B."); break;
            default: puts("Choose 0 to 11.");
        }
    } while (choice != 0);
}


double loadCurrent(double power, double voltage) {
    return power / voltage;
}

void campusCircuit(const Building buildings[], int count) {
    int index;
    showBuildings(buildings, count);
    printf("Select building number: ");
    if (scanf("%d", &index) != 1 || index < 1 || index > count) {
        puts("Invalid building."); return;
    }
    Building b = buildings[index-1];
    printf("Building: %s\n", b.name);
    printf("Current = %.3f A\n", loadCurrent(b.power, b.voltage));
    if (b.power > 0) printf("Equivalent resistance = %.3f ohm\n", b.voltage*b.voltage/b.power);
    else puts("No load (open circuit).");
    printf("Energy = %.3f kWh\n", b.power*b.hours/1000.0);
}
