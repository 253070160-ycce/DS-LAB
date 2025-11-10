#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Emp {
  int id;
  char name[30];
  float salary;
  struct Emp *left, *right;
} Emp;

Emp *createEmp(int id, char *name, float salary) {
  Emp *node = malloc(sizeof(Emp));
  node->id = id;
  strcpy(node->name, name);
  node->salary = salary;
  node->left = node->right = NULL;
  return node;
}

Emp *insertEmp(Emp *root, int id, char *name, float salary) {
  if (!root)
    return createEmp(id, name, salary);
  if (salary < root->salary)
    root->left = insertEmp(root->left, id, name, salary);
  else
    root->right = insertEmp(root->right, id, name, salary);
  return root;
}

void display(Emp *root) {
  if (!root)
    return;
  display(root->left);
  printf("%s (ID:%d) - %fRs\n", root->name, root->id, root->salary);
  display(root->right);
}

Emp *findMin(Emp *root) {
  while (root && root->left)
    root = root->left;
  return root;
}

Emp *findMax(Emp *root) {
  while (root && root->right)
    root = root->right;
  return root;
}

float totalExpenses(Emp *root) {
  if (!root)
    return 0;
  return root->salary + totalExpenses(root->left) + totalExpenses(root->right);
}

int main() {
  Emp *root = NULL;
  int choice, id;
  char name[30];
  float salary;

  printf("\n1.Add Employee\n2.Display by Salary\n3.Max & Min Salary\n4.Total "
         "Expenses\n5.Exit");
  while (1) {
    printf("\n>> ");
    scanf("%d", &choice);
    switch (choice) {
    case 1:
      printf("Enter ID, Name, Salary: ");
      scanf("%d %s %f", &id, name, &salary);
      root = insertEmp(root, id, name, salary);
      break;
    case 2:
      printf("\nEmployees:\n");
      display(root);
      break;
    case 3: {
      Emp *minEmp = findMin(root);
      Emp *maxEmp = findMax(root);
      if (minEmp && maxEmp) {
        printf("Lowest Salary: %s %fRs\n", minEmp->name, minEmp->salary);
        printf("Highest Salary: %s %fRs\n", maxEmp->name, maxEmp->salary);
      } else
        printf("No records.\n");
      break;
    }
    case 4:
      printf("Total Monthly Expense: %fRs\n", totalExpenses(root));
      break;
    case 5:
      exit(0);
    default:
      printf("Invalid choice.\n");
    }
  }
}
