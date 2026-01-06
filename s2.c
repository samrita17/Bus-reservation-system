#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_CITIES 5
#define MAX_SEATS 5

char cities[MAX_CITIES][20] = {"Chennai", "Bangalore", "Hyderabad", "Mumbai", "Delhi"};
int graph[MAX_CITIES][MAX_CITIES] = {
    {0, 350, 630, 0, 0},
    {350, 0, 570, 0, 0},
    {630, 570, 0, 700, 0},
    {0, 0, 700, 0, 1440},
    {0, 0, 0, 1440, 0}
};

int seats[MAX_CITIES][MAX_CITIES]; 

struct Waiting {
    char name[50];
    char source[20];
    char destination[20];
    struct Waiting *next;
};
struct Waiting *front = NULL, *rear = NULL;

void enqueue(char name[], char src[], char dest[]) {
    struct Waiting *newNode = malloc(sizeof(struct Waiting));
    strcpy(newNode->name, name);
    strcpy(newNode->source, src);
    strcpy(newNode->destination, dest);
    newNode->next = NULL;
    if (rear == NULL)
        front = rear = newNode;
    else {
        rear->next = newNode;
        rear = newNode;
    }
}

void dequeue(char *name, char *src, char *dest) {
    if (front == NULL) return;
    struct Waiting *temp = front;
    strcpy(name, temp->name);
    strcpy(src, temp->source);
    strcpy(dest, temp->destination);
    front = front->next;
    if (front == NULL) rear = NULL;
    free(temp);
}

int isWaitingEmpty() {
    return front == NULL;
}

void viewWaitingList() {
    if (front == NULL) {
        printf("\nNo passengers in waiting list.\n");
        return;
    }
    printf("\n--- Waiting List ---\n");
    struct Waiting *temp = front;
    int pos = 1;
    while (temp) {
        printf("%d. %s (%s -> %s)\n", pos++, temp->name, temp->source, temp->destination);
        temp = temp->next;
    }
}

struct Passenger {
    int PNR;
    char name[50];
    char source[20];
    char destination[20];
    struct Passenger *left, *right;
};
struct Passenger *root = NULL;
int PNR_COUNTER = 1000;

