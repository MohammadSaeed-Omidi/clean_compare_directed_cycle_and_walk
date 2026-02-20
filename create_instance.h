// create_instance.h
#ifndef CREATE_INSTANCE_H
#define CREATE_INSTANCE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include <string.h>          // For string functions
#include <stdlib.h>          // For atol()
#include <igraph/igraph.h>
#include <dirent.h>

// Function declarations
int generate_rnadom_uniform();
double exponential_random(int gama);
double generate_beta_1_d(double d);
double generate_beta_1_d_t2(double d);
void generate_full_graph_weights(int num_vertices, igraph_matrix_t* directed_distances);
void save_tsp_instance(int num_vertices, int num_instance, igraph_matrix_t* directed_distances);
void create_directed_to_undirected_transformed_tsp_instance(long int num_vertices, int instance_num,
    char* output_filename, char* problem_name,
    igraph_matrix_t* directed_distances, igraph_matrix_t* directed_to_undirected_distances);
    
#endif // CREATE_INSTANCE_H