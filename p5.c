#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 10

typedef struct Node {
  int k;
  char n[20];
  struct Node *nx;
} Node;

Node *h[SIZE];

int f(int k) { return k % SIZE; }

Node *c(int k, char *n) {
  Node *t = malloc(sizeof(Node));
  t->k = k;
  strcpy(t->n, n);
  t->nx = NULL;
  return t;
}

void ins(int k, char *n) {
  int i = f(k);
  Node *t = c(k, n);
  if (!h[i])
    h[i] = t;
  else {
    Node *p = h[i];
    while (p->nx)
      p = p->nx;
    p->nx = t;
  }
}

void sch(int k) {
  int i = f(k);
  Node *p = h[i];
  while (p) {
    if (p->k == k) {
      printf("%d %s\n", p->k, p->n);
      return;
    }
    p = p->nx;
  }
  printf("Not found\n");
}

void dis() {
  for (int i = 0; i < SIZE; i++) {
    Node *p = h[i];
    if (p) {
      printf("%d:", i);
      while (p) {
        printf(" (%d,%s)", p->k, p->n);
        p = p->nx;
      }
      printf("\n");
    }
  }
}

int main() {
  int ch, k;
  char n[20];
  while (1) {
    printf("1.Insert 2.Search 3.Display 4.Exit\n>> ");
    scanf("%d", &ch);
    if (ch == 1) {
      printf("Key,Name: ");
      scanf("%d%s", &k, n);
      ins(k, n);
    } else if (ch == 2) {
      printf("Key: ");
      scanf("%d", &k);
      sch(k);
    } else if (ch == 3)
      dis();
    else
      break;
  }
}
