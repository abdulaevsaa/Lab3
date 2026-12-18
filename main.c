#include "deque.h"
#include "sort.h"
#include "file_io.h"
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

static void print_deque(Deque *dq) {
    Node *cur = dq->front;
    while (cur) {
        printf("%d", cur->data);
        if (cur->next) printf(" ");
        cur = cur->next;
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    char line[1024];
    char orig[1024], sorted[1024];
    char choice[16];
    const char *filename = "data.txt";
    int repeat = 1;

    if (argc >= 2) {
        if (argc == 3 && strcmp(argv[1], "--file") == 0) {
            if (load_file(argv[2], orig, sizeof(orig), sorted, sizeof(sorted)) == 0) {
                printf("Чтение из файла %s:\n", argv[2]);
                printf("До сортировки: %s", orig);
                printf("После сортировки: %s", sorted);
                return 0;
            } else {
                printf("Ошибка чтения файла %s.\n", argv[2]);
                return 1;
            }
        } else {
            printf("Использование: %s --file <имя_файла>\n", argv[0]);
            return 1;
        }
    }

    do {
        printf("\nВведите целые числа через пробел: ");
        if (!fgets(line, sizeof(line), stdin)) {
            printf("Ошибка ввода.\n");
            break;
        }

        Deque *dq = create_deque();
        if (!dq) {
            printf("Ошибка выделения памяти.\n");
            return 1;
        }

        if (parse_numbers(line, dq) == 0) {
            printf("Числа не распознаны.\n");
            free_deque(dq);
        } else {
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
        }

        printf("\nПовторить работу? (y - да, любой другой ввод - выход): ");
        if (!fgets(choice, sizeof(choice), stdin)) {
            repeat = 0;
        } else if (choice[0] == 'y' || choice[0] == 'Y') {
            repeat = 1;
        } else {
            repeat = 0;
        }
    } while (repeat);

    return 0;
}