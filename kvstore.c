/**
 * Simple Key-Value Database Implementation in C
 * 
 * This is a basic hash table-based key-value store with:
 * - In-memory storage using hash table with chaining for collision resolution
 * - CSV file persistence
 * - Performance monitoring for all operations
 * 
 * Author: Database Learning Project
 * Version: 1.0 (Initial Phase)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <sys/time.h>

#define DB_FILE "database.csv"  // File for persistent storage

#define HASH_SIZE 100          // Number of buckets in hash table
#define MAX_KEY_SIZE 256       // Maximum key length
#define MAX_VALUE_SIZE 1024    // Maximum value length

/**
 * Node structure for hash table chaining
 * Each bucket in the hash table contains a linked list of nodes
 */
typedef struct Node {
    char key[MAX_KEY_SIZE];    // The key string
    char value[MAX_VALUE_SIZE]; // The value string
    struct Node* next;         // Pointer to next node in chain
} Node;

/**
 * Hash map structure containing array of buckets
 */
typedef struct {
    Node* buckets[HASH_SIZE];  // Array of pointers to first node in each bucket
} HashMap;

/**
 * Performance statistics for a specific operation type
 */
typedef struct {
    double total_time;         // Total time spent on this operation type (microseconds)
    unsigned long operations;  // Total number of operations performed
} PerformanceStats;

/**
 * Complete database performance statistics
 */
typedef struct {
    PerformanceStats read_stats;      // GET operation statistics
    PerformanceStats write_stats;     // SET operation statistics  
    PerformanceStats file_save_stats; // File save operation statistics
    PerformanceStats file_load_stats; // File load operation statistics
} DatabaseStats;

// Global performance statistics
DatabaseStats db_stats = {0};

/**
 * Get current time in microseconds for precise timing measurements
 * @return Current time in microseconds since epoch
 */
double get_time_microseconds() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000000.0 + tv.tv_usec;
}

/**
 * djb2 hash function - simple and effective hash function
 * @param key The key string to hash
 * @return Hash value modulo HASH_SIZE
 */
unsigned int hash(const char* key) {
    unsigned int hash = 5381;
    int c;
    while ((c = *key++))
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c
    return hash % HASH_SIZE;
}

/**
 * Create and initialize a new hash map
 * @return Pointer to newly allocated and initialized HashMap
 */
HashMap* create_hashmap() {
    HashMap* map = malloc(sizeof(HashMap));
    for (int i = 0; i < HASH_SIZE; i++) {
        map->buckets[i] = NULL;  // Initialize all buckets to NULL
    }
    return map;
}

void set(HashMap* map, const char* key, const char* value) {
    double start_time = get_time_microseconds();
    
    unsigned int index = hash(key);
    Node* current = map->buckets[index];
    
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            strncpy(current->value, value, MAX_VALUE_SIZE - 1);
            current->value[MAX_VALUE_SIZE - 1] = '\0';
            
            double end_time = get_time_microseconds();
            db_stats.write_stats.total_time += (end_time - start_time);
            db_stats.write_stats.operations++;
            return;
        }
        current = current->next;
    }
    
    Node* new_node = malloc(sizeof(Node));
    strncpy(new_node->key, key, MAX_KEY_SIZE - 1);
    new_node->key[MAX_KEY_SIZE - 1] = '\0';
    strncpy(new_node->value, value, MAX_VALUE_SIZE - 1);
    new_node->value[MAX_VALUE_SIZE - 1] = '\0';
    new_node->next = map->buckets[index];
    map->buckets[index] = new_node;
    
    double end_time = get_time_microseconds();
    db_stats.write_stats.total_time += (end_time - start_time);
    db_stats.write_stats.operations++;
}

char* get(HashMap* map, const char* key) {
    double start_time = get_time_microseconds();
    
    unsigned int index = hash(key);
    Node* current = map->buckets[index];
    
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            double end_time = get_time_microseconds();
            db_stats.read_stats.total_time += (end_time - start_time);
            db_stats.read_stats.operations++;
            return current->value;
        }
        current = current->next;
    }
    
    double end_time = get_time_microseconds();
    db_stats.read_stats.total_time += (end_time - start_time);
    db_stats.read_stats.operations++;
    return NULL;
}

