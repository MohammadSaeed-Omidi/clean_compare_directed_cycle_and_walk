// solve_instance.h
#ifndef SOLVE_INSTANCE_H
#define SOLVE_INSTANCE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <unistd.h>
#include <igraph/igraph.h>

#define MAX_PATH_LENGTH 512
#define CSV_HEADER "Nodes,Instance,CycleOptimalValue,CycleNormalizedValue,WalkOptimalValue,WalkNormalizedValue,AbsoluteDifference,RelativeDifference\n"
#define CONCORDE_PATH "/home/lonely/Downloads/concorde/concorde-bin"

// Structure to hold TSP solution results
typedef struct {
    int nodes;
    int instance_num;
    double cycle_optimal_value;
    double cycle_normalized_value;
    double walk_optimal_value;
    double walk_normalized_value;
    long int walk_number_of_steps;
} TSPResult;

void solve_directed_to_undirected_tsp_instances(TSPResult* instance_result, long int num_vertices, int num_instance, igraph_matrix_t* directed_to_undirected_distances);
void calculate_tour_length(TSPResult* instance_result, long int num_vertices, int num_instance, igraph_matrix_t* directed_to_undirected_distances);

void solve_transformed_directed_to_undirected_tsp_instances(TSPResult* instance_result, long int num_vertices, int num_instance,
    igraph_matrix_t* directed_to_undirected_shortest_path_distances, igraph_matrix_t* directed_predecessors);
void calculate_transformed_tour_length(TSPResult* instance_result, long int num_vertices, int num_instance,
    igraph_matrix_t* directed_to_undirected_shortest_path_distances, igraph_matrix_t* directed_predecessors);

#endif // SOLVE_INSTANCE_H