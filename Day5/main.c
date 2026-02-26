#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*-------------------------------
  Linked List Data Structures
-------------------------------*/

// Node to hold one map line (i.e. one line of numbers)
typedef struct MapLineNode {
    long long *values;         // Dynamically allocated array of numbers (64-bit)
    size_t count;              // Number of numbers in this line
    struct MapLineNode *next;  // Pointer to the next map line in the group
} MapLineNode;

// Node to represent a group of map lines
typedef struct MapGroupNode {
    MapLineNode *mapLinesHead; // Head of the linked list of map lines
    struct MapGroupNode *next; // Pointer to the next group
} MapGroupNode;

/*-----------------------------------------
  Linked List Helper Functions
-----------------------------------------*/

// Create a new map line node with given values and count.
MapLineNode* createMapLineNode(long long *values, size_t count) {
    MapLineNode *node = malloc(sizeof(MapLineNode));
    if (!node) {
        fprintf(stderr, "Memory allocation error\n");
        exit(1);
    }
    node->values = values;
    node->count = count;
    node->next = NULL;
    return node;
}

// Append a map line node to the specified group.
void appendMapLine(MapGroupNode *group, MapLineNode *line) {
    if (!group->mapLinesHead) {
        group->mapLinesHead = line;
    } else {
        MapLineNode *current = group->mapLinesHead;
        while (current->next)
            current = current->next;
        current->next = line;
    }
}

// Create a new group node.
MapGroupNode* createMapGroupNode(void) {
    MapGroupNode *node = malloc(sizeof(MapGroupNode));
    if (!node) {
        fprintf(stderr, "Memory allocation error\n");
        exit(1);
    }
    node->mapLinesHead = NULL;
    node->next = NULL;
    return node;
}

// Append a group node to the linked list of groups.
void appendMapGroup(MapGroupNode **head, MapGroupNode *group) {
    if (!*head) {
        *head = group;
    } else {
        MapGroupNode *current = *head;
        while (current->next)
            current = current->next;
        current->next = group;
    }
}

// Free all allocated memory for the groups and their map lines.
void freeGroups(MapGroupNode *head) {
    while (head) {
        MapGroupNode *tempGroup = head;
        MapLineNode *line = head->mapLinesHead;
        while (line) {
            MapLineNode *tempLine = line;
            free(line->values);
            line = line->next;
            free(tempLine);
        }
        head = head->next;
        free(tempGroup);
    }
}

/*-----------------------------------------
  Main Program: File I/O and Processing
-----------------------------------------*/

int main(void) {
    FILE *f = fopen("input.txt", "r");
    if (!f) {
        fprintf(stderr, "Unable to open input.txt\n");
        return 1;
    }
    
    char buffer[1024];
    size_t len;

    /*-----------------------------------------------------
      1. Read the first line (seeds line) and parse seeds.
         Expected format: "seeds: <num1> <num2> <num3> ..."
    -----------------------------------------------------*/
    if (fgets(buffer, sizeof(buffer), f) == NULL) {
        fprintf(stderr, "Error reading file\n");
        fclose(f);
        return 1;
    }
    // Remove the newline character if present
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
        buffer[len - 1] = '\0';
    
    // Remove the "seeds: " prefix if present
    const char *seedsPrefix = "seeds: ";
    char *seedStr = buffer;
    char *prefixPos = strstr(buffer, seedsPrefix);
    if (prefixPos != NULL) {
        seedStr = prefixPos + strlen(seedsPrefix);
    }
    
    // Parse the seeds into a dynamic array of long long.
    long long *seeds = NULL;
    size_t seedsCount = 0, seedsCapacity = 0;
    char *token = strtok(seedStr, " ");
    while (token != NULL) {
        long long value = strtoll(token, NULL, 10);
        if (seedsCount == seedsCapacity) {
            seedsCapacity = (seedsCapacity == 0) ? 4 : seedsCapacity * 2;
            seeds = realloc(seeds, seedsCapacity * sizeof(long long));
            if (!seeds) {
                fprintf(stderr, "Memory allocation error for seeds\n");
                exit(1);
            }
        }
        seeds[seedsCount++] = value;
        token = strtok(NULL, " ");
    }
    
    /*-----------------------------------------------------
      2. Read the remaining lines and build the groups.
         If a line does not start with a digit, it is a group delimiter.
         Otherwise, it is a map line (a series of numbers).
    -----------------------------------------------------*/
    MapGroupNode *groupsHead = NULL;
    MapGroupNode *currentGroup = NULL;
    
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        // Remove newline character
        len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n')
            buffer[len - 1] = '\0';
        // Skip empty lines
        if (buffer[0] == '\0')
            continue;
        
        // Check if the line starts with a digit
        if (!isdigit((unsigned char)buffer[0])) {
            // Line is a group delimiter; create a new group.
            currentGroup = createMapGroupNode();
            appendMapGroup(&groupsHead, currentGroup);
        } else {
            // Line begins with a digit; parse it into numbers.
            size_t count = 0, capacity = 4;
            long long *values = malloc(capacity * sizeof(long long));
            if (!values) {
                fprintf(stderr, "Memory allocation error for map line values\n");
                exit(1);
            }
            char *lineToken = strtok(buffer, " ");
            while (lineToken != NULL) {
                if (count == capacity) {
                    capacity *= 2;
                    values = realloc(values, capacity * sizeof(long long));
                    if (!values) {
                        fprintf(stderr, "Memory allocation error for map line values\n");
                        exit(1);
                    }
                }
                values[count++] = strtoll(lineToken, NULL, 10);
                lineToken = strtok(NULL, " ");
            }
            // Create a new MapLineNode with the parsed values.
            MapLineNode *lineNode = createMapLineNode(values, count);
            // If no current group exists, create one.
            if (currentGroup == NULL) {
                currentGroup = createMapGroupNode();
                appendMapGroup(&groupsHead, currentGroup);
            }
            // Append the map line node to the current group.
            appendMapLine(currentGroup, lineNode);
        }
    }
    fclose(f);
    
    /*-----------------------------------------------------
      3. Process each seed through the groups.
         For each seed, for each group, if a map line in that
         group satisfies:
            seed >= map_line[1] and seed < map_line[1] + map_line[2]
         then update:
            seed = map_line[0] + (seed - map_line[1])
         Finally, choose the minimum final seed as the solution.
    -----------------------------------------------------*/
    long long solution = 1000000000000000LL;
    for (size_t i = 0; i < seedsCount; i++) {
        long long seed = seeds[i];
        // Traverse all groups in order.
        for (MapGroupNode *group = groupsHead; group != NULL; group = group->next) {
            MapLineNode *candidate = NULL;
            // Traverse the map lines in the current group.
            for (MapLineNode *line = group->mapLinesHead; line != NULL; line = line->next) {
                if (line->count >= 3) {
                    if (seed >= line->values[1] && seed < line->values[1] + line->values[2]) {
                        candidate = line;  // The last matching map line is used.
                    }
                }
            }
            if (candidate != NULL) {
                seed = candidate->values[0] + seed - candidate->values[1];
            }
        }
        if (seed < solution)
            solution = seed;
    }
    
    printf("Solution: %lld\n", solution);
    
    /*-----------------------------------------------------
      4. Clean up: free allocated memory.
    -----------------------------------------------------*/
    free(seeds);
    freeGroups(groupsHead);
    
    return 0;
}
