/*
 * Merge Sort in C following modern standards. 
 *
 * Developed with integers, but can be easily adapted to other data types.
 *
 * */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

bool is_sorted(size_t n, int const array[static n]);
void merge_sort(size_t n, int array[static n], size_t left, size_t right);
static void merge(size_t n, int array[static n], size_t left, size_t mid, size_t right);

int main(int argc, char *argv[argc + 1])
{
    (void)argv;
    (void)argc;

    int array[] = {38, 27, 43, 3, 9, 82, 10};
    size_t const n = sizeof(array) / sizeof(array[0]);

    // Sorting the array using merge sort
    merge_sort(n, array, 0, n - 1);

    // Challenge 1 validation
    if (is_sorted(n, array)) {
        printf("The array is sorted:\n");
        for (size_t i = 0; i < n; i++) {
            printf("%d ", array[i]);
        }
        printf("\n");
    } else {
        fprintf(stderr, "The array is not sorted.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Routine to provee that the array is sorted
bool is_sorted(size_t n, int const array[static n]) {
    for (size_t i = 0; i < n - 1; i++) {
        if (array[i] > array[i + 1]) return false; 
    }
    return true;
}

static void  merge(size_t n, int array[static n], size_t left, size_t mid, size_t right)
{
    size_t const n1 = mid - left + 1;
    size_t const n2 = right - mid;

    // Create temporary arrays
    int leftArray[n1], rightArray[n2];

    // Copy data to temporary arrays
    for (size_t i = 0; i < n1; i++) leftArray[i] = array[left + i];
    for (size_t j = 0; j < n2; j++) rightArray[j] = array[mid + 1 + j];

    // Definition of i, j, k where they are used
    size_t i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (leftArray[i] <= rightArray[j]) {
            array[k++] = leftArray[i++];
        } else {
        array[k++] = rightArray[j++];
        }     
    }

    // Copy the remaining elements of the arrays
    while (i < n1) array[k++] = leftArray[i++];
    while (j < n2) array[k++] = rightArray[j++];
}

void merge_sort(size_t n, int array[static n], size_t left, size_t right) {
    if (left < right) {
        // Calculate the midpoint of the array
        size_t  mid = left + (right - left) / 2;

        // Sort first and second halves
        merge_sort(n, array, left, mid);
        merge_sort(n, array, mid + 1, right);

        // Merge the sorted halves
        merge(n, array, left, mid, right);
    }
}
