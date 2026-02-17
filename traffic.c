#include "traffic.h"

// ================= GRAPH ===================
void initGraph(Graph *g, int n) {
    g->numNodes = n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            g->edges[i][j] = 0;
}

void addRoadSegment(Graph *g, int u, int v, int w) {
    if (u >= 0 && v >= 0 && u < g->numNodes && v < g->numNodes) {
        g->edges[u][v] = w;
        g->edges[v][u] = w;
        printf("Road added between %d and %d (time = %d)\n", u, v, w);
    } else {
        printf("Invalid intersection IDs!\n");
    }
}

static int minDistance(int dist[], bool visited[], int n) {
    int min = INT_MAX, minIndex = -1;
    for (int i = 0; i < n; i++)
        if (!visited[i] && dist[i] <= min) {
            min = dist[i];
            minIndex = i;
        }
    return minIndex;
}

void calculateShortestPath(Graph *g, int src, int dest) {
    int n = g->numNodes;
    int dist[MAX_NODES], parent[MAX_NODES];
    bool visited[MAX_NODES];

    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = minDistance(dist, visited, n);
        if (u == -1) break;

        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && g->edges[u][v] &&
                dist[u] != INT_MAX &&
                dist[u] + g->edges[u][v] < dist[v]) {
                dist[v] = dist[u] + g->edges[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\nShortest path from %d to %d:\n", src, dest);
    if (dist[dest] == INT_MAX) {
        printf("No path found.\n");
        return;
    }

    int path[MAX_NODES], idx = 0;
    for (int v = dest; v != -1; v = parent[v])
        path[idx++] = v;

    printf("Path: ");
    for (int i = idx - 1; i >= 0; i--)
        printf("%d%s", path[i], (i > 0 ? " -> " : ""));
    printf("\nTotal time: %d units\n", dist[dest]);
}

void displayGraph(Graph *g) {
    printf("\nCity Road Map (Adjacency Matrix):\n");
    for (int i = 0; i < g->numNodes; i++) {
        for (int j = 0; j < g->numNodes; j++)
            printf("%3d ", g->edges[i][j]);
        printf("\n");
    }
}

// ----------- DYNAMIC WEIGHT UPDATE ----------
void DynamicWeightUpdate(Graph *g, int u, int v, int queueLength) {
    if (u < 0 || v < 0 || u >= g->numNodes || v >= g->numNodes) {
        printf("Invalid road.\n");
        return;
    }

    if (queueLength > 10) {
        g->edges[u][v] += 5;
        g->edges[v][u] += 5;
        printf("🚨 Severe congestion! Weight increased by +5.\n");
    }
    else if (queueLength > 5) {
        g->edges[u][v] += 2;
        g->edges[v][u] += 2;
        printf("⚠️ Traffic high! Weight increased by +2.\n");
    }
    else {
        printf("Traffic normal. No weight change.\n");
    }
}

// ================= QUEUE ===================
void initQueue(Queue *q) {
    q->front = q->rear = -1;
}

void VehicleArrives(Queue *q, int vehicleID) {
    if (q->rear == MAX_VEHICLES - 1) {
        printf("Queue full! Vehicle cannot enter.\n");
        return;
    }
    if (q->front == -1)
        q->front = 0;

    q->vehicles[++q->rear] = vehicleID;
    printf("Vehicle %d arrived.\n", vehicleID);
}

void SignalGreen(Queue *q) {
    if (q->front == -1) {
        printf("No vehicles waiting.\n");
        return;
    }

    int v = q->vehicles[q->front];

    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front++;

    printf("Signal Green! Vehicle %d passed.\n", v);
}

void displayQueue(Queue *q) {
    if (q->front == -1) {
        printf("No vehicles waiting.\n");
        return;
    }

    printf("Vehicles in queue: ");
    for (int i = q->front; i <= q->rear; i++)
        printf("%d ", q->vehicles[i]);
    printf("\n");
}

// ----------- SIGNAL CYCLE OPTIMIZER ----------
void SignalCycleOptimizer(Queue *q) {
    if (q->front == -1) {
        printf("No vehicles waiting.\n");
        return;
    }

    int count = q->rear - q->front + 1;

    printf("\n🚦 Optimal Signal Decision:\n");
    if (count > 10)
        printf("🔴 Heavy traffic → Long green time.\n");
    else if (count > 5)
        printf("🟡 Medium traffic → Moderate green time.\n");
    else
        printf("🟢 Light traffic → Normal green cycle.\n");
}

// ================= LINKED LIST ===================
Node* addToRoute(Node *head, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL)
        return newNode;

    Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    return head;
}

void TraceRoute(Node *head) {
    printf("Vehicle Route: ");
    Node *p = head;
    while (p != NULL) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("END\n");
}

void FreeRoute(Node *head) {
    Node *tmp;
    while (head != NULL) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}