void save_to_file(HashMap* map) {
    double start_time = get_time_microseconds();
    
    FILE* file = fopen(DB_FILE, "w");
    if (!file) {
        printf("Error: Could not save to file\n");
        return;
    }
    
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* current = map->buckets[i];
        while (current != NULL) {
            fprintf(file, "%s,%s\n", current->key, current->value);
            current = current->next;
        }
    }
    
    fclose(file);
    
    double end_time = get_time_microseconds();
    db_stats.file_save_stats.total_time += (end_time - start_time);
    db_stats.file_save_stats.operations++;
}

void load_from_file(HashMap* map) {
    double start_time = get_time_microseconds();
    
    FILE* file = fopen(DB_FILE, "r");
    if (!file) {
        return;
    }
    
    char line[MAX_KEY_SIZE + MAX_VALUE_SIZE + 2];
    while (fgets(line, sizeof(line), file)) {
        char* comma = strchr(line, ',');
        if (comma) {
            *comma = '\0';
            char* key = line;
            char* value = comma + 1;
            
            char* newline = strchr(value, '\n');
            if (newline) *newline = '\0';
            
            set(map, key, value);
        }
    }
    
    fclose(file);
    
    double end_time = get_time_microseconds();
    db_stats.file_load_stats.total_time += (end_time - start_time);
    db_stats.file_load_stats.operations++;
}

void print_performance_stats() {
    printf("\n=== PERFORMANCE STATISTICS ===\n");
    
    if (db_stats.read_stats.operations > 0) {
        printf("READ Operations:\n");
        printf("  Total operations: %lu\n", db_stats.read_stats.operations);
        printf("  Total time: %.2f microseconds\n", db_stats.read_stats.total_time);
        printf("  Average time per operation: %.2f microseconds\n", 
               db_stats.read_stats.total_time / db_stats.read_stats.operations);
    }
    
    if (db_stats.write_stats.operations > 0) {
        printf("WRITE Operations:\n");
        printf("  Total operations: %lu\n", db_stats.write_stats.operations);
        printf("  Total time: %.2f microseconds\n", db_stats.write_stats.total_time);
        printf("  Average time per operation: %.2f microseconds\n", 
               db_stats.write_stats.total_time / db_stats.write_stats.operations);
    }
    
    if (db_stats.file_save_stats.operations > 0) {
        printf("FILE SAVE Operations:\n");
        printf("  Total operations: %lu\n", db_stats.file_save_stats.operations);
        printf("  Total time: %.2f microseconds\n", db_stats.file_save_stats.total_time);
        printf("  Average time per operation: %.2f microseconds\n", 
               db_stats.file_save_stats.total_time / db_stats.file_save_stats.operations);
    }
    
    if (db_stats.file_load_stats.operations > 0) {
        printf("FILE LOAD Operations:\n");
        printf("  Total operations: %lu\n", db_stats.file_load_stats.operations);
        printf("  Total time: %.2f microseconds\n", db_stats.file_load_stats.total_time);
        printf("  Average time per operation: %.2f microseconds\n", 
               db_stats.file_load_stats.total_time / db_stats.file_load_stats.operations);
    }
    printf("===============================\n");
}

void free_hashmap(HashMap* map) {
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* current = map->buckets[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(map);
}

int main() {
    HashMap* db = create_hashmap();
    char command[10];
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    
    load_from_file(db);
    
    printf("Simple Key-Value Database (with performance monitoring)\n");
    printf("Commands: set <key> <value>, get <key>, save, stats, quit\n");
    
    while (true) {
        printf("> ");
        if (scanf("%s", command) != 1) break;
        
        if (strcmp(command, "quit") == 0) {
            save_to_file(db);
            print_performance_stats();
            break;
        } else if (strcmp(command, "save") == 0) {
            save_to_file(db);
            printf("Database saved\n");
        } else if (strcmp(command, "stats") == 0) {
            print_performance_stats();
        } else if (strcmp(command, "set") == 0) {
            if (scanf("%s %s", key, value) == 2) {
                set(db, key, value);
                printf("OK\n");
            } else {
                printf("Usage: set <key> <value>\n");
            }
        } else if (strcmp(command, "get") == 0) {
            if (scanf("%s", key) == 1) {
                char* result = get(db, key);
                if (result) {
                    printf("%s\n", result);
                } else {
                    printf("Key not found\n");
                }
            } else {
                printf("Usage: get <key>\n");
            }
        } else {
            printf("Unknown command: %s\n", command);
        }
    }
    
    free_hashmap(db);
    return 0;
}