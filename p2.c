#include <stdio.h>

#define MAX 100

typedef struct {
  int data[MAX];
  int top;
} Stack;

void init(Stack *s) { s->top = -1; }

int isEmpty(Stack *s) { return s->top == -1; }

int isFull(Stack *s) { return s->top == MAX - 1; }

void push(Stack *s, int value) {
  if (isFull(s)) {
    printf("Stack overflow!\n");
    return;
  }
  s->data[++(s->top)] = value;
}

int pop(Stack *s) {
  if (isEmpty(s)) {
    printf("Stack underflow!\n");
    return -1;
  }
  return s->data[(s->top)--];
}

int peek(Stack *s) {
  if (isEmpty(s))
    return -1;
  return s->data[s->top];
}

typedef struct {
  Stack s1, s2;
} Queue;

void initQueue(Queue *q) {
  init(&q->s1);
  init(&q->s2);
}

void enqueue(Queue *q, int value) { push(&q->s1, value); }

int dequeue(Queue *q) {
  int val;
  if (isEmpty(&q->s1) && isEmpty(&q->s2)) {
    printf("Queue is empty!\n");
    return -1;
  }

  if (isEmpty(&q->s2)) {
    while (!isEmpty(&q->s1)) {
      push(&q->s2, pop(&q->s1));
    }
  }

  val = pop(&q->s2);
  return val;
}

void display(Queue *q) {
  if (isEmpty(&q->s1) && isEmpty(&q->s2)) {
    printf("Queue is empty.\n");
    return;
  }

  printf("Queue: ");

  for (int i = q->s2.top; i >= 0; i--)
    printf("%d ", q->s2.data[i]);

  for (int i = 0; i <= q->s1.top; i++)
    printf("%d ", q->s1.data[i]);

  printf("\n");
}

int main() {
  Queue q;
  initQueue(&q);
  int op, value;

  printf("\n1. Enqueue\n");
  printf("2. Dequeue\n");
  printf("3. Display\n");
  printf("4. Exit\n");
  while (1) {
    printf(">> ");
    scanf("%d", &op);

    switch (op) {
    case 1:
      printf("Enter value: ");
      scanf("%d", &value);
      enqueue(&q, value);
      break;

    case 2:
      printf("DEQUEUE: %d\n", dequeue(&q));
      break;

    case 3:
      display(&q);
      break;

    case 4:
      printf("Exiting...\n");
      break;
    default:
      printf("Invalid\n");
    }
  }

  return 0;
}
