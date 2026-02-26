#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

// Check if a cell is within the grid bounds
int is_valid(int x, int y, int rows, int cols) {
    return x >= 0 && x < rows && y >= 0 && y < cols;
}

// Offsets for adjacent cells
const int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

// Part 1: Sum of part numbers
int calculate_part_sum(char grid[MAX_ROWS][MAX_COLS], int rows, int cols) {
    int total_sum = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (isdigit(grid[i][j])) {
                int num = grid[i][j] - '0'; // Convert char to number
                int has_symbol = 0;

                // Check all adjacent cells
                for (int k = 0; k < 8; k++) {
                    int ni = i + dx[k], nj = j + dy[k];
                    if (is_valid(ni, nj, rows, cols) && !isdigit(grid[ni][nj]) && grid[ni][nj] != '.') {
                        has_symbol = 1;
                        break;
                    }
                }

                if (has_symbol) {
                    total_sum += num;
                    printf("Part 1: Adding %d at (%d, %d)\n", num, i, j);
                }
            }
        }
    }

    return total_sum;
}

// Part 2: Sum of gear ratios
int calculate_gear_ratios(char grid[MAX_ROWS][MAX_COLS], int rows, int cols) {
    int total_ratio_sum = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == '*') { // Detect a gear (*)
                int adjacent_numbers[2] = {0, 0};
                int count = 0;

                // Check all adjacent cells for numbers
                for (int k = 0; k < 8; k++) {
                    int ni = i + dx[k], nj = j + dy[k];
                    if (is_valid(ni, nj, rows, cols) && isdigit(grid[ni][nj])) {
                        if (count < 2) {
                            adjacent_numbers[count++] = grid[ni][nj] - '0'; // Convert char to number
                        }
                    }
                }

                if (count == 2) {
                    int ratio = adjacent_numbers[0] * adjacent_numbers[1];
                    total_ratio_sum += ratio;
                    printf("Part 2: Gear at (%d, %d) with numbers %d and %d, ratio = %d\n",
                           i, j, adjacent_numbers[0], adjacent_numbers[1], ratio);
                }
            }
        }
    }

    return total_ratio_sum;
}

int main() {
    char grid[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;

    // Open the file for reading
    FILE *file = fopen("testinput.txt", "r");
    if (!file) {
        perror("Failed to open input file");
        return EXIT_FAILURE;
    }

    // Read the file into the grid
    while (fgets(grid[rows], MAX_COLS, file)) {
        cols = strlen(grid[rows]);
        if (grid[rows][cols - 1] == '\n') {
            grid[rows][--cols] = '\0';
        }
        rows++;
    }
    fclose(file);

    // Debugging: Print the grid
    printf("Input Grid:\n");
    for (int i = 0; i < rows; i++) {
        printf("%s\n", grid[i]);
    }

    // Solve parts 1 and 2
    int part1_sum = calculate_part_sum(grid, rows, cols);
    printf("Part 1: %d\n", part1_sum);

    int part2_sum = calculate_gear_ratios(grid, rows, cols);
    printf("Part 2: %d\n", part2_sum);

    return 0;
}
