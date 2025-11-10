#include <stdio.h>

#define MAX 10

int graph[MAX][MAX];
int visited[MAX];
int n;

void dfs(int v) {
  visited[v] = 1;
  for (int i = 0; i < n; i++) {
    if (graph[v][i] && !visited[i])
      dfs(i);
  }
}

void check(int fn) {
  for (int i = 0; i < n; i++)
    visited[i] = 0;

  int start = (fn == 0) ? 1 : 0;
  dfs(start);

  int disconnected = 0;
  for (int i = 0; i < n; i++) {
    if (i == fn)
      continue;
    if (!visited[i]) {
      printf("Node %d is disconnected \n", i);
      disconnected = 1;
    }
  }
  if (!disconnected)
    printf("all devices are conncted except node %d\n", fn);
}

int main() {
  printf("nodes: ");
  scanf("%d", &n);

  printf("matrix:\n");
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      scanf("%d", &graph[i][j]);

  int fn;
  printf("Enter the node to fail: ");
  scanf("%d", &fn);

  for (int i = 0; i < n; i++) {
    graph[fn][i] = 0;
    graph[i][fn] = 0;
  }

  check(fn);

  return 0;
}
