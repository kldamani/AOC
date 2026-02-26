#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the number of cubes for each color
typedef struct {
    int red;
    int green;
    int blue;
} CubeCount;

// Function to parse a line describing cubes
void parseCubes(char* line, CubeCount* cubes) {
    char* token = strtok(line, ",");
    while (token != NULL) {
        int count;
        char color[15];
        
        // Extract number and color
        sscanf(token, "%d %s", &count, color);
        
        // Update the appropriate color count
        if (strcmp(color, "red") == 0) {
            cubes->red += count;
        } else if (strcmp(color, "green") == 0) {
            cubes->green += count;
        } else if (strcmp(color, "blue") == 0) {
            cubes->blue += count;
        }
        
        // Move to the next token
        token = strtok(NULL, ",");
    }
}

// Function to check if the game set exceeds the limit
int exceedsLimit(CubeCount* cubes) {
    int redLimit = 12, greenLimit = 13, blueLimit = 14;
    
    // Check if any color exceeds the limit
    if (cubes->red > redLimit || cubes->green > greenLimit || cubes->blue > blueLimit) {
        return 1; // Set exceeds the limit
    }
    
    return 0; // Set is valid
}

int main() {
    char text[1024];
    int sum = 0;

    // Open the input file
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;  // Exit the program if file cannot be opened
    }

    // Read each line from the file
    while (fgets(text, sizeof(text), file)) {
        // Game ID extraction from the format "Game X: "
        int gameId;
        if (sscanf(text, "Game %d:", &gameId) == 0) {
            // Skip lines that don't match the expected "Game X:" format
            continue;
        }

        CubeCount totalCubes = {0, 0, 0}; // Initialize total cubes count for each game
        int isValidGame = 1; // Flag to track if the game is valid

        // Start parsing the game details after the "Game X: " part
        char* token = strchr(text, ':') + 1; // Move past the "Game X: "
        
        // Process each set of cubes separated by ';'
        while (token != NULL) {
            char* nextToken = strchr(token, ';');
            if (nextToken != NULL) {
                *nextToken = '\0'; // Terminate the current set string
                nextToken++; // Move past the semicolon
            }

            CubeCount cubes = {0, 0, 0}; // Initialize cubes count for this set
            parseCubes(token, &cubes);

            // Check if the set exceeds the limit
            if (exceedsLimit(&cubes)) {
                printf("Game %d Set Invalid: Red: %d, Green: %d, Blue: %d\n", gameId, cubes.red, cubes.green, cubes.blue);
                isValidGame = 0; // Mark the game as invalid if any set exceeds the limit
                break; // No need to check further sets for this game
            }

            token = nextToken; // Move to the next set of cubes
        }

        // Only add game ID to sum if the game is valid
        if (isValidGame) {
            printf("Game %d is valid.\n", gameId);
            sum += gameId;
        }
    }

    // Output the sum of possible game IDs
    printf("Sum of possible game IDs: %d\n", sum);
    
    // Close the file
    fclose(file);
    
    return 0;
}
