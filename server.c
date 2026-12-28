
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <ctype.h>

#define MAX 10
#define BUFFER_SIZE 8192

// ==========================================
// 1. VEHICLE MANAGEMENT - LINKED LIST
// ==========================================

struct Vehicle {
    int id;
    char number[20];
    char type[20];
    struct Vehicle *next;
};

struct Vehicle *head = NULL;

struct Vehicle *searchVehicle(int id) {
    struct Vehicle *temp = head;

    while (temp != NULL) {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

int addVehicle(int id, const char *number, const char *type) {
    if (id < 0 || number == NULL || type == NULL ||
        number[0] == '\0' || type[0] == '\0' ||
        strlen(number) >= 20 || strlen(type) >= 20)
        return 0;

    if (searchVehicle(id) != NULL)
        return 0;

    struct Vehicle *node = malloc(sizeof(struct Vehicle));

    if (node == NULL)
        return -1;

    node->id = id;
    strcpy(node->number, number);
    strcpy(node->type, type);
    node->next = NULL;

    if (head == NULL) {
        head = node;
    } else {
        struct Vehicle *temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = node;
    }

    return 1;
}

// ==========================================
// 2. BINARY SEARCH TREE
// ==========================================

struct Tree {
    int id;
    struct Tree *left;
    struct Tree *right;
};

struct Tree *root = NULL;

struct Tree *searchBST(struct Tree *node, int id) {
    while (node != NULL) {
        if (id == node->id)
            return node;

        if (id < node->id)
            node = node->left;
        else
            node = node->right;
    }

    return NULL;
}

struct Tree *insertBST(struct Tree *node, int id, int *ok) {
    if (node == NULL) {
        struct Tree *newNode = malloc(sizeof(struct Tree));

        if (newNode == NULL) {
            *ok = 0;
            return NULL;
        }

        newNode->id = id;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (id < node->id) {
        struct Tree *child = insertBST(node->left, id, ok);

        if (*ok)
            node->left = child;
    }
    else if (id > node->id) {
        struct Tree *child = insertBST(node->right, id, ok);

        if (*ok)
            node->right = child;
    }

    return node;
}

struct Tree *minimumNode(struct Tree *node) {
    while (node != NULL && node->left != NULL)
        node = node->left;

    return node;
}

struct Tree *deleteBST(struct Tree *node, int id) {
    if (node == NULL)
        return NULL;

    if (id < node->id) {
        node->left = deleteBST(node->left, id);
    }
    else if (id > node->id) {
        node->right = deleteBST(node->right, id);
    }
    else {
        if (node->left == NULL) {
            struct Tree *right = node->right;
            free(node);
            return right;
        }

        if (node->right == NULL) {
            struct Tree *left = node->left;
            free(node);
            return left;
        }

        struct Tree *successor = minimumNode(node->right);

        node->id = successor->id;
        node->right = deleteBST(node->right, successor->id);
    }

    return node;
}

void displayBST(struct Tree *node, char *output, int *position) {
    if (node == NULL || *position >= BUFFER_SIZE - 40)
        return;

    displayBST(node->left, output, position);

    *position += snprintf(
        output + *position,
        BUFFER_SIZE - *position,
        "%s%d",
        (*position > 8) ? "," : "",
        node->id
    );

    displayBST(node->right, output, position);
}

// ==========================================
// 3. TRAFFIC SIGNAL - CIRCULAR QUEUE
// ==========================================

int signalQueue[MAX];

int qFront = 0;
int qRear = -1;
int qCount = 0;

int addToSignal(int id) {
    if (qCount >= MAX)
        return 0;

    qRear = (qRear + 1) % MAX;
    signalQueue[qRear] = id;
    qCount++;

    return 1;
}

int processSignal() {
    if (qCount == 0)
        return -1;

    int id = signalQueue[qFront];

    qFront = (qFront + 1) % MAX;
    qCount--;

    if (qCount == 0) {
        qFront = 0;
        qRear = -1;
    }

    return id;
}

void removeFromSignal(int id) {
    int temp[MAX];
    int count = 0;

    for (int i = 0; i < qCount; i++) {
        int value = signalQueue[(qFront + i) % MAX];

        if (value != id)
            temp[count++] = value;
    }

    qFront = 0;
    qRear = count - 1;
    qCount = count;

    for (int i = 0; i < count; i++)
        signalQueue[i] = temp[i];
}

// ==========================================
// 4. EMERGENCY VEHICLE - MIN HEAP
// ==========================================

struct Emergency {
    int id;
    int priority;
};

struct Emergency emergency[MAX];

int emergencyCount = 0;

void swapEmergency(int a, int b) {
    struct Emergency temp = emergency[a];
    emergency[a] = emergency[b];
    emergency[b] = temp;
}

void heapifyUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;

        if (emergency[parent].priority <= emergency[i].priority)
            break;

        swapEmergency(parent, i);
        i = parent;
    }
}

void heapifyDown(int i) {
    while (1) {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < emergencyCount &&
            emergency[left].priority < emergency[smallest].priority)
            smallest = left;

        if (right < emergencyCount &&
            emergency[right].priority < emergency[smallest].priority)
            smallest = right;

        if (smallest == i)
            break;

        swapEmergency(i, smallest);
        i = smallest;
    }
}

