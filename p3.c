#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
  int billNo;
  char customer[50];
  float amount;
  struct Node *next;
} Node;

Node *head = NULL;

Node *createNode(int billNo, char *customer, float amount) {
  Node *newNode = (Node *)malloc(sizeof(Node));
  newNode->billNo = billNo;
  strcpy(newNode->customer, customer);
  newNode->amount = amount;
  newNode->next = NULL;
  return newNode;
}

void addBill(int billNo, char *customer, float amount) {
  Node *newNode = createNode(billNo, customer, amount);
  if (head == NULL) {
    head = newNode;
  } else {
    Node *temp = head;
    while (temp->next != NULL)
      temp = temp->next;
    temp->next = newNode;
  }
}

void displayBills() {
  if (head == NULL) {
    printf("No sales records found.\n");
    return;
  }

  Node *temp = head;
  printf("[Bill No - Customer - Amount]\n");

  while (temp != NULL) {
    printf("[%d - %s - %f]\n", temp->billNo, temp->customer, temp->amount);
    temp = temp->next;
  }
}

void totalSales() {
  float total = 0;
  Node *temp = head;
  if (temp == NULL) {
    printf("No sales available.\n");
    return;
  }

  while (temp != NULL) {
    total += temp->amount;
    temp = temp->next;
  }

  printf("Total sales: %fRs.\n", total);
}

void maxMinBill() {
  if (head == NULL) {
    printf("No sales data.\n");
    return;
  }

  Node *temp = head;
  float max = temp->amount, min = temp->amount;
  int maxBill = temp->billNo, minBill = temp->billNo;
  char maxCust[50], minCust[50];
  strcpy(maxCust, temp->customer);
  strcpy(minCust, temp->customer);

  while (temp != NULL) {
    if (temp->amount > max) {
      max = temp->amount;
      maxBill = temp->billNo;
      strcpy(maxCust, temp->customer);
    }
    if (temp->amount < min) {
      min = temp->amount;
      minBill = temp->billNo;
      strcpy(minCust, temp->customer);
    }
    temp = temp->next;
  }

  printf("\nMaximum Bill:\n");
  printf("Bill No: %d, Customer: %s, Amount: ₹%.2f\n", maxBill, maxCust, max);

  printf("Minimum Bill:\n");
  printf("Bill No: %d, Customer: %s, Amount: ₹%.2f\n", minBill, minCust, min);
}

int main() {
  int choice, billNo;
  char name[50];
  float amount;

  printf("\n1. Add");
  printf("\n2. Display");
  printf("\n3. Total Sales");
  printf("\n4. Max & Min Bill");
  printf("\n5. Exit");
  while (1) {
    printf("\n>> ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      printf("Bill No: ");
      scanf("%d", &billNo);
      printf("Customer Name: ");
      scanf(" %s", name);
      printf("Bill Amount: ");
      scanf("%f", &amount);
      addBill(billNo, name, amount);
      break;

    case 2:
      displayBills();
      break;

    case 3:
      totalSales();
      break;

    case 4:
      maxMinBill();
      break;

    case 5:
      break;
    default:
      printf("Invalid\n");
    }
  }

  return 0;
}
