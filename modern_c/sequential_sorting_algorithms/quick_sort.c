#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

// Prototipos de funciones mediante estandares de C moderno
bool is_sorted(size_t n, int const array[static n]);
void quick_sort(size_t n, int array[static n], size_t low, size_t high);
static size_t partition(size_t n, int array[static n], size_t low, size_t high);

int main(void) {
    int array[] = {38, 27, 3, 43, 9, 82, 10};
    size_t const n = sizeof(array) / sizeof(array[0]);

    quick_sort(n, array, 0, n - 1);

    if (is_sorted(n, array)) {
        printf("Quick Sort exitoso:\n");
        for (size_t i = 0; i < n; i++) printf("%d ", array[i]);
        printf("\n");
    } else {
        fprintf(stderr, "Error: El array no está ordenado correctamente.\n");
        return EXIT_FAILURE;
        }

    return EXIT_SUCCESS;
}

bool is_sorted(size_t n, int const array[static n]) {
    for (size_t i = 1; i < n; i++) {
        if (array[i] > array[i + 1]) return false;
    }
    return true;
}

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static size_t partition(size_t n, int array[static n], size_t low, size_t high) {
    (void)n; // Evita advertencias de variable no utilizada
    int pivot = array[high]; // Elige el último elemento como pivote
    size_t i = low;

    for (size_t j = low; j < high; j++) {
        if (array[j] <= pivot) {
            swap(&array[i], &array[j]);
            i++;
        }
    }
    swap(&array[i], &array[high]); // Coloca el pivote en su posición correcta
    return i; // Retorna el índice del pivote después de la partición
}

void quick_sort(size_t n, int array[static n], size_t low, size_t high) {
    if (low < high) {
        size_t pi = partition(n, array, low, high); // Particiona el array

        // Ordena recursivamente los subarrays
        if (pi > 0) quick_sort(n, array, low, pi - 1); // Evita underflow
        quick_sort(n, array, pi + 1, high);
    }
}