int addEmergency(int id, int priority) {
    if (emergencyCount >= MAX || priority < 1 || priority > 5)
        return 0;

    for (int i = 0; i < emergencyCount; i++) {
        if (emergency[i].id == id)
            return 0;
    }

    int i = emergencyCount++;

    emergency[i].id = id;
    emergency[i].priority = priority;

    heapifyUp(i);

    return 1;
}

int processEmergency() {
    if (emergencyCount == 0)
        return -1;

    int id = emergency[0].id;

    emergency[0] = emergency[--emergencyCount];

    if (emergencyCount > 0)
        heapifyDown(0);

    return id;
}

void removeFromEmergency(int id) {
    struct Emergency temp[MAX];
    int count = 0;

    for (int i = 0; i < emergencyCount; i++) {
        if (emergency[i].id != id)
            temp[count++] = emergency[i];
    }

    emergencyCount = count;

    for (int i = 0; i < count; i++)
        emergency[i] = temp[i];

    for (int i = emergencyCount / 2 - 1; i >= 0; i--)
        heapifyDown(i);
}

// ==========================================
// 5. ROAD NETWORK - GRAPH
// ==========================================

int graph[MAX][MAX] = {0};
int vertices = 0;

int addRoad(int a, int b, int distance) {
    if (a < 0 || b < 0 ||
        a >= MAX || b >= MAX ||
        a == b || distance <= 0)
        return 0;

    graph[a][b] = distance;
    graph[b][a] = distance;

    if (vertices < a + 1)
        vertices = a + 1;

    if (vertices < b + 1)
        vertices = b + 1;

    return 1;
}

// ==========================================
// 6. DIJKSTRA SHORTEST ROUTE
// ==========================================

