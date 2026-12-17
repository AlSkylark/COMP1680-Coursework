#!/bin/bash

# This SLURM script is only a copy of jacobi_p.slurm,
# which I copied from the original jacobi_s.slurm. 
# During development and coursework I created several 
# smaller versions to run jobs that would time out, 
# especially during the testing of 2000x2000 grids
# and for serial and parallel versions. 
# To see all files and history please go to the GitHub repo:
# https://github.com/AlSkylark/COMP1680-Coursework 

#SBATCH --job-name=Jacobi_p
#SBATCH --output=./Jacobi_p_%a.txt
#SBATCH --cpus-per-task=8
#SBATCH --ntasks=1
#SBATCH --nodes=1
#SBATCH --partition=COMP1680-omp
#SBATCH --time=04:00:00
#SBATCH --array=0-3

sizes=(200 500 1000 2000)
i=${sizes[$SLURM_ARRAY_TASK_ID]}

printf "Size %dx%d on %s\n" "$i" "$i" "$SLURMD_NODENAME"
for j in 0 1 2; do
    printf "Optimisation -O%d\n" "$j"
    gcc jacobiParallel.c -O$j -fopenmp -o jacobiParallel_${i}_O$j.out
    for n in 1 2 4 8; do
        printf "Threads %d\n" "$n"
        for k in {1..5}; do
            srun --cpus-per-task=8 ./jacobiParallel_${i}_O$j.out $i $i 0.0001 $n -wop 
        done
    done
done
