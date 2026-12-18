#include "deque.h"
#include "sort.h"
#include "file_io.h"
#include <stdio.h>
#include <string.h>

static void print_deque(Deque *dq) {
    Node *cur = dq->front;
    while (cur) {
        printf("%d", cur->data);
        if (cur->next) printf(" ");
        cur = cur->next;
    }
    printf("\n");
}

int main(void) {
    char line[1024];
    char orig[1024], sorted[1024];
    const char *filename = "data.txt";

    printf("Введите целые числа через пробел: ");
    if (!fgets(line, sizeof(line), stdin)) {
        printf("Ошибка ввода.\n");
        return 1;
    }

    Deque *dq = create_deque();
    if (!dq) {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }

    if (parse_numbers(line, dq) == 0) {
        printf("Числа не распознаны.\n");
        free_deque(dq);
        return 1;
    }

    printf("Исходный дек: ");
    print_deque(dq);

    if (save_deque(filename, dq, "w") != 0) {
        printf("Ошибка записи в файл.\n");
        free_deque(dq);
        return 1;
    }

    bubble_sort_deque(dq);
    printf("Отсортированный дек: ");
    print_deque(dq);

    if (save_deque(filename, dq, "a") != 0) {
        printf("Ошибка дозаписи в файл.\n");
        free_deque(dq);
        return 1;
    }

    free_deque(dq);

    printf("\nЧтение из файла %s:\n", filename);
    if (load_file(filename, orig, sizeof(orig), sorted, sizeof(sorted)) == 0) {
        printf("До сортировки: %s", orig);
        printf("После сортировки: %s", sorted);
    } else {
        printf("Ошибка чтения файла.\n");
        return 1;
    }

    return 0;
}