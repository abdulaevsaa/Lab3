#include "file_io.h"
#include <stdio.h>
#include <string.h>

int save_deque(const char *filename, Deque *dq, const char *mode) {
    FILE *f = fopen(filename, mode);
    if (!f) return -1;
    Node *cur = dq->front;
    while (cur) {
        fprintf(f, "%d", cur->data);
        if (cur->next) fprintf(f, " ");
        cur = cur->next;
    }
    fprintf(f, "\n");
    fclose(f);
    return 0;
}

int load_file(const char *filename, char *orig, int orig_sz, char *sorted, int sorted_sz) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;
    if (!fgets(orig, orig_sz, f)) {
        fclose(f);
        return -1;
    }
    if (!fgets(sorted, sorted_sz, f))
        sorted[0] = '\0';
    fclose(f);
    return 0;
}

int parse_numbers(const char *line, Deque *dq) {
    int num, offset, count = 0;
    const char *p = line;
    while (sscanf(p, "%d%n", &num, &offset) == 1) {
        push_back(dq, num);
        count++;
        p += offset;
    }
    return count;
}