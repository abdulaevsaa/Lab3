#include "deque.h"
#include <stdlib.h>

Deque *create_deque(void) {
    Deque *dq = malloc(sizeof(Deque));
    if (!dq) return NULL;
    dq->front = NULL;
    dq->rear = NULL;
    dq->size = 0;
    return dq;
}

void push_back(Deque *dq, int val) {
    Node *n = malloc(sizeof(Node));
    if (!n) return;
    n->data = val;
    n->next = NULL;
    n->prev = dq->rear;
    if (dq->rear)
        dq->rear->next = n;
    else
        dq->front = n;
    dq->rear = n;
    dq->size++;
}

void free_deque(Deque *dq) {
    Node *cur = dq->front;
    while (cur) {
        Node *tmp = cur->next;
        free(cur);
        cur = tmp;
    }
    free(dq);
}