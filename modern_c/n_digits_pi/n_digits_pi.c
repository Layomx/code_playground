#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void calculate_pi(size_t n) {
    // For N digits, we need an array (10 * n / 3)
    size_t len = (10 * n / 3) + 1;
    int *a = malloc(len * sizeof(int));

    if (a == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Initialize the array with 2s
    for (size_t i = 0; i < len; i++) {
        a[i] = 2;
    }

    int n_digits_printed = 0;
    int held_digits = 0;
    int count_9s = 0;

    for (size_t i = 1; i <= n; i++) {
        int q = 0;
        for (size_t j = len; j > 0; j--) {
            int x = 10 * a[j - 1] + q * (int)j;
            a[j - 1] = x % (2 * (int)j - 1);
            q = x / (2 * (int)j - 1);
        }

        a[0] = q % 10;
        q = q / 10;

        // Handle carrying and held digits
        if (q == 9) {
            count_9s++;
        } else if (q == 10) {
            printf("%d", held_digits + 1);
            for (int k = 0; k < count_9s; k++) printf("0");
            held_digits = 0;
            count_9s = 0;
        } else {
            if (n_digits_printed > 0) printf("%d", held_digits);
            if (n_digits_printed == 1) printf(".");

            for (int k = 0; k < count_9s; k++) printf("9");
            held_digits = q;
            count_9s = 0;
        }
        n_digits_printed++;
    }

    // Print the last held digit if necessary
    printf("%d\n", held_digits);

    free(a);
}

int main(void) {
    size_t n;
    printf("Enter the number of digits of Pi to calculate: ");
    if (scanf("%zu", &n) != 1 || n == 0) return EXIT_FAILURE;

    calculate_pi(n);

    return EXIT_SUCCESS;
}
