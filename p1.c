#include <stdio.h>
#include <string.h>

#define MAX_TEXT 128
#define MAX_STACK 100

typedef struct {
  char data[MAX_STACK][MAX_TEXT];
  int top;
} Stack;

void push(Stack *s, const char *str) {
  if (s->top < MAX_STACK - 1) {
    strcpy(s->data[++(s->top)], str);
  } else {
    printf("Stack overflow!\n");
  }
}

char *pop(Stack *s) {
  if (s->top >= 0) {
    return s->data[(s->top)--];
  } else {
    printf("Stack underflow!\n");
    return NULL;
  }
}

char *peek(Stack *s) {
  if (s->top >= 0)
    return s->data[s->top];
  return NULL;
}

int main() {
  Stack undoStack, redoStack;
  char text[MAX_TEXT] = "";
  int op;
  char input[MAX_TEXT];

  undoStack.top = -1;
  redoStack.top = -1;

  printf("1. insert\n");
  printf("2. undo\n");
  printf("3. redo\n");
  printf("4. show\n");
  printf("5. exit\n\n");

  while (1) {
    printf(">> ");
    scanf("%d", &op);

    if (op == 1) {
      getchar();
      printf("Text: ");
      fgets(input, MAX_TEXT, stdin);
      input[strcspn(input, "\n")] = '\0';

      push(&undoStack, text);

      redoStack.top = -1;

      strcat(text, input);
    } else if (op == 2) {
      if (undoStack.top >= 0) {
        push(&redoStack, text);
        strcpy(text, pop(&undoStack));
      } else {
        printf("undo stack empty\n");
      }
    } else if (op == 3) {
      if (redoStack.top >= 0) {
        push(&undoStack, text);
        strcpy(text, pop(&redoStack));
      } else {
        printf("redo stack empty\n");
      }
    } else if (op == 4) {
      printf("Text: \"%s\"\n", text);
    } else if (op == 5) {
      break;
    } else {
      printf("Invalid\n");
    }
  }

  return 0;
}
