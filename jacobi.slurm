#!/bin/bash
#
#SBATCH --job-name=Jacobi2D_serial
#SBATCH --output=./Jacobi2D_serial.txt
#
#SBATCH --cpus-per-task=1
#SBATCH --ntasks=1
#SBATCH --ntasks-per-node=1
#SBATCH --nodes=1
#SBATCH --partition=COMP1680-dev

for i in 200 500 1000 2000; do
    printf Size $i
    for j in 0 1 2; do
        gcc jacobiSerial.c -O$j -fopenmp -o jacobiSerial.out
        for k in {1..5}; do
            srun ./jacobiSerial.out $i $i 0.0001 -wop
        done
    done 
    printf \n\n
done 
