#!/bin/sh
set -e
gcc -include quiet.h -Dmain=campus_main -c simplified.c -o campus.o
gcc -include quiet.h dc_web.c DC_calculations.c campus.o -o run_dc -lm
gcc -include quiet.h campus_web.c campus.o -o run_campus
gcc -include quiet.h -Dmain=old_main -c AC_calculation.c -o ac_lib.o
gcc -include quiet.h -c ac_web.c -o ac_main.o
gcc ac_main.o ac_lib.o -o run_ac
gcc -include quiet.h energy_web.c energy_management.c campus.o -o run_energy
gcc server.c transformer_calc.c -o server -lm
rm -f *.o
echo "Build done. Run ./server"
