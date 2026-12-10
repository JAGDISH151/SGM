float calculateRMS(float), calculateAverage(float);
float singlePhasePower(float, float, float), threePhasePower(float, float, float);
void compareSingleAndThreePhase(float, float, float, float, float);
int main(void) {
    int c, n = 0;
    float a[5];
    if (scanf("%d", &c) != 1) return 0;
    while (n < 5 && scanf("%f", &a[n]) == 1) n++;
    int need = (c == 1 || c == 2) ? 1 : (c == 3 || c == 4) ? 3 : 5;
    if (c < 1 || c > 5 || n != need) { puts("Invalid input."); return 0; }
    if (need > 1 && (a[n-1] < 0 || a[n-1] > 1)) { puts("Invalid power factor!"); return 0; }
    if (c == 1) printf("RMS Value = %.2f\n", calculateRMS(a[0]));
    if (c == 2) printf("Average Value = %.2f\n", calculateAverage(a[0]));
    if (c == 3) printf("Single Phase Active Power = %.2f W\n", singlePhasePower(a[0], a[1], a[2]));
    if (c == 4) printf("Three Phase Active Power = %.2f W\n", threePhasePower(a[0], a[1], a[2]));
    if (c == 5) compareSingleAndThreePhase(a[0], a[1], a[2], a[3], a[4]);
    return 0;
}
