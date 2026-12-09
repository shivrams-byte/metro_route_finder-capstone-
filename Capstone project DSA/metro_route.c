#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STATIONS 50
#define NAME_LEN 50

// ==========================================
// 1. DATA STRUCTURES (Built from scratch)
// ==========================================

// Node for Adjacency List
typedef struct AdjNode {
    int dest;
    struct AdjNode* next;
} AdjNode;

// Graph Structure
typedef struct Graph {
    int numStations;
    char stationNames[MAX_STATIONS][NAME_LEN];
    AdjNode* adjList[MAX_STATIONS];
} Graph;

// Queue Structure for BFS
typedef struct Queue {
    int items[MAX_STATIONS];
    int front;
    int rear;
} Queue;

// ==========================================
// 2. QUEUE OPERATIONS
// ==========================================

void initQueue(Queue* q) {
    q->front = -1;
    q->rear = -1;
}

bool isQueueEmpty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, int value) {
    if (q->rear == MAX_STATIONS - 1) return;
    if (q->front == -1) q->front = 0;
    q->items[++(q->rear)] = value;
}

int dequeue(Queue* q) {
    if (isQueueEmpty(q)) return -1;
    int item = q->items[q->front];
    if (q->front >= q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front++;
    }
    return item;
}

// ==========================================
// 3. GRAPH OPERATIONS
// ==========================================

void initGraph(Graph* g) {
    g->numStations = 0;
    for (int i = 0; i < MAX_STATIONS; i++) {
        g->adjList[i] = NULL;
    }
}

