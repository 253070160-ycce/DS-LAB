#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 26

typedef struct Trie {
  struct Trie *child[SIZE];
  int end;
} Trie;

Trie *createNode() {
  Trie *node = malloc(sizeof(Trie));
  node->end = 0;
  for (int i = 0; i < SIZE; i++)
    node->child[i] = NULL;
  return node;
}

void insert(Trie *root, char *word) {
  Trie *temp = root;
  for (int i = 0; word[i]; i++) {
    char ch = tolower(word[i]);
    if (ch < 'a' || ch > 'z')
      continue;
    int idx = ch - 'a';
    if (!temp->child[idx])
      temp->child[idx] = createNode();
    temp = temp->child[idx];
  }
  temp->end = 1;
}

int search(Trie *root, char *word) {
  Trie *temp = root;
  for (int i = 0; word[i]; i++) {
    char ch = tolower(word[i]);
    if (ch < 'a' || ch > 'z')
      continue;
    int idx = ch - 'a';
    if (!temp->child[idx])
      return 0;
    temp = temp->child[idx];
  }
  return temp && temp->end;
}

void fromFIle(Trie *root) {
  FILE *fp = fopen("keys.txt", "r");
  if (!fp) {
    printf("keys.txt not found.\n");
    return;
  }
  char word[50];
  while (fscanf(fp, "%s", word) != EOF)
    insert(root, word);
  fclose(fp);

  printf("Enter word to search (from file): ");
  scanf("%s", word);
  if (search(root, word))
    printf("Found in file keys.\n");
  else
    printf("Not found in file keys.\n");
}

void fromArr(Trie *root) {
  char *keys[] = {"and",    "bat",      "ball",      "book",  "cot",
                  "cotton", "internet", "interview", "joy",   "job",
                  "king",   "lion",     "man",       "mango", "manage"};
  int n = sizeof(keys) / sizeof(keys[0]);
  for (int i = 0; i < n; i++)
    insert(root, keys[i]);

  char word[50];
  printf("Enter word to search (from array): ");
  scanf("%s", word);
  if (search(root, word))
    printf("Found in array keys.\n");
  else
    printf("Not found in array keys.\n");
}

void fromBoth(Trie *root) {
  char *keys[] = {"and",    "bat",      "ball",      "book",  "cot",
                  "cotton", "internet", "interview", "joy",   "job",
                  "king",   "lion",     "man",       "mango", "manage"};
  int n = sizeof(keys) / sizeof(keys[0]);
  for (int i = 0; i < n; i++)
    insert(root, keys[i]);

  FILE *fp = fopen("keys.txt", "r");
  if (!fp) {
    printf("keys.txt not found.\n");
    return;
  }
  char word[50];
  printf("\nSearching keys from file inside Trie built from array:\n");
  while (fscanf(fp, "%s", word) != EOF)
    if (search(root, word))
      printf("%s -> Found\n", word);
    else
      printf("%s -> Not Found\n", word);
  fclose(fp);
}

int main() {
  Trie *root = createNode();
  int choice;
  while (1) {
    printf("\n1.Read from file & search\n2.Read from array & search\n3.Read "
           "from array and check file keys\n4.Exit\nChoice: ");
    scanf("%d", &choice);
    root = createNode();
    switch (choice) {
    case 1:
      fromFIle(root);
      break;
    case 2:
      fromArr(root);
      break;
    case 3:
      fromBoth(root);
      break;
    case 4:
      exit(0);
    default:
      printf("Invalid.\n");
    }
  }
}
