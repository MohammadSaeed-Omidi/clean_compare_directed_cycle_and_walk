#include "shortest_path.h"
#include "config.h"

void create_directed_weighted_graph(igraph_t* directed_graph,
                                    igraph_vector_int_t* directed_edges, 
                                    igraph_vector_t* directed_weights,
                                    igraph_matrix_t* directed_distances,  // Changed from int** to igraph_matrix_t*
                                    long int n_vertices) {
    
    
    
    // Initialize edges vector
    igraph_vector_int_init(directed_edges, 0);
    
    // Initialize weights vector
    igraph_vector_init(directed_weights, 0);
    
    // Initialize empty directed graph
    igraph_empty(directed_graph, n_vertices, IGRAPH_DIRECTED);
    
    // Add arcs from matrix (all non-MAX_WEIGHT entries)
    for (int i = 0; i < n_vertices; i++) {
        for (int j = 0; j < n_vertices; j++) {
            double weight = MATRIX(*directed_distances, i, j);
            // Add arc if weight is not MAX_WEIGHT and not self-loop
            if (weight != 0) {
                igraph_vector_int_push_back(directed_edges, i);
                igraph_vector_int_push_back(directed_edges, j);
                igraph_vector_push_back(directed_weights, weight);
            }
        }
    }
    
    // Add edges to graph
    if (igraph_vector_int_size(directed_edges) > 0) {
        igraph_add_edges(directed_graph, directed_edges, NULL);
    }
    
}


void calculate_directed_shortest_path_weights(igraph_t* directed_graph, igraph_vector_t* directed_weights, igraph_matrix_t* directed_shortest_path_distances) {
    igraph_integer_t n_vertices = igraph_vcount(directed_graph);
    
    igraph_shortest_paths_dijkstra(directed_graph, directed_shortest_path_distances, igraph_vss_all(), 
                                  igraph_vss_all(), directed_weights, IGRAPH_OUT);  // IGRAPH_ALL undircted    IGRAPH_OUT   directed
    

}

void save_transformed_tsp_instance(int num_vertices, int num_instance, igraph_matrix_t* directed_shortest_path_distances) {
    char filename[512];
    // Create the filename
    snprintf(filename, sizeof(filename), "%d_nodes/directed/walk_%d_nodes_instance_%d.tsp", num_vertices, num_vertices, num_instance);
    
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("fopen");
        return;
    }
    
    // Write the TSP file header
    fprintf(file, "NAME: instance_%d_nodes_%d\n", num_vertices, num_instance);
    fprintf(file, "TYPE: TSP\n");
    fprintf(file, "COMMENT: Random asymmetric TSP instance with %d nodes (weights 0-%d)\n", num_vertices, MAX_WEIGHT);
    fprintf(file, "DIMENSION: %d\n", num_vertices);
    fprintf(file, "EDGE_WEIGHT_TYPE: EXPLICIT\n");
    fprintf(file, "EDGE_WEIGHT_FORMAT: FULL_MATRIX\n");
    fprintf(file, "EDGE_WEIGHT_SECTION\n");

    // Write the matrix
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            double dist = MATRIX(*directed_shortest_path_distances, i, j);
            if (dist > 1e9 || i == j) {
                fprintf(file, "%d ", MAX_WEIGHT);
            } else {
                fprintf(file, "%.0f ", dist);
            }
        }
        fprintf(file, "\n");
    }
    
    // Write the footer
    fprintf(file, "EOF\n");
    
    fclose(file);
}

void create_directed_predecessors_matrix(igraph_t* directed_graph, igraph_vector_t* directed_weights,
    igraph_matrix_t* directed_predecessors, int instance_num) {
    
    igraph_integer_t num_vertices = igraph_vcount(directed_graph);

    // Now calculate paths for each source to fill the predecessor matrix
    for (int source = 0; source < num_vertices; source++) {
        igraph_vector_int_list_t vertices;
        igraph_vector_int_list_t edges;
        igraph_vector_int_t parents;
        igraph_vector_int_t inbound_edges;
        
        // Initialize the vectors with proper capacity
        igraph_vector_int_list_init(&vertices, num_vertices);
        igraph_vector_int_list_init(&edges, num_vertices);
        igraph_vector_int_init(&parents, num_vertices);  // Initialize with capacity for n vertices
        igraph_vector_int_init(&inbound_edges, num_vertices);
        
        // Get shortest paths from source to all vertices
        igraph_error_t result = igraph_get_shortest_paths_dijkstra(
            directed_graph,           // graph
            &vertices,       // vertices (paths)
            &edges,          // edges
            source,          // from
            igraph_vss_all(), // to all vertices
            directed_weights,         // edge weights
            IGRAPH_OUT,      // directedness
            &parents,        // parents (predecessors)
            &inbound_edges   // inbound edges
        );
        
        if (result != IGRAPH_SUCCESS) {
            fprintf(stderr, "Error calculating shortest paths from vertex %d\n", source);
            // Cleanup and continue
            igraph_vector_int_list_destroy(&vertices);
            igraph_vector_int_list_destroy(&edges);
            igraph_vector_int_destroy(&parents);
            igraph_vector_int_destroy(&inbound_edges);
            continue;
        }
        
        // Store parents in matrix - make sure we have the right number of elements
        if (igraph_vector_int_size(&parents) == num_vertices) {
            for (int target = 0; target < num_vertices; target++) {
                MATRIX(*directed_predecessors, source, target) = VECTOR(parents)[target];
            }
        } else {
            fprintf(stderr, "Warning: parents vector size %ld doesn't match n=%ld for source %d\n", 
                   igraph_vector_int_size(&parents), num_vertices, source);
        }
        
        // Cleanup
        igraph_vector_int_list_destroy(&vertices);
        igraph_vector_int_list_destroy(&edges);
        igraph_vector_int_destroy(&parents);
        igraph_vector_int_destroy(&inbound_edges);
    }

    // // print predecessor matrix
    // printf("directed_predecessors \n");
    // for (int i = 0; i < num_vertices; i++) {
    //     for (int j = 0; j < num_vertices; j++) {
    //         printf("%ld ", (long)MATRIX(*directed_predecessors, i, j));
    //     }
    //     printf("\n");
    // }

    // Also save the paths to a separate file
    char filename[MAX_FILENAME_LENGTH];
    
    // Create .tsptw filename
    snprintf(filename, sizeof(filename), "%ld_nodes/predecessors_matrix_n_%ld_i_%d.paths", 
            num_vertices, num_vertices, instance_num);
    
    FILE* paths_file = fopen(filename, "w");
    fprintf(paths_file, "SHORTEST_PATHS_MATRIX for n_%ld_i_%d\n", num_vertices, instance_num);
    fprintf(paths_file, "DIMENSION: %ld\n", num_vertices);
    fprintf(paths_file, "PREDECESSOR_MATRIX_SECTION\n");
    
    // Write predecessor matrix
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            fprintf(paths_file, "%ld ", (long)MATRIX(*directed_predecessors, i, j));
        }
        fprintf(paths_file, "\n");
    }
    
    fprintf(paths_file, "PATH_EXAMPLES_SECTION\n");
    
    fprintf(paths_file, "EOF\n");
    fclose(paths_file);
    printf("Created paths file: %s\n", filename);
}
