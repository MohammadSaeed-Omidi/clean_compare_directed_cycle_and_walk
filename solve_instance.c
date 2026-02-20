// solve_instance.c
#include "solve_instance.h"
#include "config.h"


void solve_directed_to_undirected_tsp_instances(TSPResult* instance_result, long int num_vertices, int num_instance, igraph_matrix_t* directed_to_undirected_distances) {
    // Change to the specific node directory    
    char dir_path[256];
    snprintf(dir_path, sizeof(dir_path), "%ld_nodes", num_vertices);
    chdir(dir_path);
    system("ls -a");

    // First check if Concorde exists and is executable
    if (access(CONCORDE_PATH, X_OK) != 0) {
        fprintf(stderr, "Concorde executable not found or not executable at %s\n", CONCORDE_PATH);
        return -1;
    }

    char file_name[MAX_FILENAME_LENGTH];
    snprintf(file_name, sizeof(file_name), "cycle_directed_to_undirected_tsp_instance_n_%ld_i_%d.tsp", num_vertices, num_instance);
    
    char solve_command[512];
    snprintf(solve_command, sizeof(solve_command), "%s -x %s", CONCORDE_PATH, file_name, 
                num_vertices);
    system(solve_command);

    int cycle_optimal_value;
    calculate_tour_length(instance_result, num_vertices, num_instance, directed_to_undirected_distances);

    // Go back to original directory (optional, depends on your needs)
    chdir("..");  // Go up one level
}

void calculate_tour_length(TSPResult* instance_result, long int num_vertices, int num_instance, igraph_matrix_t* directed_to_undirected_distances) {
    char sol_filename[MAX_FILENAME_LENGTH];
    snprintf(sol_filename, sizeof(sol_filename), "cycle_directed_to_undirected_tsp_instance_n_%ld_i_%d.sol", num_vertices, num_instance);

    FILE* fp = fopen(sol_filename, "r");
    if (!fp) {
        perror("Failed to open solution file");
        return;
    }

    // Read number of nodes
    int n;
    fscanf(fp, "%d", &n);
    if (n != num_vertices*2) {
        fclose(fp);
        return;
    }

    // Read the tour
    int* tour = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        if (fscanf(fp, "%d", &tour[i]) != 1) {
            free(tour);
            fclose(fp);
            return;
        }
    }

    // Calculate tour length
    double length = 0;
    for (int i = 0; i < n; i++) {
        int from = tour[i];
        int to = tour[(i + 1) % n];  // Wrap around to start for last node
        length += MATRIX(*directed_to_undirected_distances, from, to);
    }

    // Clean up
    free(tour);
    fclose(fp);

    printf("lenght: %lf\n", length);
    length += (n/2)*MAX_WEIGHT;
    // since in cretae instance add 1 to each edge to prevent 0 weight value here should substract n since it containn step
    length -= (n/2);
    
    instance_result->cycle_optimal_value = length;
    instance_result->cycle_normalized_value = instance_result->cycle_optimal_value/MAX_WEIGHT;
}


void solve_transformed_directed_to_undirected_tsp_instances(TSPResult* instance_result, long int num_vertices, int num_instance,
    igraph_matrix_t* directed_to_undirected_shortest_path_distances, igraph_matrix_t* directed_predecessors) {
    // Change to the specific node directory    
    char dir_path[256];
    snprintf(dir_path, sizeof(dir_path), "%ld_nodes", num_vertices);
    chdir(dir_path);
    system("ls -a");

    // First check if Concorde exists and is executable
    if (access(CONCORDE_PATH, X_OK) != 0) {
        fprintf(stderr, "Concorde executable not found or not executable at %s\n", CONCORDE_PATH);
        return -1;
    }

    char file_name[MAX_FILENAME_LENGTH];
    snprintf(file_name, sizeof(file_name), "walk_directed_to_undirected_tsp_instance_n_%ld_i_%d.tsp", num_vertices, num_instance);
    
    char solve_command[512];
    snprintf(solve_command, sizeof(solve_command), "%s -x %s", CONCORDE_PATH, file_name, 
                num_vertices);
    system(solve_command);

    int cycle_optimal_value;
    calculate_transformed_tour_length(instance_result, num_vertices, num_instance, directed_to_undirected_shortest_path_distances, directed_predecessors);

    // Go back to original directory (optional, depends on your needs)
    chdir("..");  // Go up one level
}

void calculate_transformed_tour_length(TSPResult* instance_result, long int num_vertices, int num_instance,
    igraph_matrix_t* directed_to_undirected_shortest_path_distances, igraph_matrix_t* directed_predecessors) {
    char sol_filename[MAX_FILENAME_LENGTH];
    snprintf(sol_filename, sizeof(sol_filename), "walk_directed_to_undirected_tsp_instance_n_%ld_i_%d.sol", num_vertices, num_instance);

    FILE* fp = fopen(sol_filename, "r");
    if (!fp) {
        perror("Failed to open solution file");
        return;
    }

    // Read number of nodes
    int n;
    fscanf(fp, "%d", &n);
    if (n != num_vertices*2) {
        fclose(fp);
        return;
    }

    // Read the tour
    int* tour = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        if (fscanf(fp, "%d", &tour[i]) != 1) {
            free(tour);
            fclose(fp);
            return;
        }
    }

    // Calculate tour length
    double length = 0;
    for (int i = 0; i < n; i++) {
        int from = tour[i];
        int to = tour[(i + 1) % n];  // Wrap around to start for last node
        length += MATRIX(*directed_to_undirected_shortest_path_distances, from, to);
    }

    // Clean up
    free(tour);
    fclose(fp);

    printf("lenght: %lf\n", length);
    length += (n/2)*MAX_WEIGHT;
    // since in cretae instance add 1 to each edge to prevent 0 weight value here should substract n since it containn step
    // length -= (n/2);
    
    instance_result->walk_optimal_value = length;
    instance_result->walk_normalized_value = instance_result->walk_optimal_value/MAX_WEIGHT;
}

// Alternative version that also builds an array of the complete path
void build_complete_path(TSPResult* instance_result, int* tour, long int num_vertices, igraph_matrix_t* directed_predecessors) {
    // First, calculate total length needed
    int total_length = 1; // Start with first node
    
    for (int i = 0; i < n - 1; i++) {
        int from = tour[i];
        int to = tour[i + 1];
        
        int current = to;
        while (current != from) {
            current = (int)MATRIX(*directed_predecessors, from, current);
            total_length++;
        }
    }
    
    // Allocate final path array
    int* complete_path = malloc(total_length * sizeof(int));
    if (!complete_path) return NULL;
    
    // Build the complete path
    int path_index = 0;
    complete_path[path_index++] = tour[0];
    
    for (int i = 0; i < n - 1; i++) {
        int from = tour[i];
        int to = tour[i + 1];
        
        // Collect path in reverse
        int* reverse_segment = malloc(num_vertices * sizeof(int));
        int seg_length = 0;
        
        int current = to;
        reverse_segment[seg_length++] = current;
        
        while (current != from) {
            current = (int)MATRIX(*directed_predecessors, from, current);
            reverse_segment[seg_length++] = current;
        }
        
        // Add to complete path (skip the first node as it's already added)
        for (int j = seg_length - 2; j >= 0; j--) {
            complete_path[path_index++] = reverse_segment[j];
        }
        
        free(reverse_segment);
    }
    
    *final_path_length = total_length;
    return complete_path;
}
