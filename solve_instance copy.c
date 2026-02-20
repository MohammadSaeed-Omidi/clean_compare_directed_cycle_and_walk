// solve_instance.c
#include "solve_instance.h"
#include "config.h"

int run_concorde(const char *tsp_filename) {
    char command[1024];
    char directory[256] = {0};
    
    // Extract the directory part from tsp_filename
    char *last_slash = strrchr(tsp_filename, '/');
    if (last_slash) {
        // Copy the directory part including the slash
        strncpy(directory, tsp_filename, last_slash - tsp_filename + 1);
        directory[last_slash - tsp_filename + 1] = '\0';
    }
    
    // Change to the directory where the TSP file is located
    char current_dir[1024];
    if (getcwd(current_dir, sizeof(current_dir)) == NULL) {
        perror("Failed to get current directory");
        return -1;
    }
    
    if (directory[0] != '\0' && chdir(directory) != 0) {
        perror("Failed to change directory");
        return -1;
    }
    
    // Extract just the filename part
    const char *base_filename = last_slash ? last_slash + 1 : tsp_filename;
    
    // Run Concorde in the directory
    snprintf(command, sizeof(command), "%s -x %s", CONCORDE_PATH, base_filename);
    
    // First check if Concorde exists and is executable
    if (access(CONCORDE_PATH, X_OK) != 0) {
        fprintf(stderr, "Concorde executable not found or not executable at %s\n", CONCORDE_PATH);
        return -1;
    }
    
    printf("Running in directory %s: %s", directory[0] != '\0' ? directory : ".", command);
    int ret = system(command);
    
    // Change back to the original directory
    if (chdir(current_dir) != 0) {
        perror("Failed to change back to original directory");
    }
    
    // printf("\nret: %d\n", ret);
    ret = 0;
    return ret == 0 ? 0 : -1;
}
// ... existing code ...

// Add these new functions before solve_instance():

// Read edge weights from TSP file into a 2D array
int** read_edge_weights(const char* tsp_filename, int* dimension) {
    FILE* fp = fopen(tsp_filename, "r");
    if (!fp) {
        perror("Failed to open TSP file");
        return NULL;
    }

    char line[256];
    *dimension = 0;

    // Find DIMENSION in the header
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "DIMENSION:", 10) == 0) {
            sscanf(line, "DIMENSION: %d", dimension);
            break;
        } else if (strncmp(line, "DIMENSION ", 10) == 0) {
            sscanf(line, "DIMENSION %d", dimension);
            break;
        }
    }

    if (*dimension == 0) {
        fclose(fp);
        return NULL;
    }

    // Allocate memory for edge weights
    int** weights = malloc(*dimension * sizeof(int*));
    for (int i = 0; i < *dimension; i++) {
        weights[i] = malloc(*dimension * sizeof(int));
    }

    // Find EDGE_WEIGHT_SECTION
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "EDGE_WEIGHT_SECTION", 18) == 0) {
            break;
        }
    }

    // Read the weight matrix
    for (int i = 0; i < *dimension; i++) {
        for (int j = 0; j < *dimension; j++) {
            if (fscanf(fp, "%d", &weights[i][j]) != 1) {
                // Handle error
                for (int k = 0; k <= i; k++) {
                    free(weights[k]);
                }
                free(weights);
                fclose(fp);
                return NULL;
            }
        }
    }

    fclose(fp);
    return weights;
}

// Calculate tour length from .sol file using edge weights
double calculate_tour_length(const char* sol_filename, const char* tsp_filename) {
    int dimension;
    int** weights = read_edge_weights(tsp_filename, &dimension);
    if (!weights) return -1.0;

    FILE* fp = fopen(sol_filename, "r");
    if (!fp) {
        perror("Failed to open solution file");
        return -1.0;
    }

    // Read number of nodes
    int n;
    fscanf(fp, "%d", &n);
    if (n != dimension) {
        fclose(fp);
        return -1.0;
    }

    // Read the tour
    int* tour = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        if (fscanf(fp, "%d", &tour[i]) != 1) {
            free(tour);
            fclose(fp);
            return -1.0;
        }
    }

    // Calculate tour length
    double length = 0;
    for (int i = 0; i < n; i++) {
        int from = tour[i];
        int to = tour[(i + 1) % n];  // Wrap around to start for last node
        length += weights[from][to];
    }

    // Clean up
    free(tour);
    for (int i = 0; i < dimension; i++) {
        free(weights[i]);
    }
    free(weights);
    fclose(fp);

    length -= n/2*bigM;
    return length;
}

double solve_tsp_instance(const char* tsp_filename, const char* sol_filename) {
    // Run Concorde - it will create the .sol file in the same directory as the .tsp
    if (run_concorde(tsp_filename) != 0) {
        fprintf(stderr, "Failed to solve instance %s\n", tsp_filename);
        return -1;
    }
    
    // Calculate the optimal tour length
    double optimal_value = calculate_tour_length(sol_filename, tsp_filename);
    
    return optimal_value;
}

