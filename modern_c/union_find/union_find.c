#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

// Data structure that utilizes an array of indexes to represent a set of disjoitn sets.  

// Functions prototypes
void forest_init(size_t n, size_t parent[n]);
size_t find(size_t n, size_t const parent[n], size_t i);
void find_replace(size_t n, size_t parent[n], size_t i, size_t desired_parent);
size_t find_compress(size_t n, size_t parent[n], size_t i);
void union_elements(size_t n, size_t parent[n], size_t i, size_t j);

int main(void) {
    size_t n = 10;
    size_t *parent = malloc(sizeof(size_t[n]));

    if (parent == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Initialize the forest
    forest_init(n, parent);
    printf("Forest initialized: each element is it's own root\n");

    // Perform some union operations to create some trees
    union_elements(n, parent, 0, 1);
    union_elements(n, parent, 1, 2);
    union_elements(n, parent, 3, 4);

    printf("After union operations:\n");
    printf("Father of 0: %zu\n", find(n, parent, 0));
    printf("Father of 1: %zu\n", find(n, parent, 1));

    // find_compress test
    printf("find_compress test:\n");
    size_t root = find_compress(n, parent, 0);
    
    printf("Root of 0 after compression: %zu\n", root);
    printf("New father of 0: %zu\n", parent[0]);
    printf("New father of 1: %zu\n", parent[1]);

    // Final integrity check
    if (parent[0] == SIZE_MAX && parent[1] == root) {
        printf("Path compression successful\n");
    }

    free(parent);
    return EXIT_SUCCESS;
}

// Initialization function: Create an unitary partition
// Each element i has a parent[i] = SIZE_MAX to indicate that it is a root
void forest_init(size_t n, size_t parent[n]) {
    for (size_t i = 0; i < n; ++i) {
        parent[i] = SIZE_MAX;
    }
} 

// Find function: Returns the root of the tree containing element i
size_t find(size_t n, size_t const parent[n], size_t i) {
    // Verify that i is within bounds
    assert(i < n && "Index out of bounds");

    // WHile the current element is not a root
    while (parent[i] != SIZE_MAX) {
        i = parent[i];

        assert(i < n && "Index out of bounds during traversal");
    }

    // At this point, i is the root of the tree
    return i;
}


// Find and replace function: Finds the root of the tree containing element i and replaces it with desired_parent
void find_replace(size_t n, size_t parent[n], size_t i, size_t desired_parent) {
    // Verify that i and desired_parent are within bounds
    assert(i < n && "Index i out of bounds");
    assert((desired_parent < n || desired_parent == SIZE_MAX) && "Desired parent index out of bounds");
    
    // Find the root of the tree containing element i
    while (parent[i] != SIZE_MAX) {
        size_t next = parent[i]; // Store the next index before overwriting it
        parent[i] = desired_parent; // Replace the parent with the desired parent
        i = next; // Move to the next index in the path
    }
}

// Find and compress function: Finds the root of the tree containing element i and compresses the path
size_t find_compress(size_t n, size_t parent[n], size_t i) {
    // Verify that i is within bounds
    assert(i < n && "Index out of bounds");
    
    // Find the root of the tree containing element i
    size_t root = find(n, parent, i);

    // Using find_replace to make all nodes in the path point directly to the root
    find_replace(n, parent, i, root);

    return root;
}

void union_elements(size_t n, size_t parent[n], size_t i, size_t j) {
    // Verify that i and j are within bounds
    assert(i < n && "Index i out of bounds");
    assert(j < n && "Index j out of bounds");

    // Find the roots of the trees containing elements i and j
    size_t root_i = find_compress(n, parent, i);
    size_t root_j = find_compress(n, parent, j);

    if (root_i != root_j) {
        // Make root_i the parent of root_j
       parent[root_j] = root_i;
    }
}
