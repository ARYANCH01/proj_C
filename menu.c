#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50   
struct Order {
    int orderID;
    char customerName[50];
    char foodItem[50];
    float amount;
};

struct Queue {
    struct Order orders[MAX];
    int front, rear;
    int count; 
} q;


void initializeQueue();
int isFull();
int isEmpty();
void addOrder();
void serveOrder();
void displayOrders();
void peekOrder();
void saveOrdersToFile();
void loadOrdersFromFile();


void initializeQueue() {
    q.front = 0;
    q.rear = -1;
    q.count = 0;
}


int isFull() {
    return q.rear == MAX - 1;
}


int isEmpty() {
    return q.front > q.rear;
}


void addOrder() {
    if (isFull()) {
        printf("\n Cannot add order — Queue is full!\n");
        return;
    }

    struct Order newOrder;
    q.count++;
    newOrder.orderID = q.count;

    getchar(); 
    printf("\nEnter Customer Name: ");
    fgets(newOrder.customerName, 50, stdin);
    newOrder.customerName[strcspn(newOrder.customerName, "\n")] = 0;

    printf("Enter Food Item: ");
    fgets(newOrder.foodItem, 50, stdin);
    newOrder.foodItem[strcspn(newOrder.foodItem, "\n")] = 0;

    printf("Enter Amount (Rs): ");
    scanf("%f", &newOrder.amount);

    q.rear++;
    q.orders[q.rear] = newOrder;

    saveOrdersToFile();

    printf("\n Order Added Successfully! Order ID: %d\n", newOrder.orderID);
}


void serveOrder() {
    if (isEmpty()) {
        printf("\n No pending orders!\n");
        return;
    }

    struct Order servedOrder = q.orders[q.front];
    printf("\n Serving Order ID: %d | %s | %s | ₹%.2f\n",
           servedOrder.orderID, servedOrder.customerName, servedOrder.foodItem, servedOrder.amount);

    q.front++;
    saveOrdersToFile();
}


void displayOrders() {
    if (isEmpty()) {
        printf("\n No pending orders!\n");
        return;
    }

    printf("\n📋 Pending Orders:\n");
    printf("--------------------------------------------------\n");
    for (int i = q.front; i <= q.rear; i++) {
        printf("Order ID: %d | Name: %s | Item: %s | ₹%.2f\n",
               q.orders[i].orderID, q.orders[i].customerName, q.orders[i].foodItem, q.orders[i].amount);
    }
    printf("--------------------------------------------------\n");
}


void peekOrder() {
    if (isEmpty()) {
        printf("\n No current order to serve.\n");
        return;
    }

    struct Order curr = q.orders[q.front];
    printf("\n Current Order: ID: %d | %s | %s | ₹%.2f\n",
           curr.orderID, curr.customerName, curr.foodItem, curr.amount);
}


void saveOrdersToFile() {
    FILE *fp = fopen("orders.txt", "w");
    if (fp == NULL) {
        printf("\n Error saving to file!\n");
        return;
    }

    for (int i = q.front; i <= q.rear; i++) {
        fprintf(fp, "%d,%s,%s,%.2f\n",
                q.orders[i].orderID, q.orders[i].customerName,
                q.orders[i].foodItem, q.orders[i].amount);
    }

    fclose(fp);
}


void loadOrdersFromFile() {
    FILE *fp = fopen("orders.txt", "r");
    if (fp == NULL) return;  

    initializeQueue();

    struct Order temp;
    while (fscanf(fp, "%d,%49[^,],%49[^,],%f\n",
                  &temp.orderID, temp.customerName, temp.foodItem, &temp.amount) == 4) {
        q.rear++;
        q.orders[q.rear] = temp;
        q.count = temp.orderID;
    }

    fclose(fp);
}

int main() {
    int choice;

    initializeQueue();
    loadOrdersFromFile();

    do {
        printf("\n===== 🍔 Restaurant Order Management System =====");
        printf("\n1. Add New Order");
        printf("\n2. Serve Order");
        printf("\n3. Display Pending Orders");
        printf("\n4. Peek Current Order");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addOrder();
                break;
            case 2:
                serveOrder();
                break;
            case 3:
                displayOrders();
                break;
            case 4:
                peekOrder();
                break;
            case 5:
                printf("\n Saving and exiting... Goodbye!\n");
                saveOrdersToFile();
                break;
            default:
                printf("\n Invalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
