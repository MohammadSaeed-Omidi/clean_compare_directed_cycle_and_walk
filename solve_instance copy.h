// solve_instance.h
#ifndef SOLVE_INSTANCE_H
#define SOLVE_INSTANCE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <unistd.h>



#define MAX_PATH_LENGTH 512
#define CSV_HEADER "Nodes,Instance,CycleOptimalValue,CycleNormalizedValue,WalkOptimalValue,WalkNormalizedValue,AbsoluteDifference,RelativeDifference\n"
// #define CONCORDE_PATH "/home/lonely/Downloads/concorde/concorde-bin"
#define CONCORDE_PATH "/home/lonely/Downloads/concorde-easy-build/build/concorde-bin"

// Structure to hold TSP solution results
typedef struct {
    int nodes;
    int instance_num;
    double cycle_optimal_value;
    double cycle_normalized_value;
    double walk_optimal_value;
    double walk_normalized_value;
} TSPResult;

// Structure to hold average results
typedef struct {
    int nodes;
    double avg_absolute_diff;
    double avg_relative_diff;
    int instance_count;
} AverageResult;

// Function declarations
int run_concorde(const char *tsp_filename);
int** read_edge_weights(const char* tsp_filename, int* dimension);
double calculate_tour_length(const char* sol_filename, const char* tsp_filename);
double solve_tsp_instance(const char* tsp_filename, const char* sol_filename);
void process_single_instance(int nodes, int instance_num, const char* base_dir, AverageResult* avg_results, int* avg_count);
void solve_all_instances();
void write_results_to_csv(const TSPResult* result, const char* base_dir);
void save_average_results(const AverageResult* avg_results, int avg_count, const char* base_dir);
void print_final_results(const AverageResult* avg_results, int avg_count);

#endif // SOLVE_INSTANCE_H