#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* A single node in the linked list */
typedef struct Node {
    int value;
    struct Node *next;
} Node;

/* The queue: pointers to both ends plus a size counter */
typedef struct Queue {
    Node *front;
    Node *rear;
    size_t size;
} Queue;

/* Create an empty queue (heap-allocated). Returns NULL on failure. */
Queue *queue_create(void) {
    Queue *q = malloc(sizeof(Queue));
    if (q == NULL) 
      return NULL;
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

size_t queue_len(const Queue *q) {
    return q->size;
}

bool queue_is_empty(const Queue *q) {
    return q->size == 0;
}

/* Add a value at the rear. Returns false if memory allocation fails. */
bool queue_enqueue(Queue *q, int value) {
    Node *element = malloc(sizeof(Node));
    if (element == NULL) 
      return false;
    element->value = value;
    element->next = NULL;

    if (queue_is_empty(q)) {
        q->front = q->rear = element;
    } else {
        q->rear->next = element;
        q->rear = element;
    }
    q->size++;
    return true;
}

/* Remove the front value and store it in *out.
   Returns false if the queue is empty (C has no exceptions). */
bool queue_dequeue(Queue *q, int *out) {
    if (queue_is_empty(q)) 
      return false;

    Node *old_front = q->front;
    *out = old_front->value;
    q->front = old_front->next;
    if (q->front == NULL) {      /* queue just became empty */
        q->rear = NULL;
    }
    free(old_front);             /* no garbage collector: free it ourselves */
    q->size--;
    return true;
}

/*  */
bool queue_peek(const Queue *q, int *out) {
    if (queue_is_empty(q)) 
      return false;
    *out = q->front->value;
    return true;
}

/* Printing out the queue*/
void queue_print(const Queue *q) {
    printf("Queue([");
    for (Node *cur = q->front; cur != NULL; cur = cur->next) {
        printf("%d", cur->value);
        if (cur->next != NULL) printf(", ");
    }
    printf("])\n");
}

/* Freeing every node, then the queue itself. */
void queue_destroy(Queue *q) {
    Node *cur = q->front;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    free(q);
}

int main(void) {
    Queue *q = queue_create();
    int value;

    queue_enqueue(q, 10);
    queue_enqueue(q, 20);
    queue_enqueue(q, 30);
    queue_print(q);                          /* Queue([10, 20, 30]) */
    printf("Length: %zu\n", queue_len(q));   /* 3 */

    if (queue_peek(q, &value))
        printf("Peek: %d\n", value);         /* 10 */

    if (queue_dequeue(q, &value))
        printf("Dequeued: %d\n", value);     /* 10 */
    queue_print(q);                          /* Queue([20, 30]) */

    /* Drain the queue, then try to dequeue from an empty one */
    while (queue_dequeue(q, &value))
        printf("Dequeued: %d\n", value);

    if (!queue_dequeue(q, &value))
        printf("Queue is empty\n");

    queue_destroy(q);
    return 0;
}