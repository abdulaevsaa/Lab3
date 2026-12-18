#include "deque.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int sizes[] = {1000, 5000, 10000, 20000, 30000, 50000, 75000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    srand((unsigned int)time(NULL));

    printf("%-10s %-18s %-18s\n", "Размер N", "Пузырёк (сек)", "Пирамидальная (сек)");
    printf("------------------------------------------------\n");

    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        int *arr = malloc(n * sizeof(int));
        Deque *dq = create_deque();

        if (!arr || !dq) {
            printf("Ошибка выделения памяти для N=%d\n", n);
            free(arr);
            if (dq) free_deque(dq);
            return 1;
        }

        for (int j = 0; j < n; j++) {
            int val = rand() % 100000;
            arr[j] = val;
            push_back(dq, val);
        }

        clock_t start = clock();
        bubble_sort_deque(dq);
        double t_bubble = (double)(clock() - start) / CLOCKS_PER_SEC;

        start = clock();
        heap_sort(arr, n);
        double t_heap = (double)(clock() - start) / CLOCKS_PER_SEC;

        printf("%-10d %-18.6f %-18.6f\n", n, t_bubble, t_heap);

        free(arr);
        free_deque(dq);
    }

    return 0;
}