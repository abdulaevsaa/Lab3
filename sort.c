#include "sort.h"
#include "stddef.h"

static void swap(int *x, int *y) {
    int t = *x;
    *x = *y;
    *y = t;
}

void bubble_sort_deque(Deque *dq) {
    if (dq->size < 2) return;
    int swapped;
    Node *end = NULL;
    do {
        swapped = 0;
        Node *cur = dq->front;
        while (cur->next != end) {
            if (cur->data > cur->next->data) {
                swap(&cur->data, &cur->next->data);
                swapped = 1;
            }
            cur = cur->next;
        }
        end = cur;
    } while (swapped);
}

void bubble_sort(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                swap(&a[j], &a[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

static void heapify(int *a, int n, int i) {
    int max = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && a[l] > a[max]) max = l;
    if (r < n && a[r] > a[max]) max = r;

    if (max != i) {
        swap(&a[i], &a[max]);
        heapify(a, n, max);
    }
}

void heap_sort(int *a, int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(&a[0], &a[i]);
        heapify(a, i, 0);
    }
}