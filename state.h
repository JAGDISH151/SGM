/* Campus data lives in simplified.c; this keeps changes between web requests. */
#include <stdio.h>
#include <unistd.h>
extern char building[5][30];
extern float load[5];
extern int status[5];
static void load_state(void) {
    FILE *f = fopen("campus_state.txt", "r");
    if (!f) return;
    for (int i = 0; i < 5; i++)
        if (fscanf(f, "%f %d", &load[i], &status[i]) != 2) break;
    fclose(f);
}
static inline void save_state(void) {
    char tmp[48];   /* write a temporary file, then swap it in */
    snprintf(tmp, sizeof tmp, "campus_state_%ld.tmp", (long)getpid());
    FILE *f = fopen(tmp, "w");
    if (!f) return;
    for (int i = 0; i < 5; i++) fprintf(f, "%f %d\n", load[i], status[i]);
    fclose(f);
    rename(tmp, "campus_state.txt");
}
