// create_instance.c
#include "create_instance.h"
#include "config.h"

int generate_rnadom_uniform() {
    int random_uniform = (rand() % MAX_WEIGHT) + 1;
    return random_uniform;
}

double exponential_random(int gama) {
    // x = log(1-uniformRand(0, 1))/(-λ)
    double unitform_01, exponential_gama = 0; 
    unitform_01 = (double)((rand() % MAX_WEIGHT) + 1) / (MAX_WEIGHT+1);
    exponential_gama = log((double)(1 - unitform_01)) / gama * -1;
    return exponential_gama;
}

double generate_beta_1_d(double d) {
    double unitform_01 = (double)((rand() % MAX_WEIGHT) + 1) / (MAX_WEIGHT+1);
    return 1.0 - pow(unitform_01, 1.0/d);
}

double generate_beta_1_d_t2(double d) {
    double unitform_01 = (double)((rand() % MAX_WEIGHT) + 1) / (MAX_WEIGHT+1);
    return pow(unitform_01, 1.0/d);
}


void generate_full_graph_weights(int num_vertices, igraph_matrix_t* directed_distances) {
    // Fill the matrix with random weights (0-100)
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            if (i == j) {
                MATRIX(*directed_distances, i, j) = MAX_WEIGHT;  // Diagonal elements
            } else {
                // ===================importnat Note==============================
                // add EPSILON to edge weight then resotre int part just to avoid 0 
                // since EPSILON is less than 1/n it doesnt change shortest path distance
                // ===================importnat Note==============================
                
                // MATRIX(*directed_distances, i, j) = generate_rnadom_uniform()+EPSILON;  // Random weight 0-MAX_WEIGHT
                // matrix[i][j] = (int)(exponential_random(1)*MAX_WEIGHT)+EPSILON;  // exponential with gamma 1
                MATRIX(*directed_distances, i, j) = (int)(generate_beta_1_d_t2(1.0/7)*MAX_WEIGHT)+EPSILON; // beata 1, d
            }
        }
    }
}

void save_tsp_instance(int num_vertices, int num_instance, igraph_matrix_t* directed_distances) {
    char filename[512];
    // Create the filename
    snprintf(filename, sizeof(filename), "%d_nodes/directed/cycle_%d_nodes_instance_%d.tsp", num_vertices, num_vertices, num_instance);
    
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
            double dist = MATRIX(*directed_distances, i, j);
            // Ensure we write the distance as integer (like TSP format)
            fprintf(file, "%.0f", dist);
            // Add space between numbers, but not after the last number in row
            if (j < num_vertices - 1) {
                fprintf(file, " ");
            }
        }
        fprintf(file, "\n");
    }
    
    // Write the footer
    fprintf(file, "EOF\n");
    fclose(file);
    printf("directed instance saved as: %s\n", filename);
}

void create_directed_to_undirected_transformed_tsp_instance(long int num_vertices, int instance_num,
    char* output_filename, char* problem_name,
    igraph_matrix_t* directed_distances, igraph_matrix_t* directed_to_undirected_distances) {
    // Initialize  distances
    for (int i = 0; i < num_vertices*2; ++i) {
        for (int j = 0; j < num_vertices*2; ++j) {
            MATRIX(*directed_to_undirected_distances, i, j) = MAX_WEIGHT;
        }
    }

    /* 4) Copy original directed edges into the undirected graph */
    for (int i = 0; i < num_vertices; i++) {
        int out_i  = 2*i + 1;
        for (int j = 0; j < num_vertices; j++) {
            if (i == j) continue;
            int in_j   = 2*j;

            double cost = MATRIX(*directed_distances, i, j);
            MATRIX(*directed_to_undirected_distances, out_i, in_j) = cost;
            MATRIX(*directed_to_undirected_distances, in_j, out_i) = cost;
        }
    }

    /* 5) Add zero‐cost edges inside each doubled node */
    for (int i = 0; i < num_vertices; i++) {
        int in_i  = 2*i;
        int out_i = 2*i + 1;
        MATRIX(*directed_to_undirected_distances, in_i, out_i)  = -1*MAX_WEIGHT;
        MATRIX(*directed_to_undirected_distances, out_i, in_i)  = -1*MAX_WEIGHT;
    }

    
    // printf("transformed matrix: \n");
    // for (int i = 0; i < num_vertices*2; i++) {
    //     for (int j = 0; j < num_vertices*2; j++) {
    //         double dist = MATRIX(*directed_to_undirected_distances, i, j);
    //         printf("%-10d", (int)dist);
    //     }
    //     printf("\n");
    // }

    // Transform to non negative and save the file
    FILE* outfile = fopen(output_filename, "w");
    if (!outfile) {
        fprintf(stderr, "Error creating output file %s\n", output_filename);
        perror("fopen");
        return;
    }
    
    // Write header information
    fprintf(outfile, "NAME: walk_%s\n", problem_name);
    fprintf(outfile, "TYPE: TSP\n");
    fprintf(outfile, "COMMENT: Transformed TSP instance with %ld nodes (using shortest path distances)\n", num_vertices);
    fprintf(outfile, "DIMENSION: %ld\n", num_vertices*2);
    fprintf(outfile, "EDGE_WEIGHT_TYPE: EXPLICIT\n");
    fprintf(outfile, "EDGE_WEIGHT_FORMAT: FULL_MATRIX\n");
    fprintf(outfile, "EDGE_WEIGHT_SECTION\n");
    
    // Write the distance matrix
    for (int i = 0; i < num_vertices*2; i++) {
        for (int j = 0; j < num_vertices*2; j++) {
            double dist = MATRIX(*directed_to_undirected_distances, i, j) + MAX_WEIGHT;
            // Ensure we write the distance as integer (like TSP format)
            fprintf(outfile, "%.0f", dist);
            // Add space between numbers, but not after the last number in row
            if (j < num_vertices*2 - 1) {
                fprintf(outfile, " ");
            }
        }
        fprintf(outfile, "\n");
    }
    
    fprintf(outfile, "EOF\n");
    fclose(outfile);
    printf("Created walk file: %s\n", output_filename);
    
    printf("Transformed TSP instance saved as: %s\n", output_filename);
}