struct Passenger* createNode(char name[], char src[], char dest[]) {
    struct Passenger *newNode = malloc(sizeof(struct Passenger));
    newNode->PNR = ++PNR_COUNTER;
    strcpy(newNode->name, name);
    strcpy(newNode->source, src);
    strcpy(newNode->destination, dest);
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct Passenger* insert(struct Passenger *node, struct Passenger *newNode) {
    if (node == NULL) return newNode;
    if (newNode->PNR < node->PNR)
        node->left = insert(node->left, newNode);
    else
        node->right = insert(node->right, newNode);
    return node;
}

void inorder(struct Passenger *node) {
    if (node == NULL) return;
    inorder(node->left);
    printf("PNR: %d | Name: %-10s | From: %-10s | To: %-10s\n",
           node->PNR, node->name, node->source, node->destination);
    inorder(node->right);
}

struct Passenger* findMin(struct Passenger *node) {
    while (node && node->left != NULL)
        node = node->left;
    return node;
}

struct Passenger* deletePassenger(struct Passenger *root, int PNR) {
    if (root == NULL) return root;
    if (PNR < root->PNR)
        root->left = deletePassenger(root->left, PNR);
    else if (PNR > root->PNR)
        root->right = deletePassenger(root->right, PNR);
    else {
        if (root->left == NULL) {
            struct Passenger *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Passenger *temp = root->left;
            free(root);
            return temp;
        }
        struct Passenger *temp = findMin(root->right);
        root->PNR = temp->PNR;
        strcpy(root->name, temp->name);
        strcpy(root->source, temp->source);
        strcpy(root->destination, temp->destination);
        root->right = deletePassenger(root->right, temp->PNR);
    }
    return root;
}

void viewGraph() {
    printf("\n--- City Graph (Adjacency Matrix) ---\n");
    printf("%12s", "");
    for (int i = 0; i < MAX_CITIES; i++)
        printf("%12s", cities[i]);
    printf("\n");

    for (int i = 0; i < MAX_CITIES; i++) {
        printf("%12s", cities[i]);
        for (int j = 0; j < MAX_CITIES; j++) {
            if (graph[i][j] != 0)
                printf("%12d", graph[i][j]);
            else
                printf("%12s", "-");
        }
        printf("\n");
    }
}

int minDistance(int dist[], int sptSet[]) {
    int min = INT_MAX, min_index = -1;
    for (int v = 0; v < MAX_CITIES; v++)
        if (sptSet[v] == 0 && dist[v] <= min)
            min = dist[v], min_index = v;
    return min_index;
}

void printShortestPath(int parent[], int j) {
    if (parent[j] == -1)
        return;
    printShortestPath(parent, parent[j]);
    printf(" -> %s", cities[j]);
}

void dijkstra(int src, int dest) {
    int dist[MAX_CITIES];
    int sptSet[MAX_CITIES];
    int parent[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        dist[i] = INT_MAX;
        sptSet[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;
    for (int count = 0; count < MAX_CITIES - 1; count++) {
        int u = minDistance(dist, sptSet);
        sptSet[u] = 1;
        for (int v = 0; v < MAX_CITIES; v++)
            if (!sptSet[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                parent[v] = u;
                dist[v] = dist[u] + graph[u][v];
            }
    }
    printf("\nShortest route from %s to %s: %s", cities[src], cities[dest], cities[src]);
    printShortestPath(parent, dest);
    printf("\nTotal Distance: %d km\n", dist[dest]);
}

int getCityIndex(char city[]) {
    for (int i = 0; i < MAX_CITIES; i++)
        if (strcasecmp(cities[i], city) == 0)
            return i;
    return -1;
}

void bookTicket() {
    char name[50], src[20], dest[20];
    printf("Enter your name: ");
    scanf(" %[^\n]", name);
    printf("Enter source city: ");
    scanf("%s", src);
    printf("Enter destination city: ");
    scanf("%s", dest);

    int s = getCityIndex(src);
    int d = getCityIndex(dest);
    if (s == -1 || d == -1 || graph[s][d] == 0) {
        printf("Invalid route!\n");
        return;
    }

    if (seats[s][d] > 0) {
        struct Passenger *p = createNode(name, src, dest);
        root = insert(root, p);
        seats[s][d]--;
        seats[d][s]--;
        printf("\n Ticket booked! PNR: %d | Remaining seats: %d\n", p->PNR, seats[s][d]);
    } else {
        enqueue(name, src, dest);
        printf("\nNo seats available! Added to waiting list.\n");
    }
}

void cancelTicket() {
    int pnr;
    printf("Enter PNR to cancel: ");
    scanf("%d", &pnr);

    if (root == NULL) {
        printf("No bookings available!\n");
        return;
    }

    char promotedName[50], src[20], dest[20];
    struct Passenger *temp = root;
    while (temp && temp->PNR != pnr) {
        if (pnr < temp->PNR)
            temp = temp->left;
        else
            temp = temp->right;
    }
    if (temp == NULL) {
        printf("Invalid PNR!\n");
        return;
    }

    int s = getCityIndex(temp->source);
    int d = getCityIndex(temp->destination);
    root = deletePassenger(root, pnr);
    seats[s][d]++;
    seats[d][s]++;
    printf("\nTicket with PNR %d cancelled successfully!\n", pnr);

    if (!isWaitingEmpty()) {
        dequeue(promotedName, src, dest);
        struct Passenger *p = createNode(promotedName, src, dest);
        root = insert(root, p);
        seats[s][d]--;
        seats[d][s]--;
        printf("🎉 %s from waiting list promoted to confirmed booking! PNR: %d\n", promotedName, p->PNR);
    }
}

int main() {
    for (int i = 0; i < MAX_CITIES; i++)
        for (int j = 0; j < MAX_CITIES; j++)
            if (graph[i][j] != 0)
                seats[i][j] = MAX_SEATS;

    int choice;
    while (1) {
        printf("\n1. Show Cities\n");
        printf("2. Show Routes\n");
        printf("3. Book Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. View Passenger Records (BST)\n");
        printf("6. View Waiting List\n");
        printf("7. Find Shortest Route\n");
        printf("8. View City Graph (Adjacency Matrix)\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nAvailable Cities:\n");
                for (int i = 0; i < MAX_CITIES; i++)
                    printf("%d. %s\n", i + 1, cities[i]);
                break;
            case 2:
                printf("\nAvailable Routes:\n");
                for (int i = 0; i < MAX_CITIES; i++)
                    for (int j = i + 1; j < MAX_CITIES; j++)
                        if (graph[i][j] != 0)
                            printf("%s to %s | Distance: %dkm | Seats Left: %d\n",
                                   cities[i], cities[j], graph[i][j], seats[i][j]);
                break;
            case 3:
                bookTicket();
                break;
            case 4:
                cancelTicket();
                break;
            case 5:
                printf("\n--- Passenger Records (BST Inorder) ---\n");
                inorder(root);
                break;
            case 6:
                viewWaitingList();
                break;
            case 7: {
                char src[20], dest[20];
                printf("Enter source city: ");
                scanf("%s", src);
                printf("Enter destination city: ");
                scanf("%s", dest);
                int s = getCityIndex(src);
                int d = getCityIndex(dest);
                if (s == -1 || d == -1) printf("Invalid cities!\n");
                else dijkstra(s, d);
                break;
            }
            case 8:
                viewGraph();
                break;
            case 9:
                printf("Exiting system... Thank you!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