void process_single_instance(int nodes, int instance_num, const char* base_dir, AverageResult* avg_results, int* avg_count) {
    TSPResult result;
    result.nodes = nodes;
    result.instance_num = instance_num;
    
    char cycle_path[MAX_PATH_LENGTH];
    char cycle_path_sol[MAX_PATH_LENGTH];
    char walk_path[MAX_PATH_LENGTH];
    char walk_path_sol[MAX_PATH_LENGTH];
    char csv_path[MAX_PATH_LENGTH];
    
    // Create file paths
    // Cycle
    snprintf(cycle_path, MAX_PATH_LENGTH, "%s/%d_nodes/non_nagtive_cycle_%d_nodes_instance_%d.tsp", 
             base_dir, nodes, nodes, instance_num);
    snprintf(cycle_path_sol, MAX_PATH_LENGTH, "%s/%d_nodes/non_nagtive_cycle_%d_nodes_instance_%d.sol", 
             base_dir, nodes, nodes, instance_num);
    
    // Walk
    snprintf(walk_path, MAX_PATH_LENGTH, "%s/%d_nodes/non_nagtive_walk_%d_nodes_instance_%d.tsp", 
             base_dir, nodes, nodes, instance_num);
    snprintf(walk_path_sol, MAX_PATH_LENGTH, "%s/%d_nodes/non_nagtive_walk_%d_nodes_instance_%d.sol", 
             base_dir, nodes, nodes, instance_num);
    
    // Solve cycle instance
    result.cycle_optimal_value = solve_tsp_instance(cycle_path, cycle_path_sol);
    result.cycle_normalized_value = result.cycle_optimal_value / MAX_WEIGHT;
    
    // Solve walk instance
    result.walk_optimal_value = solve_tsp_instance(walk_path, walk_path_sol);
    result.walk_normalized_value = result.walk_optimal_value / MAX_WEIGHT;
    
    // Write results to CSV
    write_results_to_csv(&result, base_dir);
    
    // Update average results
    double absolute_diff = result.cycle_optimal_value - result.walk_optimal_value;
    double relative_diff = absolute_diff / result.walk_optimal_value;
    
    // Check if we already have an entry for this node count
    int found = 0;
    for (int i = 0; i < *avg_count; i++) {
        if (avg_results[i].nodes == nodes) {
            avg_results[i].avg_absolute_diff += absolute_diff;
            avg_results[i].avg_relative_diff += relative_diff;
            avg_results[i].instance_count++;
            found = 1;
            break;
        }
    }
    
    // If not found, add new entry
    if (!found) {
        avg_results[*avg_count].nodes = nodes;
        avg_results[*avg_count].avg_absolute_diff = absolute_diff;
        avg_results[*avg_count].avg_relative_diff = relative_diff;
        avg_results[*avg_count].instance_count = 1;
        (*avg_count)++;
    }
}

void write_results_to_csv(const TSPResult* result, const char* base_dir) {
    char csv_path[MAX_PATH_LENGTH];
    FILE* csv_file;
    
    // Create CSV file path
    snprintf(csv_path, MAX_PATH_LENGTH, "%s/%d_nodes/results.csv", base_dir, result->nodes);
    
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
    double absolute_diff = result->cycle_optimal_value - result->walk_optimal_value;
    double relative_diff = absolute_diff / result->walk_optimal_value;
    
    // Write results
    fprintf(csv_file, "%d,%d,%.2f,%f,%.2f,%f,%.2f,%f\n",
            result->nodes,
            result->instance_num,
            result->cycle_optimal_value,
            result->cycle_normalized_value,
            result->walk_optimal_value,
            result->walk_normalized_value,
            absolute_diff,
            relative_diff);
    
    fclose(csv_file);
}

void save_average_results(const AverageResult* avg_results, int avg_count, const char* base_dir) {
    char summary_path[MAX_PATH_LENGTH];
    FILE* summary_file;
    
    // Create summary file path
    snprintf(summary_path, MAX_PATH_LENGTH, "%s/average_results.txt", base_dir);
    
    // Open file for writing
    summary_file = fopen(summary_path, "w");
    if (!summary_file) {
        perror("Failed to open summary file");
        return;
    }
    
    // Write header
    fprintf(summary_file, "Node Count | Avg Absolute Difference | Avg Relative Difference | Instance Count\n");
    fprintf(summary_file, "-----------|-------------------------|-------------------------|---------------\n");
    
    // Write results
    for (int i = 0; i < avg_count; i++) {
        double avg_abs = avg_results[i].avg_absolute_diff / avg_results[i].instance_count;
        double avg_rel = avg_results[i].avg_relative_diff / avg_results[i].instance_count;
        
        fprintf(summary_file, "%10d | %23.2f | %23.4f | %14d\n",
                avg_results[i].nodes,
                avg_abs,
                avg_rel,
                avg_results[i].instance_count);
    }
    
    fclose(summary_file);
}

void print_final_results(const AverageResult* avg_results, int avg_count) {
    printf("\nFinal Results Summary:\n");
    printf("Node Count | Avg Absolute Difference | Avg Relative Difference | Instance Count\n");
    printf("-----------|-------------------------|-------------------------|---------------\n");
    
    for (int i = 0; i < avg_count; i++) {
        double avg_abs = avg_results[i].avg_absolute_diff / avg_results[i].instance_count;
        double avg_rel = avg_results[i].avg_relative_diff / avg_results[i].instance_count;
        
        printf("%10d | %23.2f | %23.4f | %14d\n",
               avg_results[i].nodes,
               avg_abs,
               avg_rel,
               avg_results[i].instance_count);
    }
}

void solve_all_instances() {
    int node_counts[] = NODE_COUNTS;
    int num_counts = sizeof(node_counts) / sizeof(node_counts[0]);
    const char* base_dir = "instance_files";
    
    // Initialize average results array
    AverageResult avg_results[num_counts];
    int avg_count = 0;
    
    for (int i = 0; i < num_counts; i++) {
        int nodes = node_counts[i];
        
        for (int j = 1; j <= NUM_INSTANCES; j++) {
            process_single_instance(nodes, j, base_dir, avg_results, &avg_count);
        }
    }
    
    // Save average results to file
    save_average_results(avg_results, avg_count, base_dir);
    
    // Print final results
    print_final_results(avg_results, avg_count);
}