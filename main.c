
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX 10

// ==========================================
// 1. VEHICLE MANAGEMENT USING LINKED LIST
// ==========================================

struct Vehicle {
    int id;
    char number[20];
    char type[20];
    struct Vehicle *next;
};

struct Vehicle *head = NULL;

void addVehicle() {
    struct Vehicle *newNode, *temp;

    newNode = (struct Vehicle *)malloc(sizeof(struct Vehicle));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter Vehicle ID: ");
    if (scanf("%d", &newNode->id) != 1) {
        printf("Invalid ID!\n");
        free(newNode);
        return;
    }

    temp = head;

    while (temp != NULL) {
        if (temp->id == newNode->id) {
            printf("Vehicle ID already exists!\n");
            free(newNode);
            return;
        }
        temp = temp->next;
    }

    printf("Enter Vehicle Number: ");
    scanf("%19s", newNode->number);

    printf("Enter Vehicle Type: ");
    scanf("%19s", newNode->type);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    printf("\nVehicle Added Successfully!\n");
}

void displayVehicles() {
    struct Vehicle *temp = head;

    if (temp == NULL) {
        printf("\nNo Vehicles Registered!\n");
        return;
    }

    printf("\n========== VEHICLE RECORDS ==========\n");

    while (temp != NULL) {
        printf("\nVehicle ID: %d", temp->id);
        printf("\nVehicle Number: %s", temp->number);
        printf("\nVehicle Type: %s\n", temp->type);

        temp = temp->next;
    }
}

void searchVehicle() {
    int id;
    struct Vehicle *temp = head;

    printf("Enter Vehicle ID to Search: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nVehicle Found!\n");
            printf("Number: %s\n", temp->number);
            printf("Type: %s\n", temp->type);
            return;
        }

        temp = temp->next;
    }

    printf("\nVehicle Not Found!\n");
}

void deleteVehicle() {
    int id;
    struct Vehicle *temp = head;
    struct Vehicle *prev = NULL;

    printf("Enter Vehicle ID to Delete: ");
    scanf("%d", &id);

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Vehicle Not Found!\n");
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);

    printf("Vehicle Deleted Successfully!\n");
}

// ==========================================
// 2. TRAFFIC SIGNAL USING QUEUE
// ==========================================

int signalQueue[MAX];
int front = -1;
int rear = -1;

void addToSignal() {
    int id;

    if (rear == MAX - 1) {
        printf("Traffic Signal Queue is Full!\n");
        return;
    }

    printf("Enter Vehicle ID: ");
    scanf("%d", &id);

    if (front == -1) {
        front = 0;
    }

    signalQueue[++rear] = id;

    printf("Vehicle Added to Signal Queue!\n");
}

void processSignal() {
    if (front == -1 || front > rear) {
        printf("No Vehicles Waiting at Signal!\n");
        front = rear = -1;
        return;
    }

    printf("Vehicle %d Passed the Traffic Signal!\n",
           signalQueue[front]);

    front++;

    if (front > rear) {
        front = rear = -1;
    }
}

void displaySignalQueue() {
    int i;

    if (front == -1) {
        printf("Traffic Signal Queue is Empty!\n");
        return;
    }

    printf("\nVehicles Waiting at Signal:\n");

    for (i = front; i <= rear; i++) {
        printf("Vehicle ID: %d\n", signalQueue[i]);
    }
}

// ==========================================
// 3. EMERGENCY VEHICLE USING PRIORITY QUEUE
// ==========================================

struct Emergency {
    int id;
    int priority;
};

struct Emergency emergency[MAX];
int emergencyCount = 0;

void addEmergency() {
    int i;

    if (emergencyCount >= MAX) {
        printf("Emergency Queue is Full!\n");
        return;
    }

    printf("Enter Emergency Vehicle ID: ");
    scanf("%d", &emergency[emergencyCount].id);

    printf("Enter Priority (1 = Highest): ");
    scanf("%d", &emergency[emergencyCount].priority);

    if (emergency[emergencyCount].priority < 1) {
        printf("Invalid Priority!\n");
        return;
    }

    i = emergencyCount;
    emergencyCount++;

    while (i > 0 &&
           emergency[(i - 1) / 2].priority >
           emergency[i].priority) {

        struct Emergency temp = emergency[i];

        emergency[i] = emergency[(i - 1) / 2];
        emergency[(i - 1) / 2] = temp;

        i = (i - 1) / 2;
    }

    printf("Emergency Vehicle Added Successfully!\n");
}

