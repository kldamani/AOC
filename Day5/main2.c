#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*-------------------------------
  Linked List Data Structures
-------------------------------*/

// Node to hold one map line (i.e. one line of mapping data)
// We assume each map line is given in the format: "<dest> <source> <range>"
typedef struct MapLineNode {
    long long source;         // Lower bound of the source range
    long long dest;           // Base destination value
    long long range;          // Length of the range
    struct MapLineNode *next; // Pointer to the next map line in the group
} MapLineNode;

// Node to represent a group of map lines
typedef struct MapGroupNode {
    MapLineNode *mapLinesHead; // Head of the linked list of map lines
    struct MapGroupNode *next; // Pointer to the next group
} MapGroupNode;

/*-----------------------------------------
  Linked List Helper Functions
-----------------------------------------*/

// Create a new map line node with the given dest, source, and range.
MapLineNode* createMapLineNode(long long dest, long long source, long long range) {
    MapLineNode *node = malloc(sizeof(MapLineNode));
    if (!node) {
        fprintf(stderr, "Memory allocation error\n");
        exit(1);
    }
    node->dest = dest;
    node->source = source;
    node->range = range;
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
         Otherwise, it is a map line in the format:
         "<dest> <source> <range>"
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
            // Line begins with a digit; parse it into three numbers.
            // We assume the format: "<dest> <source> <range>"
            char *lineToken = strtok(buffer, " ");
            if (lineToken == NULL) continue;
            long long dest = strtoll(lineToken, NULL, 10);
            
            lineToken = strtok(NULL, " ");
            if (lineToken == NULL) continue;
            long long source = strtoll(lineToken, NULL, 10);
            
            lineToken = strtok(NULL, " ");
            if (lineToken == NULL) continue;
            long long range = strtoll(lineToken, NULL, 10);
            
            // Create a new MapLineNode with the parsed values.
            MapLineNode *lineNode = createMapLineNode(dest, source, range);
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
            seed >= source and seed < source + range
         then update:
            seed = dest + (seed - source)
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
                // Check if the seed falls within the source range.
                if (seed >= line->source && seed < line->source + line->range) {
                    candidate = line;  // The last matching map line is used.
                }
            }
            if (candidate != NULL) {
                seed = candidate->dest + (seed - candidate->source);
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
