// shortest_path.h
#ifndef SHORTEST_PATH_H
#define SHORTEST_PATH_H

#include <igraph/igraph.h>
#include <unistd.h>   // For access() and getcwd()
#include <fcntl.h>    // For F_OK and R_OK constants
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include <string.h>          // For string functions
#include <stdlib.h>          // For atol()
#include "create_instance.h"  // For create_dir() declaration
#include <dirent.h>

#define MAX_FILENAME_LENGTH 512

// Function declarations
void create_directed_weighted_graph(igraph_t* directed_graph,
                                    igraph_vector_int_t* directed_edges, 
                                    igraph_vector_t* directed_weights,
                                    igraph_matrix_t* directed_distances,  // Changed from int** to igraph_matrix_t*
                                    long int n_vertices);

void calculate_directed_shortest_path_weights(igraph_t* directed_graph, igraph_vector_t* directed_weights, igraph_matrix_t* directed_shortest_path_distances);

void save_transformed_tsp_instance(int num_vertices, int num_instance, igraph_matrix_t* directed_shortest_path_distances); 

void create_directed_predecessors_matrix(igraph_t* directed_graph, igraph_vector_t* directed_weights,
    igraph_matrix_t* directed_predecessors, int instance_num);

#endif // SHORTEST_PATH_H