int shortestRoute(int source, int destination) {
    int dist[MAX];
    int visited[MAX] = {0};

    if (source < 0 || destination < 0 ||
        source >= vertices || destination >= vertices)
        return -1;

    for (int i = 0; i < vertices; i++)
        dist[i] = INT_MAX;

    dist[source] = 0;

    for (int i = 0; i < vertices; i++) {
        int u = -1;
        int min = INT_MAX;

        for (int j = 0; j < vertices; j++) {
            if (!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (int j = 0; j < vertices; j++) {
            if (graph[u][j] > 0 &&
                !visited[j] &&
                dist[u] != INT_MAX &&
                dist[u] <= INT_MAX - graph[u][j] &&
                dist[u] + graph[u][j] < dist[j]) {

                dist[j] = dist[u] + graph[u][j];
            }
        }
    }

    if (dist[destination] == INT_MAX)
        return -1;

    return dist[destination];
}

// ==========================================
// HTTP AND URL HELPERS
// ==========================================

void urlDecode(const char *source, char *destination, size_t size) {
    size_t i = 0;

    while (*source && i < size - 1) {
        if (*source == '%' &&
            isxdigit((unsigned char)source[1]) &&
            isxdigit((unsigned char)source[2])) {

            char hex[3] = {source[1], source[2], '\0'};
            destination[i++] = (char)strtol(hex, NULL, 16);
            source += 3;
        }
        else if (*source == '+') {
            destination[i++] = ' ';
            source++;
        }
        else {
            destination[i++] = *source++;
        }
    }

    destination[i] = '\0';
}

void getParameter(
    const char *query,
    const char *key,
    char *value,
    size_t valueSize
) {
    value[0] = '\0';

    size_t keyLength = strlen(key);
    const char *current = query;

    while (*current != '\0') {
        const char *end = strchr(current, '&');
        size_t length = end ? (size_t)(end - current) : strlen(current);

        if (length > keyLength &&
            strncmp(current, key, keyLength) == 0 &&
            current[keyLength] == '=') {

            size_t copyLength = length - keyLength - 1;

            if (copyLength >= valueSize)
                copyLength = valueSize - 1;

            char encoded[BUFFER_SIZE];

            if (copyLength >= sizeof(encoded))
                copyLength = sizeof(encoded) - 1;

            memcpy(encoded, current + keyLength + 1, copyLength);
            encoded[copyLength] = '\0';

            urlDecode(encoded, value, valueSize);
            return;
        }

        if (!end)
            break;

        current = end + 1;
    }
}

int getNumber(const char *query, const char *key) {
    char value[100];
    char *end;

    getParameter(query, key, value, sizeof(value));

    if (value[0] == '\0')
        return -999999;

    long number = strtol(value, &end, 10);

    if (*end != '\0' || number < INT_MIN || number > INT_MAX)
        return -999999;

    return (int)number;
}

// Safely format JSON strings
void jsonEscape(const char *source, char *destination, size_t size) {
    size_t i = 0;

    while (*source && i < size - 1) {
        unsigned char c = (unsigned char)*source++;

        if (c == '"' || c == '\\') {
            if (i + 2 >= size)
                break;

            destination[i++] = '\\';
            destination[i++] = (char)c;
        }
        else if (c == '\n' || c == '\r' || c == '\t') {
            if (i + 2 >= size)
                break;

            destination[i++] = '\\';
            destination[i++] =
                c == '\n' ? 'n' : c == '\r' ? 'r' : 't';
        }
        else if (c < 32) {
            if (i + 6 >= size)
                break;

            i += snprintf(destination + i, size - i, "\\u%04x", c);
        }
        else {
            destination[i++] = (char)c;
        }
    }

    destination[i] = '\0';
}

void sendResponse(int client, const char *body) {
    char response[BUFFER_SIZE + 1024];

    int length = snprintf(
        response,
        sizeof(response),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: application/json; charset=utf-8\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Connection: close\r\n"
        "Content-Length: %zu\r\n"
        "\r\n"
        "%s",
        strlen(body),
        body
    );

    if (length > 0 && length < (int)sizeof(response)) {
        int sent = 0;

        while (sent < length) {
            int n = send(client, response + sent, length - sent, 0);

            if (n <= 0)
                break;

            sent += n;
        }
    }
}

// ==========================================
// API REQUEST HANDLER
// ==========================================

void handleRequest(int client, char *request) {
    char method[10] = "";
    char path[BUFFER_SIZE] = "";
    char result[BUFFER_SIZE] = "";

    char *query;

    int id;
    int status;

    sscanf(request, "%9s %8191s", method, path);

    if (strcmp(method, "OPTIONS") == 0) {
        sendResponse(client,
            "{\"success\":true,\"message\":\"CORS ready\"}");
        return;
    }

    if (strcmp(method, "GET") != 0) {
        sendResponse(client,
            "{\"success\":false,\"message\":\"Method not supported\"}");
        return;
    }

    query = strchr(path, '?');

    if (query != NULL) {
        *query = '\0';
        query++;
    } else {
        query = "";
    }

    // HOME
    if (strcmp(path, "/") == 0) {
        snprintf(result, sizeof(result),
            "{\"success\":true,\"message\":\"Smart Traffic Backend Running\"}");
    }

    // ADD VEHICLE
    else if (strcmp(path, "/api/vehicle/add") == 0) {
        char number[100];
        char type[100];
        char safeNumber[256];
        char safeType[256];

        int bstOK = 1;

        id = getNumber(query, "id");

        getParameter(query, "number", number, sizeof(number));
        getParameter(query, "type", type, sizeof(type));

        if (id == -999999 ||
            number[0] == '\0' ||
            type[0] == '\0' ||
            strlen(number) >= 20 ||
            strlen(type) >= 20) {

            snprintf(result, sizeof(result),
                "{\"success\":false,\"message\":\"Invalid vehicle details\"}");
        }
        else {
            status = addVehicle(id, number, type);

            if (status == 1) {
                struct Tree *newRoot = insertBST(root, id, &bstOK);

                if (bstOK) {
                    root = newRoot;

                    snprintf(result, sizeof(result),
                        "{\"success\":true,\"message\":\"Vehicle added successfully and indexed in BST\"}");
                }
                else {
                    struct Vehicle *temp = head;
                    struct Vehicle *prev = NULL;

                    while (temp != NULL && temp->id != id) {
                        prev = temp;
                        temp = temp->next;
                    }

                    if (temp != NULL) {
                        if (prev == NULL)
                            head = temp->next;
                        else
                            prev->next = temp->next;

                        free(temp);
                    }

                    snprintf(result, sizeof(result),
                        "{\"success\":false,\"message\":\"BST memory allocation failed\"}");
                }
            }
            else {
                snprintf(result, sizeof(result),
                    "{\"success\":false,\"message\":\"%s\"}",
                    status == 0 ?
                    "Vehicle ID already exists" :
                    "Memory allocation failed");
            }
        }
    }

    // DISPLAY VEHICLES
    else if (strcmp(path, "/api/vehicle/list") == 0) {
        struct Vehicle *temp = head;

        int position = snprintf(result, sizeof(result),
            "{\"vehicles\":[");

        while (temp != NULL && position < (int)sizeof(result) - 300) {
            char safeNumber[256];
            char safeType[256];

            jsonEscape(temp->number, safeNumber, sizeof(safeNumber));
            jsonEscape(temp->type, safeType, sizeof(safeType));

            int written = snprintf(
                result + position,
                sizeof(result) - position,
                "%s{\"id\":%d,\"number\":\"%s\",\"type\":\"%s\"}",
                temp == head ? "" : ",",
                temp->id,
                safeNumber,
                safeType
            );

            if (written < 0 || written >= (int)(sizeof(result) - position))
                break;

            position += written;
            temp = temp->next;
        }

        snprintf(result + position,
            sizeof(result) - position, "]}");
    }

    // SEARCH VEHICLE
    else if (strcmp(path, "/api/vehicle/search") == 0) {
        id = getNumber(query, "id");

        struct Vehicle *v =
            (id == -999999) ? NULL : searchVehicle(id);

        if (v != NULL) {
            char safeNumber[256];
            char safeType[256];

            jsonEscape(v->number, safeNumber, sizeof(safeNumber));
            jsonEscape(v->type, safeType, sizeof(safeType));

            snprintf(result, sizeof(result),
                "{\"success\":true,\"id\":%d,\"number\":\"%s\",\"type\":\"%s\"}",
                v->id, safeNumber, safeType);
        }
        else {
            snprintf(result, sizeof(result),
                "{\"success\":false,\"message\":\"Vehicle not found\"}");
        }
    }

    // DELETE VEHICLE
    else if (strcmp(path, "/api/vehicle/delete") == 0) {
        id = getNumber(query, "id");

        if (id == -999999 || searchVehicle(id) == NULL) {
            snprintf(result, sizeof(result),
                "{\"success\":false,\"message\":\"Vehicle not found\"}");
        }
        else {
            struct Vehicle *temp = head;
            struct Vehicle *prev = NULL;

            while (temp != NULL && temp->id != id) {
                prev = temp;
                temp = temp->next;
            }

            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            free(temp);

            root = deleteBST(root, id);
            removeFromSignal(id);
            removeFromEmergency(id);

            snprintf(result, sizeof(result),
                "{\"success\":true,\"message\":\"Vehicle deleted from all modules\"}");
        }
    }

    // ADD SIGNAL QUEUE
    else if (strcmp(path, "/api/signal/add") == 0) {
        id = getNumber(query, "id");

        status = (
            id != -999999 &&
            searchVehicle(id) != NULL
        ) ? addToSignal(id) : 0;

        snprintf(result, sizeof(result),
            "{\"success\":%s,\"message\":\"%s\"}",
            status ? "true" : "false",
            status ?
            "Vehicle added to signal queue" :
            "Vehicle not registered or queue full");
    }

    // PROCESS SIGNAL
    else if (strcmp(path, "/api/signal/process") == 0) {
        id = processSignal();

        if (id == -1) {
            snprintf(result, sizeof(result),
                "{\"success\":false,\"message\":\"Signal queue empty\"}");
        }
        else {
            snprintf(result, sizeof(result),
                "{\"success\":true,\"vehicleId\":%d}", id);
        }
    }

    // DISPLAY SIGNAL QUEUE
    else if (strcmp(path, "/api/signal/list") == 0) {
        int position = snprintf(result, sizeof(result),
            "{\"queue\":[");

        for (int i = 0; i < qCount; i++) {
            int written = snprintf(
                result + position,
                sizeof(result) - position,
                "%s%d",
                i == 0 ? "" : ",",
                signalQueue[(qFront + i) % MAX]
            );

            if (written < 0 || written >= (int)(sizeof(result) - position))
                break;

            position += written;
        }

        snprintf(result + position,
            sizeof(result) - position, "]}");
    }

    // ADD EMERGENCY VEHICLE
    else if (strcmp(path, "/api/emergency/add") == 0) {
        id = getNumber(query, "id");

        int priority = getNumber(query, "priority");

        status = (
            id != -999999 &&
            priority != -999999 &&
            searchVehicle(id) != NULL
        ) ? addEmergency(id, priority) : 0;

        snprintf(result, sizeof(result),
            "{\"success\":%s,\"message\":\"%s\"}",
            status ? "true" : "false",
            status ?
            "Emergency vehicle added" :
            "Vehicle not registered, invalid priority or heap full");
    }

    // PROCESS EMERGENCY
    else if (strcmp(path, "/api/emergency/process") == 0) {
        id = processEmergency();

        if (id == -1) {
            snprintf(result, sizeof(result),
                "{\"success\":false,\"message\":\"No emergency vehicles waiting\"}");
        }
        else {
            snprintf(result, sizeof(result),
                "{\"success\":true,\"vehicleId\":%d}", id);
        }
    }

    // DISPLAY EMERGENCY QUEUE
    else if (strcmp(path, "/api/emergency/list") == 0) {
        int position = snprintf(result, sizeof(result),
            "{\"emergency\":[");

        for (int i = 0; i < emergencyCount; i++) {
            int written = snprintf(
                result + position,
                sizeof(result) - position,
                "%s{\"id\":%d,\"priority\":%d}",
                i == 0 ? "" : ",",
                emergency[i].id,
                emergency[i].priority
            );

            if (written < 0 || written >= (int)(sizeof(result) - position))
                break;

            position += written;
        }

        snprintf(result + position,
            sizeof(result) - position, "]}");
    }

    // INSERT BST
    else if (strcmp(path, "/api/bst/add") == 0) {
        int ok = 1;

        id = getNumber(query, "id");

        if (id == -999999) {
            snprintf(result, sizeof(result),
                "{\"success\":false,\"message\":\"Invalid ID\"}");
        }
        else if (searchBST(root, id) != NULL) {
            snprintf(result, sizeof(result),
                "{\"success\":false,\"message\":\"ID already exists\"}");
        }
        else {
            struct Tree *newRoot = insertBST(root, id, &ok);

            if (ok) {
                root = newRoot;

                snprintf(result, sizeof(result),
                    "{\"success\":true,\"message\":\"ID inserted into BST\"}");
            }
            else {
                snprintf(result, sizeof(result),
                    "{\"success\":false,\"message\":\"Memory allocation failed\"}");
            }
        }
    }

    // SEARCH BST
    else if (strcmp(path, "/api/bst/search") == 0) {
        id = getNumber(query, "id");

        snprintf(result, sizeof(result),
            "{\"found\":%s}",
            (id != -999999 && searchBST(root, id) != NULL) ?
            "true" : "false");
    }

    // DISPLAY BST
    else if (strcmp(path, "/api/bst/list") == 0) {
        int position = snprintf(result, sizeof(result),
            "{\"ids\":[");

        displayBST(root, result, &position);

        snprintf(result + position,
            sizeof(result) - position, "]}");
    }

    // ADD ROAD
    else if (strcmp(path, "/api/road/add") == 0) {
        int a = getNumber(query, "a");
        int b = getNumber(query, "b");
        int distance = getNumber(query, "distance");

        status = (
            a != -999999 &&
            b != -999999 &&
            distance != -999999
        ) ? addRoad(a, b, distance) : 0;

        snprintf(result, sizeof(result),
            "{\"success\":%s,\"message\":\"%s\"}",
            status ? "true" : "false",
            status ?
            "Road added successfully" :
            "Invalid road details");
    }

    // DISPLAY ROAD NETWORK
    else if (strcmp(path, "/api/road/list") == 0) {
        int position = snprintf(result, sizeof(result),
            "{\"vertices\":%d,\"matrix\":[", vertices);

        for (int i = 0; i < vertices; i++) {
            int written = snprintf(
                result + position,
                sizeof(result) - position,
                "%s[",
                i == 0 ? "" : ","
            );

            if (written < 0 || written >= (int)(sizeof(result) - position))
                break;

            position += written;

            for (int j = 0; j < vertices; j++) {
                written = snprintf(
                    result + position,
                    sizeof(result) - position,
                    "%s%d",
                    j == 0 ? "" : ",",
                    graph[i][j]
                );

                if (written < 0 || written >= (int)(sizeof(result) - position))
                    break;

                position += written;
            }

            if (position >= (int)sizeof(result) - 10)
                break;

            position += snprintf(
                result + position,
                sizeof(result) - position, "]"
            );
        }

        snprintf(result + position,
            sizeof(result) - position, "]}");
    }

    // SHORTEST ROUTE
    else if (strcmp(path, "/api/route/shortest") == 0) {
        int source = getNumber(query, "source");
        int destination = getNumber(query, "destination");

        int distance = shortestRoute(source, destination);

        if (distance == -1) {
            snprintf(result, sizeof(result),
                "{\"success\":false,\"message\":\"No route available or invalid junction\"}");
        }
        else {
            snprintf(result, sizeof(result),
                "{\"success\":true,\"source\":%d,\"destination\":%d,\"distance\":%d}",
                source, destination, distance);
        }
    }

    // INVALID API
    else {
        snprintf(result, sizeof(result),
            "{\"success\":false,\"message\":\"API endpoint not found\"}");
    }

    sendResponse(client, result);
}

// ==========================================
// MAIN SERVER - LINUX / RENDER
// ==========================================

int main() {
    int serverSocket;
    int clientSocket;
    int port = 8080;

    struct sockaddr_in serverAddress;
    char buffer[BUFFER_SIZE];

    const char *portValue = getenv("PORT");

    if (portValue != NULL) {
        int value = atoi(portValue);

        if (value > 0 && value <= 65535)
            port = value;
    }

    signal(SIGPIPE, SIG_IGN);

    printf("\n====================================\n");
    printf(" SMART TRAFFIC MANAGEMENT BACKEND\n");
    printf("====================================\n");

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;

    setsockopt(
        serverSocket,
        SOL_SOCKET,
        SO_REUSEADDR,
        &opt,
        sizeof(opt)
    );

    memset(&serverAddress, 0, sizeof(serverAddress));

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);
    serverAddress.sin_port = htons(port);

    if (bind(
        serverSocket,
        (struct sockaddr *)&serverAddress,
        sizeof(serverAddress)
    ) < 0) {
        perror("Port binding failed");
        close(serverSocket);
        return 1;
    }

    if (listen(serverSocket, 10) < 0) {
        perror("Server listening failed");
        close(serverSocket);
        return 1;
    }

    printf("\nBackend server running on port %d\n", port);
    printf("Waiting for API requests...\n");

    while (1) {
        clientSocket = accept(serverSocket, NULL, NULL);

        if (clientSocket < 0)
            continue;

        memset(buffer, 0, sizeof(buffer));

        int received = recv(
            clientSocket,
            buffer,
            sizeof(buffer) - 1,
            0
        );

        if (received > 0) {
            buffer[received] = '\0';

            printf("API Request: %.200s\n", buffer);

            handleRequest(clientSocket, buffer);
        }

        close(clientSocket);
    }

    close(serverSocket);

    return 0;
}
