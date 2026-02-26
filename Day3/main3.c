#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define WIDTH 500
#define HEIGHT 500

typedef struct {
    int x;
    int y;
} Direction;

Direction Directions[] = {
    { 0, 1 },
    { 1, 0 },
    { 0, -1 },
    { -1, 0 },
    { -1, -1 },
    { 1, 1 },
    { -1, 1 },
    { 1, -1 }
};

// Function to get the full number starting at a given position and moving in the direction
int get_full_number(char grid[HEIGHT][WIDTH], int x, int y, Direction direction, int width, int height) {
    int num = 0;
    int mx = x, my = y;

    // Traverse in the given direction and form the number
    while (mx >= 0 && mx < height && my >= 0 && my < width && isdigit(grid[mx][my])) {
        num = num * 10 + (grid[mx][my] - '0');
        mx += direction.x;
        my += direction.y;
    }

    return num;
}

int main(int argc, char *argv[]) {
    // Define grid input
    char input[HEIGHT][WIDTH];
    int width = 0, height = 0;

    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Failed to open file.\n");
        return 1;
    }

    // Read the input file into the grid
    while (fgets(input[height], sizeof(input[0]), file)) {
        input[height][strcspn(input[height], "\n")] = '\0'; // Trim newline
        if (width == 0) {
            width = strlen(input[height]); // Set width only for the first line
        }
        height++;
    }

    fclose(file);

    int sum = 0;

    // Process the grid
    for (int x = 0; x < height; x++) {
        for (int y = 0; y < width; y++) {
            char character = input[x][y];

            // Check for asterisk
            if (character == '*') {
                int numCount = 0;  // Counter for valid adjacent numbers
                int numbers[2] = {0, 0};  // Array to hold the two full numbers adjacent to the asterisk
                int numIndex = 0;  // Index for the numbers array

                // Check the neighboring cells for numbers
                for (int d = 0; d < 8; d++) {
                    int nx = x + Directions[d].x;
                    int ny = y + Directions[d].y;

                    // Ensure we're within grid bounds
                    if (nx < 0 || nx >= height || ny < 0 || ny >= width) {
                        continue;
                    }

                    char nc = input[nx][ny];

                    // If it's a digit, start forming the full number in that direction
                    if (isdigit(nc)) {
                        int num = get_full_number(input, nx, ny, Directions[d], width, height);

                        // Avoid duplicates
                        int isDuplicate = 0;
                        for (int i = 0; i < numIndex; i++) {
                            if (numbers[i] == num) {
                                isDuplicate = 1;
                                break;
                            }
                        }

                        if (!isDuplicate && numIndex < 2) {
                            numbers[numIndex++] = num;
                            numCount++;
                        }
                    }
                }

                // If exactly 2 numbers are found, multiply them and add to the total sum
                if (numCount == 2) {
                    int product = numbers[0] * numbers[1];
                    sum += product;
                }
            }
        }
    }

    printf("Total sum of products of adjacent numbers: %d\n", sum);
    return 0;
}