void processEmergency() {
    int i = 0;
    int smallest, left, right;

    if (emergencyCount == 0) {
        printf("No Emergency Vehicles Waiting!\n");
        return;
    }

    printf("\nEmergency Vehicle %d Gets First Priority!\n",
           emergency[0].id);

    emergency[0] = emergency[--emergencyCount];

    while (1) {
        smallest = i;
        left = 2 * i + 1;
        right = 2 * i + 2;

        if (left < emergencyCount &&
            emergency[left].priority <
            emergency[smallest].priority) {
            smallest = left;
        }

        if (right < emergencyCount &&
            emergency[right].priority <
            emergency[smallest].priority) {
            smallest = right;
        }

        if (smallest == i) {
            break;
        }

        struct Emergency temp = emergency[i];

        emergency[i] = emergency[smallest];
        emergency[smallest] = temp;

        i = smallest;
    }
}

// ==========================================
// 4. VEHICLE SEARCH USING BINARY SEARCH TREE
// ==========================================

struct Tree {
    int id;
    struct Tree *left;
    struct Tree *right;
};

struct Tree *root = NULL;

struct Tree* insertBST(struct Tree *node, int id) {
    if (node == NULL) {
        struct Tree *newNode =
            (struct Tree *)malloc(sizeof(struct Tree));

        if (newNode == NULL) {
            printf("Memory allocation failed!\n");
            return NULL;
        }

        newNode->id = id;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (id < node->id) {
        node->left = insertBST(node->left, id);
    } else if (id > node->id) {
        node->right = insertBST(node->right, id);
    }

    return node;
}

struct Tree* searchBST(struct Tree *node, int id) {
    if (node == NULL || node->id == id) {
        return node;
    }

    if (id < node->id) {
        return searchBST(node->left, id);
    }

    return searchBST(node->right, id);
}

void addToBST() {
    int id;

    printf("Enter Vehicle ID: ");
    scanf("%d", &id);

    if (searchBST(root, id) != NULL) {
        printf("Vehicle ID Already Exists in BST!\n");
        return;
    }

    root = insertBST(root, id);

    printf("Vehicle ID Inserted into BST!\n");
}

void searchBSTMenu() {
    int id;

    printf("Enter Vehicle ID to Search: ");
    scanf("%d", &id);

    if (searchBST(root, id) != NULL) {
        printf("Vehicle ID Found in BST!\n");
    } else {
        printf("Vehicle ID Not Found in BST!\n");
    }
}

void displayBST(struct Tree *node) {
    if (node != NULL) {
        displayBST(node->left);
        printf("%d ", node->id);
        displayBST(node->right);
    }
}

// ==========================================
// 5. ROAD NETWORK USING GRAPH
// ==========================================

int graph[MAX][MAX] = {0};
int vertices = 0;

void addRoad() {
    int a, b, distance;

    printf("Enter First Junction (0-9): ");
    scanf("%d", &a);

    printf("Enter Second Junction (0-9): ");
    scanf("%d", &b);

    printf("Enter Road Distance: ");
    scanf("%d", &distance);

    if (a < 0 || b < 0 || a >= MAX ||
        b >= MAX || a == b || distance <= 0) {
        printf("Invalid Road Details!\n");
        return;
    }

    graph[a][b] = distance;
    graph[b][a] = distance;

    if (vertices <= a) {
        vertices = a + 1;
    }

    if (vertices <= b) {
        vertices = b + 1;
    }

    printf("Road Added Successfully!\n");
}

void displayRoads() {
    int i, j;

    if (vertices == 0) {
        printf("No Roads Available!\n");
        return;
    }

    printf("\n========== ROAD NETWORK ==========\n");

    for (i = 0; i < vertices; i++) {
        for (j = 0; j < vertices; j++) {
            printf("%4d", graph[i][j]);
        }

        printf("\n");
    }
}

// ==========================================
// 6. SHORTEST ROUTE USING DIJKSTRA
// ==========================================

void shortestRoute() {
    int dist[MAX];
    int visited[MAX] = {0};

    int source, destination;
    int i, j, min, u;

    if (vertices == 0) {
        printf("Please Add Roads First!\n");
        return;
    }

    printf("Enter Source Junction: ");
    scanf("%d", &source);

    printf("Enter Destination Junction: ");
    scanf("%d", &destination);

    if (source < 0 || destination < 0 ||
        source >= vertices || destination >= vertices) {
        printf("Invalid Junction!\n");
        return;
    }

    for (i = 0; i < vertices; i++) {
        dist[i] = INT_MAX;
    }

    dist[source] = 0;

    for (i = 0; i < vertices; i++) {
        min = INT_MAX;
        u = -1;

        for (j = 0; j < vertices; j++) {
            if (!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }
        }

        if (u == -1) {
            break;
        }

        visited[u] = 1;

        for (j = 0; j < vertices; j++) {
            if (graph[u][j] > 0 &&
                !visited[j] &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][j] < dist[j]) {

                dist[j] = dist[u] + graph[u][j];
            }
        }
    }

