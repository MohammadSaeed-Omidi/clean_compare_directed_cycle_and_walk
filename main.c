#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "create_instance.h"
#include "shortest_path.h"
#include "solve_instance.h"

int main() {
    // // check exponential_random
    // double sum = 0;
    // int n = (int)1e6;
    // for (int i=0; i<n; i++) {
    //     sum += (int)(exponential_random(1)*MAX_WEIGHT);
    // }
    // printf("mean of exponentials: %lf\n", sum);
    // sum = sum/n;
    // printf("mean of exponentials: %lf\n", sum);
    // return 0;

    // check exponential_random
    // double sum = 0;
    // int n = (int)1e6;
    // for (int i=0; i<n; i++) {
    //     sum += (int)(generate_beta_1_d(4)*MAX_WEIGHT);
    // }
    // printf("mean of exponentials: %lf\n", sum);
    // sum = sum/n;
    // printf("mean of exponentials: %lf\n", sum);
    // return 0;

    // Set random seed once at program start
    srand(time(NULL));
    
    printf("hello \n");
    int number_of_node_list[] = NUMBER_OF_NODES_LIST;
    int len_number_of_node_list = sizeof(number_of_node_list) / sizeof(number_of_node_list[0]);

    system("mkdir -p instances");
    chdir("instances");
    for (int i = 0; i < len_number_of_node_list; i++) {
        long int num_vertices = number_of_node_list[i];
        // Create directories
        char mkdir_command[512];
        snprintf(mkdir_command, sizeof(mkdir_command), "mkdir -p %ld_nodes", 
                num_vertices);
        system(mkdir_command);
        snprintf(mkdir_command, sizeof(mkdir_command), "mkdir -p %ld_nodes/directed", 
                num_vertices);
        system(mkdir_command);
    
        // bool check_node = true;
        for (int num_instance = 0; num_instance < NUM_INSTANCES; num_instance++) {
            // if (num_vertices == 800 && check_node) {
            //     num_instance = 335;
            //     check_node = false;
            // }
            printf("\n=== Creating instance %d with %ld vertices ===\n", num_instance, num_vertices);

            // Generate the matrix in memory
            igraph_matrix_t directed_distances;
            // Initialize and calculate shortest path distances
            igraph_matrix_init(&directed_distances, num_vertices, num_vertices);
            

            // generate weight matrix
            generate_full_graph_weights(num_vertices, &directed_distances);

            // printf("check matrix.\n");
            // for (int i = 0; i < num_vertices; i++) {
            //     for (int j = 0; j < num_vertices; j++) {
            //         double dist = MATRIX(directed_distances, i, j);
            //         printf("%-18.7f", dist);
            //     }
            //     printf("\n");
            // }

            save_tsp_instance(num_vertices, num_instance, &directed_distances);

            // Create directed_to_undirected_transformed TSP instance
            igraph_matrix_t directed_to_undirected_distances;
            // Initialize and calculate shortest path distances
            igraph_matrix_init(&directed_to_undirected_distances, num_vertices*2, num_vertices*2);
            
            // Create output filename (replace "vanila" with "transformed")
            char directed_to_undirected_output_filename[MAX_FILENAME_LENGTH];
            snprintf(directed_to_undirected_output_filename, sizeof(directed_to_undirected_output_filename), "%ld_nodes/cycle_directed_to_undirected_tsp_instance_n_%ld_i_%d.tsp", num_vertices, num_vertices, num_instance);
            
            char directed_to_undirected_problem_name[100];
            snprintf(directed_to_undirected_problem_name, sizeof(directed_to_undirected_problem_name), "cycle_directed_to_undirected_tsp_instance_n_%ld_i_%d.tsp", num_vertices, num_instance);

            create_directed_to_undirected_transformed_tsp_instance(num_vertices, num_instance,
                directed_to_undirected_output_filename, directed_to_undirected_problem_name,
                &directed_distances, &directed_to_undirected_distances);

            igraph_t directed_graph;
            igraph_vector_int_t directed_edges;
            igraph_vector_t directed_weights;
            create_directed_weighted_graph(&directed_graph, &directed_edges, &directed_weights, &directed_distances, num_vertices);
            // print_weighted_graph_info(&undirected_graph, &undirected_weights, "UNDIRECTED WEIGHTED GRAPH", 0);
        
            igraph_matrix_t directed_shortest_path_distances;
            // Initialize and calculate shortest path distances
            igraph_matrix_init(&directed_shortest_path_distances, num_vertices, num_vertices);
            calculate_directed_shortest_path_weights(&directed_graph, &directed_weights, &directed_shortest_path_distances);
            
            // printf("transformed matrix: \n");
            // for (int i = 0; i < num_vertices; i++) {
            //     for (int j = 0; j < num_vertices; j++) {
            //         double dist = MATRIX(directed_shortest_path_distances, i, j);
            //         printf("%-10d", (int)dist);
            //     }
            //     printf("\n");
            // }

            save_transformed_tsp_instance(num_vertices, num_instance, &directed_shortest_path_distances);
            
            // create predecessors_matrix
            igraph_matrix_t directed_predecessors;
            // Initialize and calculate shortest path distances
            igraph_matrix_init(&directed_predecessors, num_vertices, num_vertices);
            for (int i = 0; i < num_vertices; i++) {
                for (int j = 0; j < num_vertices; j++) {
                    MATRIX(directed_predecessors, i, j) = -1;
                }
            }
            create_directed_predecessors_matrix(&directed_graph, &directed_weights, &directed_predecessors, num_instance);
            
            // Create directed_to_undirected_transformed TSP instance
            igraph_matrix_t directed_to_undirected_shortest_path_distances;
            // Initialize and calculate shortest path distances
            igraph_matrix_init(&directed_to_undirected_shortest_path_distances, num_vertices*2, num_vertices*2);
            
            // Create output filename (replace "vanila" with "transformed")
            snprintf(directed_to_undirected_output_filename, sizeof(directed_to_undirected_output_filename), "%ld_nodes/walk_directed_to_undirected_tsp_instance_n_%ld_i_%d.tsp", num_vertices, num_vertices, num_instance);
            
            snprintf(directed_to_undirected_problem_name, sizeof(directed_to_undirected_problem_name), "walk_directed_to_undirected_tsp_instance_n_%ld_i_%d.tsp", num_vertices, num_instance);

            create_directed_to_undirected_transformed_tsp_instance(num_vertices, num_instance,
                directed_to_undirected_output_filename, directed_to_undirected_problem_name,
                &directed_shortest_path_distances, &directed_to_undirected_shortest_path_distances);

            // intilize result
            TSPResult instance_result;
            instance_result.nodes = num_vertices;
            instance_result.instance_num = num_instance;
            instance_result.cycle_optimal_value = -1;
            instance_result.cycle_normalized_value = -1;
            instance_result.walk_optimal_value = -1;
            instance_result.walk_normalized_value = -1;
            instance_result.walk_number_of_steps = -1;
            instance_result.reverse = -1;
            instance_result.cycle_time = -1;
            instance_result.walk_time = -1;

            solve_directed_to_undirected_tsp_instances(&instance_result, num_vertices, num_instance, &directed_to_undirected_distances);
            solve_transformed_directed_to_undirected_tsp_instances(&instance_result, num_vertices, num_instance, &directed_to_undirected_shortest_path_distances, &directed_shortest_path_distances, &directed_predecessors);
            
            write_results_to_csv(&instance_result);
            // printf("cycle_optimal_value: %lf\n", instance_result.cycle_optimal_value);
            // printf("cycle_normalized_value: %lf\n", instance_result.cycle_normalized_value);
            // printf("walk_optimal_value: %lf\n", instance_result.walk_optimal_value);
            // printf("walk_normalized_value: %lf\n", instance_result.walk_normalized_value);
            // printf("walk_number_of_steps: %ld\n", instance_result.walk_number_of_steps);
            
            // ========== CLEANUP ==========
            // 1. Destroy igraph matrix
            igraph_matrix_destroy(&directed_distances);
            igraph_matrix_destroy(&directed_to_undirected_distances);
            igraph_matrix_destroy(&directed_shortest_path_distances);
            igraph_matrix_destroy(&directed_predecessors);
            igraph_matrix_destroy(&directed_to_undirected_shortest_path_distances);
            
            // 2. Destroy igraph vector
            igraph_vector_destroy(&directed_weights);
            igraph_vector_int_destroy(&directed_edges);

            // 3. Destroy igraph
            igraph_destroy(&directed_graph);
        }
    }
    return 0;
}