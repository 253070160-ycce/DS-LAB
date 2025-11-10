#include <stdio.h>
#include <stdlib.h>

#define MAX 50

int adj[MAX][MAX], visited[MAX], stackFlag[MAX], n;

int hasCycleDirected(int v) {
  visited[v] = 1;
  stackFlag[v] = 1;

  for (int i = 0; i < n; i++) {
    if (adj[v][i]) {
      if (!visited[i] && hasCycleDirected(i))
        return 1;
      else if (stackFlag[i])
        return 1;
    }
  }

  stackFlag[v] = 0;
  return 0;
}

int hasCycleUndirected(int v, int parent) {
  visited[v] = 1;
  for (int i = 0; i < n; i++) {
    if (adj[v][i]) {
      if (!visited[i]) {
        if (hasCycleUndirected(i, v))
          return 1;
      } else if (i != parent)
        return 1;
    }
  }
  return 0;
}

void inputFromFile() {
  FILE *fp = fopen("graph.txt", "r");
  if (!fp) {
    printf("graph.txt not found.\n");
    return;
  }
  fscanf(fp, "%d", &n);
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      fscanf(fp, "%d", &adj[i][j]);
  fclose(fp);
  printf("Graph loaded from file.\n");
}

void inputAdjList() {
  printf("Enter number of vertices: ");
  scanf("%d", &n);
  for (int i = 0; i < n; i++) {
    int k;
    printf("Enter number of neighbors for %d: ", i);
    scanf("%d", &k);
    for (int j = 0; j < k; j++) {
      int v;
      scanf("%d", &v);
      adj[i][v] = 1;
    }
  }
}

void inputAdjMatrix() {
  printf("Enter number of vertices: ");
  scanf("%d", &n);
  printf("Enter adjacency matrix:\n");
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      scanf("%d", &adj[i][j]);
}

void reset() {
  for (int i = 0; i < n; i++) {
    visited[i] = 0;
    stackFlag[i] = 0;
  }
}

int main() {
  int choice, type;

  while (1) {
    printf("\n1.From file\n2.From adjacency list\n3.From adjacency "
           "matrix\n4.Exit\nChoice: ");
    scanf("%d", &choice);
    if (choice == 4)
      break;

    // clear adjacency matrix
    for (int i = 0; i < MAX; i++)
      for (int j = 0; j < MAX; j++)
        adj[i][j] = 0;

    switch (choice) {
    case 1:
      inputFromFile();
      break;
    case 2:
      inputAdjList();
      break;
    case 3:
      inputAdjMatrix();
      break;
    default:
      continue;
    }

    printf("1.Directed  2.Undirected : ");
    scanf("%d", &type);

    reset();
    int found = 0;
    if (type == 1) {
      for (int i = 0; i < n; i++)
        if (!visited[i] && hasCycleDirected(i)) {
          found = 1;
          break;
        }
    } else {
      for (int i = 0; i < n; i++)
        if (!visited[i] && hasCycleUndirected(i, -1)) {
          found = 1;
          break;
        }
    }

    if (found)
      printf("Cycle detected!\n");
    else
      printf("No cycle.\n");
  }
  return 0;
}
