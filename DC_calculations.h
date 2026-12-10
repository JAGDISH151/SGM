#ifndef DC_CALCULATIONS_H
#define DC_CALCULATIONS_H
typedef struct { char name[30]; double power, voltage, hours; } Building;
void showBuildings(const Building buildings[], int count);
void module2Menu(const Building buildings[], int count);
double loadCurrent(double power, double voltage);
#endif