    if (dist[destination] == INT_MAX) {
        printf("No Route Available!\n");
    } else {
        printf("Shortest Distance: %d\n",
               dist[destination]);
    }
}

// ==========================================
// 7. MAIN MENU
// ==========================================

int main() {
    int choice;
    int ch;

    do {
        printf("\n\n");
        printf("============================================\n");
        printf("       SMART TRAFFIC MANAGEMENT SYSTEM\n");
        printf("============================================\n");

        printf("\n--- VEHICLE MANAGEMENT ---\n");
        printf("1. Add Vehicle\n");
        printf("2. Display Vehicles\n");
        printf("3. Search Vehicle\n");
        printf("4. Delete Vehicle\n");

        printf("\n--- TRAFFIC SIGNAL MANAGEMENT ---\n");
        printf("5. Add Vehicle to Signal Queue\n");
        printf("6. Process Traffic Signal\n");
        printf("7. Display Signal Queue\n");

        printf("\n--- EMERGENCY MANAGEMENT ---\n");
        printf("8. Add Emergency Vehicle\n");
        printf("9. Process Emergency Vehicle\n");

        printf("\n--- BINARY SEARCH TREE ---\n");
        printf("10. Insert Vehicle ID into BST\n");
        printf("11. Search Vehicle using BST\n");
        printf("12. Display BST IDs\n");

        printf("\n--- ROAD NETWORK ---\n");
        printf("13. Add Road\n");
        printf("14. Display Road Network\n");
        printf("15. Find Shortest Route\n");

        printf("\n16. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid Input! Please Enter a Number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            continue;
        }

        switch (choice) {

            case 1:
                addVehicle();
                break;

            case 2:
                displayVehicles();
                break;

            case 3:
                searchVehicle();
                break;

            case 4:
                deleteVehicle();
                break;

            case 5:
                addToSignal();
                break;

            case 6:
                processSignal();
                break;

            case 7:
                displaySignalQueue();
                break;

            case 8:
                addEmergency();
                break;

            case 9:
                processEmergency();
                break;

            case 10:
                addToBST();
                break;

            case 11:
                searchBSTMenu();
                break;

            case 12:
                printf("BST IDs in Ascending Order: ");
                displayBST(root);
                printf("\n");
                break;

            case 13:
                addRoad();
                break;

            case 14:
                displayRoads();
                break;

            case 15:
                shortestRoute();
                break;

            case 16:
                printf("\nThank You for Using Smart Traffic Management System!\n");
                break;

            default:
                printf("\nInvalid Choice! Please Try Again.\n");
        }

        if (choice != 16) {
            printf("\nPress Enter to Continue...");
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            getchar();
        }

    } while (choice != 16);

    return 0;
}
