#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Passenger {
    char name[50];
    int age;
    struct Passenger *next;
};

struct Route {
    int routeID;
    char routeName[50];
    int totalSeats;
    int bookedSeats;
    struct Passenger *waitingFront, *waitingRear;
    struct Route *left, *right;
};

struct Route* createRoute(int, char[], int);
struct Route* insertRoute(struct Route*, int, char[], int);
struct Route* searchRoute(struct Route*, int);
void displayRoutes(struct Route*);
void bookTicket(struct Route*);
void cancelTicket(struct Route*);
void showFullRoutes(struct Route*);
void showAvailableRoutes(struct Route*);
void totalReport(struct Route*, int*, int*, int*);
void clearWaitingList(struct Route*);
int countWaiting(struct Passenger*);
struct Passenger* createPassenger(char[], int);
void addToWaitingList(struct Route*, char[], int);
struct Passenger* popFromWaitingList(struct Route*);

struct Route* createRoute(int id, char name[], int seats) {
    struct Route* newNode = (struct Route*)malloc(sizeof(struct Route));
    newNode->routeID = id;
    strcpy(newNode->routeName, name);
    newNode->totalSeats = seats;
    newNode->bookedSeats = 0;
    newNode->waitingFront = newNode->waitingRear = NULL;
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct Route* insertRoute(struct Route* root, int id, char name[], int seats) {
    if (root == NULL)
        return createRoute(id, name, seats);
    if (id < root->routeID)
        root->left = insertRoute(root->left, id, name, seats);
    else if (id > root->routeID)
        root->right = insertRoute(root->right, id, name, seats);
    return root;
}

struct Route* searchRoute(struct Route* root, int id) {
    if (root == NULL || root->routeID == id)
        return root;
    if (id < root->routeID)
        return searchRoute(root->left, id);
    return searchRoute(root->right, id);
}

void displayRoutes(struct Route* root) {
    if (root != NULL) {
        displayRoutes(root->left);
        printf("%d. %-25s | Seats: %d | Booked: %d | Waiting: %d\n",
               root->routeID, root->routeName, root->totalSeats,
               root->bookedSeats, countWaiting(root->waitingFront));
        displayRoutes(root->right);
    }
}

struct Passenger* createPassenger(char name[], int age) {
    struct Passenger* newP = (struct Passenger*)malloc(sizeof(struct Passenger));
    strcpy(newP->name, name);
    newP->age = age;
    newP->next = NULL;
    return newP;
}

void addToWaitingList(struct Route* route, char name[], int age) {
    struct Passenger* newP = createPassenger(name, age);
    if (route->waitingRear == NULL)
        route->waitingFront = route->waitingRear = newP;
    else {
        route->waitingRear->next = newP;
        route->waitingRear = newP;
    }
}

struct Passenger* popFromWaitingList(struct Route* route) {
    if (route->waitingFront == NULL) return NULL;
    struct Passenger* temp = route->waitingFront;
    route->waitingFront = route->waitingFront->next;
    if (route->waitingFront == NULL)
        route->waitingRear = NULL;
    return temp;
}

int countWaiting(struct Passenger* front) {
    int count = 0;
    while (front) {
        count++;
        front = front->next;
    }
    return count;
}

void bookTicket(struct Route* root) {
    char name[50];
    int age, id;
    struct Route* route;

    printf("\n=== Available Routes ===\n");
    displayRoutes(root);
    printf("----------------------------\n");
    printf("Enter the Route ID you want to book: ");
    scanf("%d", &id);

    route = searchRoute(root, id);
    if (route == NULL) {
        printf("Invalid Route ID! Please try again.\n");
        return;
    }

    printf("\nBooking for: %s\n", route->routeName);
    printf("Available Seats: %d\n", route->totalSeats - route->bookedSeats);

    if (route->bookedSeats >= route->totalSeats)
        printf("No seats available! Waiting list count: %d\n", countWaiting(route->waitingFront));

    printf("Enter passenger name: ");
    scanf("%s", name);
    printf("Enter age: ");
    scanf("%d", &age);

    if (route->bookedSeats < route->totalSeats) {
        route->bookedSeats++;
        printf("Ticket confirmed for %s on %s!\n", name, route->routeName);
    } else {
        addToWaitingList(route, name, age);
        printf("Added to waiting list (Position: %d)\n", countWaiting(route->waitingFront));
    }
}

void cancelTicket(struct Route* route) {
    if (route->bookedSeats == 0) {
        printf("No bookings to cancel.\n");
        return;
    }

    route->bookedSeats--;
    printf("Ticket cancelled successfully.\n");

    if (route->waitingFront != NULL) {
        struct Passenger* next = popFromWaitingList(route);
        route->bookedSeats++;
        printf("pPassenger '%s' from waiting list got confirmed!\n", next->name);
        free(next);
    }
}

void showFullRoutes(struct Route* root) {
    if (root == NULL) return;
    showFullRoutes(root->left);
    if (root->bookedSeats == root->totalSeats)
        printf("FULL: %d | %s | Waiting: %d\n",
               root->routeID, root->routeName, countWaiting(root->waitingFront));
    showFullRoutes(root->right);
}

void showAvailableRoutes(struct Route* root) {
    if (root == NULL) return;
    showAvailableRoutes(root->left);
    if (root->bookedSeats < root->totalSeats)
        printf("AVAILABLE: %d | %s | Free Seats: %d\n",
               root->routeID, root->routeName,
               root->totalSeats - root->bookedSeats);
    showAvailableRoutes(root->right);
}
void totalReport(struct Route* root, int* total, int* booked, int* waiting) {
    if (root == NULL) return;
    *total += root->totalSeats;
    *booked += root->bookedSeats;
    *waiting += countWaiting(root->waitingFront);
    totalReport(root->left, total, booked, waiting);
    totalReport(root->right, total, booked, waiting);
}

void clearWaitingList(struct Route* route) {
    struct Passenger* temp;
    while (route->waitingFront != NULL) {
        temp = route->waitingFront;
        route->waitingFront = route->waitingFront->next;
        free(temp);
    }
    route->waitingRear = NULL;
    printf("Waiting list cleared for %s\n", route->routeName);
}

int main() {
    struct Route* root = NULL;
    struct Route* route;
    int choice, id;

    root = insertRoute(root, 101, "Chennai -> Bangalore", 3);
    root = insertRoute(root, 102, "Bangalore -> Hyderabad", 2);
    root = insertRoute(root, 103, "Hyderabad ->  Mumbai", 3);
    root = insertRoute(root, 104, "Mumbai ->  Delhi", 4);


    while (1) {
        printf("\n========== MENU ==========\n");
        printf("1. View All Routes\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. Show Fully Booked Routes\n");
        printf("5. Show Routes with Available Seats\n");
        printf("6. View Total Booking Report\n");
        printf("7. Clear Waiting List for Route\n");
        printf("8. Exit\n");
        printf("==========================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nAll Routes:\n");
                displayRoutes(root);
                break;

            case 2:
                bookTicket(root);
                break;

            case 3:
                printf("\nEnter Route ID to cancel from: ");
                scanf("%d", &id);
                route = searchRoute(root, id);
                if (route) cancelTicket(route);
                else printf(" Route not found.\n");
                break;

            case 4:
                printf("\nFULLY BOOKED ROUTES:\n");
                showFullRoutes(root);
                break;

            case 5:
                printf("\nAVAILABLE ROUTES:\n");
                showAvailableRoutes(root);
                break;

            case 6: {
                int total = 0, booked = 0, waiting = 0;
                totalReport(root, &total, &booked, &waiting);
                printf("\n=== BOOKING REPORT ===\n");
                printf("Total Seats: %d\n", total);
                printf("Booked Seats: %d\n", booked);
                printf("Available Seats: %d\n", total - booked);
                printf("Waiting List: %d\n", waiting);
                break;
            }

            case 7:
                printf("Enter Route ID to clear waiting list: ");
                scanf("%d", &id);
                route = searchRoute(root, id);
                if (route) clearWaitingList(route);
                else printf("Route not found.\n");
                break;

            case 8:
                printf("\nExiting Booking Portal...\n");
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
