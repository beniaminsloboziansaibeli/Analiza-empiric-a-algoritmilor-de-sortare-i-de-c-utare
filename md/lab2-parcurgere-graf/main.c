#include <stdio.h>

#define MAX 100


typedef struct {
    int data[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isStackEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, int value) {
    if (s->top < MAX - 1) {
        s->data[++s->top] = value;
    }
}

int pop(Stack *s) {
    if (isStackEmpty(s)) {
        return -1;
    }
    return s->data[s->top--];
}


typedef struct {
    int data[MAX];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isQueueEmpty(Queue *q) {
    return q->front > q->rear;
}

void enqueue(Queue *q, int value) {
    if (q->rear < MAX - 1) {
        q->data[++q->rear] = value;
    }
}

int dequeue(Queue *q) {
    if (isQueueEmpty(q)) {
        return -1;
    }
    return q->data[q->front++];
}


void adancime(int graf[MAX][MAX], int n, int start) {
    int vizitat[MAX] = {0};
    Stack s;
    int i, nod;

    initStack(&s);
    push(&s, start);
    vizitat[start] = 1;

    printf("\nParcurgerea in adancime: ");

    while (!isStackEmpty(&s)) {
        nod = pop(&s);
        printf("%d ", nod);

        for (i = n - 1; i >= 0; i--) {
            if (graf[nod][i] == 1 && !vizitat[i]) {
                vizitat[i] = 1;
                push(&s, i);
            }
        }
    }

    printf("\n");
}


void largime(int graf[MAX][MAX], int n, int start) {
    int vizitat[MAX] = {0};
    Queue q;
    int i, nod;

    initQueue(&q);
    enqueue(&q, start);
    vizitat[start] = 1;

    printf("Parcurgerea in latime: ");

    while (!isQueueEmpty(&q)) {
        nod = dequeue(&q);
        printf("%d ", nod);

        for (i = 0; i < n; i++) {
            if (graf[nod][i] == 1 && !vizitat[i]) {
                vizitat[i] = 1;
                enqueue(&q, i);
            }
        }
    }

    printf("\n");
}


int main() {
    int graf[MAX][MAX] = {0};
    int n, m;
    int i, x, y, start;

    printf("Introduceti numarul de varfuri: ");
    scanf("%d", &n);

    printf("Introduceti numarul de muchii: ");
    scanf("%d", &m);

    printf("Introduceti muchiile grafului neorientat (x y):\n");
    for (i = 0; i < m; i++) {
        scanf("%d %d", &x, &y);
        graf[x][y] = 1;
        graf[y][x] = 1;
    }

    printf("Introduceti nodul de start: ");
    scanf("%d", &start);

    adancime(graf, n, start);
    largime(graf, n, start);

    return 0;
}
//gcc -o Lab2_MD Lab2_MD.c && ./Lab2_MD