// solve_instance.c
#include "solve_instance.h"
#include "config.h"


void solve_directed_to_undirected_tsp_instances(TSPResult* instance_result, long int num_vertices, int num_instance, igraph_matrix_t* directed_to_undirected_distances) {
    // Change to the specific node directory    
    char dir_path[256];
    snprintf(dir_path, sizeof(dir_path), "%ld_nodes", num_vertices);
    chdir(dir_path);
    // system("ls -a");

    // First check if Concorde exists and is executable
    if (access(CONCORDE_PATH, X_OK) != 0) {
        fprintf(stderr, "Concorde executable not found or not executable at %s\n", CONCORDE_PATH);
        return;
    }

    char file_name[MAX_FILENAME_LENGTH];
    snprintf(file_name, sizeof(file_name), "cycle_directed_to_undirected_tsp_instance_n_%ld_i_%d.tsp", num_vertices, num_instance);
    
    char solve_command[512 + 256 + 256];
    snprintf(solve_command, sizeof(solve_command), "%s -x %s", CONCORDE_PATH, file_name);

    // --- CPU Time Measurement ---
    clock_t start_cpu = clock();

    // --- Wall-Clock Time Measurement ---
    struct timeval start_wall, end_wall;
    gettimeofday(&start_wall, NULL);

    // Execute the system command
    int system_return_code = system(solve_command);

    // --- CPU Time Measurement ---
    clock_t end_cpu = clock();
    double cpu_time_used = ((double)(end_cpu - start_cpu)) / CLOCKS_PER_SEC;

    // --- Wall-Clock Time Measurement ---
    gettimeofday(&end_wall, NULL);
    double wall_time_used = (end_wall.tv_sec - start_wall.tv_sec) + (end_wall.tv_usec - start_wall.tv_usec) / 1000000.0;
    instance_result->cycle_time = wall_time_used;

    printf("----------------------------------------\n");
    if (system_return_code == -1) {
        perror("system() call failed");
    } else {
        printf("System command executed.\n");
        printf("Return code: %d\n", system_return_code);
    }
    printf("CPU time used: %f seconds\n", cpu_time_used);
    printf("Wall-clock time used: %f seconds\n", wall_time_used);
    printf("----------------------------------------\n");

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
        length += (int)MATRIX(*directed_to_undirected_distances, from, to);
    }

    // Clean up
    free(tour);
    fclose(fp);

    // printf("lenght: %lf\n", length);
    length += (n/2)*MAX_WEIGHT;
    // ===================importnat Note==============================
    // since the weight matrix value hold epsilon inorder to avoid 0 for shortest path calculation 
    // in lenght calculation should only use interger part
    // ===================importnat Note==============================

    length = (int)length;

    
    instance_result->cycle_optimal_value = length;
    instance_result->cycle_normalized_value = instance_result->cycle_optimal_value/MAX_WEIGHT;
}


void solve_transformed_directed_to_undirected_tsp_instances(TSPResult* instance_result, long int num_vertices, int num_instance,
    igraph_matrix_t* directed_to_undirected_shortest_path_distances, igraph_matrix_t* directed_shortest_path_distances,
    igraph_matrix_t* directed_predecessors) {
    // Change to the specific node directory    
    char dir_path[256];
    snprintf(dir_path, sizeof(dir_path), "%ld_nodes", num_vertices);
    chdir(dir_path);
    // system("ls -a");

    // First check if Concorde exists and is executable
    if (access(CONCORDE_PATH, X_OK) != 0) {
        fprintf(stderr, "Concorde executable not found or not executable at %s\n", CONCORDE_PATH);
        return;
    }

    char file_name[MAX_FILENAME_LENGTH];
    snprintf(file_name, sizeof(file_name), "walk_directed_to_undirected_tsp_instance_n_%ld_i_%d.tsp", num_vertices, num_instance);
    
    char solve_command[512 + 256 + 256];
    snprintf(solve_command, sizeof(solve_command), "%s -x %s", CONCORDE_PATH, file_name);

    // --- CPU Time Measurement ---
    clock_t start_cpu = clock();

    // --- Wall-Clock Time Measurement ---
    struct timeval start_wall, end_wall;
    gettimeofday(&start_wall, NULL);

    // Execute the system command
    int system_return_code = system(solve_command);

    // --- CPU Time Measurement ---
    clock_t end_cpu = clock();
    double cpu_time_used = ((double)(end_cpu - start_cpu)) / CLOCKS_PER_SEC;

    // --- Wall-Clock Time Measurement ---
    gettimeofday(&end_wall, NULL);
    double wall_time_used = (end_wall.tv_sec - start_wall.tv_sec) + (end_wall.tv_usec - start_wall.tv_usec) / 1000000.0;
    instance_result->walk_time = wall_time_used;

    printf("----------------------------------------\n");
    if (system_return_code == -1) {
        perror("system() call failed");
    } else {
        printf("System command executed.\n");
        printf("Return code: %d\n", system_return_code);
    }
    printf("CPU time used: %f seconds\n", cpu_time_used);
    printf("Wall-clock time used: %f seconds\n", wall_time_used);
    printf("----------------------------------------\n");
    
    calculate_transformed_tour_length(instance_result, num_vertices, num_instance, directed_to_undirected_shortest_path_distances, directed_shortest_path_distances, directed_predecessors);

    // Go back to original directory (optional, depends on your needs)
    chdir("..");  // Go up one level
}

