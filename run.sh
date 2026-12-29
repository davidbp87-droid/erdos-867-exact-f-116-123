#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
gcc -O3 -march=native -fopenmp -o solver solver.c
gcc -O3 -march=native -o verify2 verify2.c
# smoke decisions with known answers: f(60)=36, so K=37 infeasible
if nice -n 10 ./solver 60 37 22; then echo "SMOKE FAILED"; exit 1; fi
if nice -n 10 ./verify2 60 37; then echo "SMOKE2 FAILED"; exit 1; fi
echo "RUN PASS"
