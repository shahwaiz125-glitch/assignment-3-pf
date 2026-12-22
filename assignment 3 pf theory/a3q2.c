#include <stdio.h>
#include <stdlib.h>

// Function to dynamically allocate an N x N grid
int **allocate_grid(int N) {
    int **grid = (int **)malloc(N * sizeof(int *));
    if (grid == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < N; i++) {
        grid[i] = (int *)malloc(N * sizeof(int));
        if (grid[i] == NULL) {
            perror("Memory allocation failed");
            exit(EXIT_FAILURE);
        }
    }
    return grid;
}

// Function to free a dynamically allocated N x N grid
void free_grid(int **grid, int N) {
    for (int i = 0; i < N; i++) {
        free(grid[i]);
    }
    free(grid);
}

// Function to count live neighbors around cell (row, col)
int count_live_neighbors(int **grid, int N, int row, int col) {
    int live_neighbors = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue; // Skip the cell itself

            int r = row + dr;
            int c = col + dc;

            // Check grid boundaries
            if (r >= 0 && r < N && c >= 0 && c < N) {
                live_neighbors += grid[r][c];
            }
        }
    }
    return live_neighbors;
}

// Function to print the grid
void print_grid(int **grid, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    // 1. Command-Line Validation
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the input file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    int N, G;
    if (fscanf(file, "%d", &N) != 1 || fscanf(file, "%d", &G) != 1) {
        fprintf(stderr, "Error reading grid dimensions or generations.\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    // 2. Dynamic Allocation
    int **curr_grid = allocate_grid(N);
    int **next_grid = allocate_grid(N);

    // Read initial grid state from file
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (fscanf(file, "%d", &curr_grid[i][j]) != 1) {
                fprintf(stderr, "Error reading grid data.\n");
                free_grid(curr_grid, N);
                free_grid(next_grid, N);
                fclose(file);
                return EXIT_FAILURE;
            }
        }
    }
    fclose(file);

    printf("Initial Grid (Generation 0):\n");
    print_grid(curr_grid, N);

    // 3. Simulation for G generations
    for (int gen = 1; gen <= G; gen++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                int neighbors = count_live_neighbors(curr_grid, N, i, j);

                if (curr_grid[i][j] == 1) {
                    // Live cell rules
                    if (neighbors < 2 || neighbors > 3) {
                        next_grid[i][j] = 0; // Dies (underpopulation or overpopulation)
                    } else {
                        next_grid[i][j] = 1; // Lives on (2 or 3 neighbors)
                    }
                } else {
                    // Dead cell rule
                    if (neighbors == 3) {
                        next_grid[i][j] = 1; // Reproduction
                    } else {
                        next_grid[i][j] = 0; // Remains dead
                    }
                }
            }
        }

        // Swap pointers so next_grid becomes curr_grid for the next iteration
        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;
    }

    printf("\nFinal Grid (After %d Generations):\n", G);
    print_grid(curr_grid, N);

    // 4. Cleanup
    free_grid(curr_grid, N);
    free_grid(next_grid, N);

    return EXIT_SUCCESS;
}
