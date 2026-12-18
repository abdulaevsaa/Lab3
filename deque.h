#pragma once

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *front;
    Node *rear;
    int size;
} Deque;

Deque *create_deque(void);
void push_back(Deque *dq, int val);
void free_deque(Deque *dq);