// Helper: Find station index by name (-1 if not found)
int findStationIndex(Graph* g, const char* name) {
    for (int i = 0; i < g->numStations; i++) {
        if (strcasecmp(g->stationNames[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

// Helper: Check if a direct route already exists
bool edgeExists(Graph* g, int src, int dest) {
    AdjNode* temp = g->adjList[src];
    while (temp != NULL) {
        if (temp->dest == dest) return true;
        temp = temp->next;
    }
    return false;
}

// Add a new station (Vertex)
void addStation(Graph* g, const char* name) {
    if (g->numStations >= MAX_STATIONS) {
        printf("Error: Metro network is full (Max %d stations).\n", MAX_STATIONS);
        return;
    }
    if (findStationIndex(g, name) != -1) {
        printf("Error: Station '%s' already exists.\n", name);
        return;
    }
    strncpy(g->stationNames[g->numStations], name, NAME_LEN - 1);
    g->stationNames[g->numStations][NAME_LEN - 1] = '\0';
    g->numStations++;
    printf("Station '%s' added successfully (ID: %d).\n", name, g->numStations - 1);
}

// Add a bidirectional metro connection (Undirected Edge)
void addRoute(Graph* g, int src, int dest) {
    if (src < 0 || src >= g->numStations || dest < 0 || dest >= g->numStations) {
        printf("Error: Invalid station ID(s).\n");
        return;
    }
    if (src == dest) {
        printf("Error: Cannot connect a station to itself.\n");
        return;
    }
    if (edgeExists(g, src, dest)) {
        printf("Error: Direct route between '%s' and '%s' already exists.\n",
               g->stationNames[src], g->stationNames[dest]);
        return;
    }

    // Add edge src -> dest
    AdjNode* newNode = (AdjNode*)malloc(sizeof(AdjNode));
    newNode->dest = dest;
    newNode->next = g->adjList[src];
    g->adjList[src] = newNode;

    // Add edge dest -> src (Undirected)
    newNode = (AdjNode*)malloc(sizeof(AdjNode));
    newNode->dest = src;
    newNode->next = g->adjList[dest];
    g->adjList[dest] = newNode;

    printf("Route added: %s <--> %s\n", g->stationNames[src], g->stationNames[dest]);
}

// Display the Metro Network
void displayNetwork(Graph* g) {
    if (g->numStations == 0) {
        printf("The metro network is currently empty.\n");
        return;
    }
    printf("\n--- Metro Network Map ---\n");
    for (int i = 0; i < g->numStations; i++) {
        printf("[%d] %-15s -> ", i, g->stationNames[i]);
        AdjNode* temp = g->adjList[i];
        if (!temp) {
            printf("(No connections)");
        }
        while (temp != NULL) {
            printf("%s", g->stationNames[temp->dest]);
            if (temp->next != NULL) printf(", ");
            temp = temp->next;
        }
        printf("\n");
    }
    printf("-------------------------\n");
}

// ==========================================
// 4. BFS ALGORITHM (FEWEST STOPS)
// ==========================================

void findFewestStops(Graph* g, int start, int end) {
    if (g->numStations == 0) {
        printf("Error: Network is empty.\n");
        return;
    }
    if (start < 0 || start >= g->numStations || end < 0 || end >= g->numStations) {
        printf("Error: Invalid station ID(s).\n");
        return;
    }
    if (start == end) {
        printf("You are already at '%s'! (0 stops)\n", g->stationNames[start]);
        return;
    }

    bool visited[MAX_STATIONS] = {false};
    int parent[MAX_STATIONS];
    for (int i = 0; i < MAX_STATIONS; i++) parent[i] = -1;

    Queue q;
    initQueue(&q);

    visited[start] = true;
    enqueue(&q, start);

    bool found = false;

    while (!isQueueEmpty(&q)) {
        int current = dequeue(&q);

        if (current == end) {
            found = true;
            break;
        }

        AdjNode* temp = g->adjList[current];
        while (temp != NULL) {
            int neighbor = temp->dest;
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                enqueue(&q, neighbor);
            }
            temp = temp->next;
        }
    }

    if (!found) {
        printf("No route exists between '%s' and '%s'.\n",
               g->stationNames[start], g->stationNames[end]);
        return;
    }

    // Reconstruct path from end to start using parent array
    int path[MAX_STATIONS];
    int pathLen = 0;
    for (int v = end; v != -1; v = parent[v]) {
        path[pathLen++] = v;
    }

    printf("\n=== Optimal Route (Fewest Stops) ===\n");
    printf("Total Stops: %d\n", pathLen - 1);
    printf("Path: ");
    for (int i = pathLen - 1; i >= 0; i--) {
        printf("%s", g->stationNames[path[i]]);
        if (i > 0) printf(" -> ");
    }
    printf("\n====================================\n");
}

// Free dynamically allocated memory before exiting
void freeGraph(Graph* g) {
    for (int i = 0; i < g->numStations; i++) {
        AdjNode* temp = g->adjList[i];
        while (temp != NULL) {
            AdjNode* next = temp->next;
            free(temp);
            temp = next;
        }
    }
}

// Pre-load a sample metro network for quick demo
void loadSampleMetro(Graph* g) {
    addStation(g, "Majestic");      // 0
    addStation(g, "MG Road");       // 1
    addStation(g, "Indiranagar");   // 2
    addStation(g, "Cubbon Park");   // 3
    addStation(g, "Jayanagar");     // 4
    addStation(g, "Silk Board");    // 5

    addRoute(g, 0, 3); // Majestic - Cubbon Park
    addRoute(g, 3, 1); // Cubbon Park - MG Road
    addRoute(g, 1, 2); // MG Road - Indiranagar
    addRoute(g, 0, 4); // Majestic - Jayanagar
    addRoute(g, 4, 5); // Jayanagar - Silk Board
    addRoute(g, 2, 5); // Indiranagar - Silk Board
    printf("\nSample Metro Network loaded!\n");
}

// ==========================================
// 5. MAIN MENU
// ==========================================

int main() {
    Graph metro;
    initGraph(&metro);
    loadSampleMetro(&metro);

    int choice, src, dest;
    char name[NAME_LEN];

    while (1) {
        printf("\n====== METRO ROUTE FINDER (BFS) ======\n");
        printf("1. View Metro Network\n");
        printf("2. Add New Station\n");
        printf("3. Add Direct Route (Connection)\n");
        printf("4. Find Route with Fewest Stops\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                displayNetwork(&metro);
                break;
            case 2:
                printf("Enter station name: ");
                getchar(); // Consume leftover newline
                fgets(name, NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove trailing newline
                if (strlen(name) == 0) {
                    printf("Error: Station name cannot be empty.\n");
                } else {
                    addStation(&metro, name);
                }
                break;
            case 3:
                displayNetwork(&metro);
                printf("Enter Source Station ID and Destination Station ID: ");
                if (scanf("%d %d", &src, &dest) == 2) {
                    addRoute(&metro, src, dest);
                } else {
                    printf("Invalid station IDs.\n");
                    while (getchar() != '\n');
                }
                break;
            case 4:
                displayNetwork(&metro);
                printf("Enter Start Station ID and End Station ID: ");
                if (scanf("%d %d", &src, &dest) == 2) {
                    findFewestStops(&metro, src, dest);
                } else {
                    printf("Invalid station IDs.\n");
                    while (getchar() != '\n');
                }
                break;
            case 5:
                freeGraph(&metro);
                printf("Exiting Metro Route Finder. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Select between 1 and 5.\n");
        }
    }
    return 0;
}