void calculate_transformed_tour_length(TSPResult* instance_result, long int num_vertices, int num_instance,
    igraph_matrix_t* directed_to_undirected_shortest_path_distances, igraph_matrix_t* directed_shortest_path_distances,
    igraph_matrix_t* directed_predecessors) {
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
        length += (int)MATRIX(*directed_to_undirected_shortest_path_distances, from, to);
    }

    

    // printf("lenght: %lf\n", length);
    length += (n/2)*MAX_WEIGHT;
    // ===================importnat Note==============================
    // since the weight matrix value hold epsilon inorder to avoid 0 for shortest path calculation 
    // in lenght calculation should only use interger part
    // ===================importnat Note==============================

    length = (int)length;
    
    instance_result->walk_optimal_value = length;
    instance_result->walk_normalized_value = instance_result->walk_optimal_value/MAX_WEIGHT;

    // calculate number of steps in walk
    build_complete_path(instance_result, tour, num_vertices, directed_shortest_path_distances, directed_predecessors);
    // Clean up
    free(tour);
    fclose(fp);
}

// Alternative version that also builds an array of the complete path
void build_complete_path(TSPResult* instance_result, int* tour, long int num_vertices,
    igraph_matrix_t* directed_shortest_path_distances, igraph_matrix_t* directed_predecessors) {
    // First, calculate total length needed
    int total_length = 1; // Start with first node
    
    long int n = num_vertices*2;
    int new_tour_lenght = 0;
    int current = -1;
    int from = -1;
    int to = -1;

    for (int i = 0; i < n; i++) {
        from = tour[i%n]/2;
        to = tour[(i + 1)%n]/2;  // Wrap around to start for last node
        if (from == to) {
            continue;
        }
        new_tour_lenght += (int)MATRIX(*directed_shortest_path_distances, from, to);

        current = to;
        while (current != from) {
            current = (int)MATRIX(*directed_predecessors, from, current);
            total_length++;
        }
    }
    printf("new_tour_lenght: %d, walk_optimal_value:%d\n", new_tour_lenght, (int)instance_result->walk_optimal_value);
    
    if (new_tour_lenght == (int)instance_result->walk_optimal_value) {

        // compelte tspresult
        instance_result->walk_number_of_steps = total_length-1;
        instance_result->reverse = 0;
    }

    else {
        // second reverse
        total_length = 1; // Start with first node
        
        new_tour_lenght = 0;
        from = -1;
        to = -1;

        for (long int i = n; i > 0; i--) {
            from = tour[i%n]/2;
            to = tour[(i - 1)%n]/2;  // Wrap around to start for last node
            if (from == to) {
                continue;
            }
            new_tour_lenght += (int)MATRIX(*directed_shortest_path_distances, from, to);

            current = to;
            while (current != from) {
                current = (int)MATRIX(*directed_predecessors, from, current);
                total_length++;
            }
        }
        printf("reverse_new_tour_lenght: %d, walk_optimal_value:%d\n", new_tour_lenght, (int)instance_result->walk_optimal_value);
        // compelte tspresult
        instance_result->walk_number_of_steps = total_length-1;
        instance_result->reverse = 1;
    }
    
    // // total_length += n;

    // // Allocate final path array
    // int* complete_path = malloc(total_length * sizeof(int));
    // if (!complete_path) return;
    
    // // Build the complete path
    // int path_index = 0;
    // complete_path[path_index++] = tour[0];
    
    // for (int i = 0; i < n; i++) {
    //     int from = tour[i]/2;
    //     int to = tour[(i + 1)%n]/2;  // Wrap around to start for last node
        
    //     // Collect path in reverse
    //     int* reverse_segment = malloc(num_vertices * sizeof(int));
    //     int seg_length = 0;
        
    //     int current = to;
    //     reverse_segment[seg_length++] = current;
        
    //     while (current != from) {
    //         current = (int)MATRIX(*directed_predecessors, from, current);
    //         reverse_segment[seg_length++] = current;
    //     }
        
    //     // Add to complete path (skip the first node as it's already added)
    //     for (int j = seg_length - 2; j >= 0; j--) {
    //         complete_path[path_index++] = reverse_segment[j];
    //     }
    //     // complete_path[path_index++] = -1;
    //     free(reverse_segment);
    // }
    // printf("raw walk path\n");
    // for (int i = 0; i < n; i++) {
    //     printf("%d ", tour[i]/2);
    // }
    // printf("\n");

    // printf("walk path \n");
    // for (int i=0; i<total_length; i++) {
    //     printf("%d ", complete_path[i]);
    // }
    // printf("\n");

}

void write_results_to_csv(const TSPResult* result) {
    // system("ls -a");
    char csv_path[MAX_PATH_LENGTH];
    FILE* csv_file;
    
    // Create CSV file path
    snprintf(csv_path, MAX_PATH_LENGTH, "results_%d.csv", result->nodes);
    
    // Check if file exists to write header
    int file_exists = access(csv_path, F_OK) == 0;
    
    // Open file in append mode
    csv_file = fopen(csv_path, "a");
    if (!csv_file) {
        perror("Failed to open CSV file");
        return;
    }
    
    // Write header if file didn't exist
    if (!file_exists) {
        fprintf(csv_file, CSV_HEADER);
    }
    
    // Calculate differences
    // double absolute_diff = result->cycle_optimal_value - result->walk_optimal_value;
    // double relative_diff = absolute_diff / result->walk_optimal_value;
    
    // Write results
    fprintf(csv_file, "%d,%d,%.2f,%f,%.2f,%f,%ld,%d,%f,%f\n",
            result->nodes,
            result->instance_num,
            result->cycle_optimal_value,
            result->cycle_normalized_value,
            result->walk_optimal_value,
            result->walk_normalized_value,
            result->walk_number_of_steps,
            result->reverse,
            result->cycle_time,
            result->walk_time
            // absolute_diff,
            // relative_diff
        );
    
    fclose(csv_file);
}

