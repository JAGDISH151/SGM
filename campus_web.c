#include "project.h"
#include "state.h"
#include <fcntl.h>
#include <sys/file.h>
void switchBuilding(void);
int main(void) {
    int c;
    if (scanf("%d", &c) != 1) return 0;
    flock(open("campus.lock", O_CREAT | O_RDWR, 0600), LOCK_EX);   /* wait for our turn */
    load_state();
    if (c == 1) displayBuildings();
    if (c == 2) changeBuildingLoad();
    if (c == 3) switchBuilding();
    if (c == 4) printf("Total Active Load = %.2f kW\n", calculateTotalLoad());
    if (c == 2 || c == 3) save_state();
    return 0;
}
