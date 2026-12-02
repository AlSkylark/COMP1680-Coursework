#!/bin/bash
#
#SBATCH --job-name=Jacobi2D_serial
#SBATCH --output=./Jacobi2D_serial.txt
#
#SBATCH --cpus-per-task=1
#SBATCH --ntasks=5
#SBATCH --ntasks-per-node=1
#SBATCH --nodes=1
#SBATCH --partition=COMP1680-dev

for i in 200 500 1000 2000; do
    printf "Size %dx%d\n" "$i" "$i"
    for j in 0 1 2; do
        printf "Optimisation -O%d\n" "$j"
        gcc jacobiSerial.c -O$j -fopenmp -o jacobiSerial.out
        
        #run the 5 to average
        for k in {1..5}; do
            srun --ntasks=1 --exact ./jacobiSerial.out $i $i 0.0001 -wop &
        done
        wait
    done 
    printf "\n\n"
done 
