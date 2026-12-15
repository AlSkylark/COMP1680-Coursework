#!/bin/bash
#
#SBATCH --job-name=Jacobi_p_gs
#SBATCH --output=./Jacobi_p_%a_gs.txt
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
            srun --cpus-per-task=8 ./jacobiParallel_${i}_O$j.out $i $i 0.0001 $n -wop -wg
        done
    done
done
