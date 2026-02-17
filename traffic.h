#ifndef TRAFFIC_H
#define TRAFFIC_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_NODES 20
#define MAX_VEHICLES 20

// ---------- GRAPH STRUCTURE ----------
typedef struct {
    int edges[MAX_NODES][MAX_NODES];
    int numNodes;
} Graph;

// ---------- QUEUE STRUCTURE ----------
typedef struct {
    int vehicles[MAX_VEHICLES];
    int front, rear;
} Queue;

// ---------- LINKED LIST STRUCTURE ----------
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// ---------- FUNCTION DECLARATIONS ----------

// GRAPH
void initGraph(Graph *g, int n);
void addRoadSegment(Graph *g, int u, int v, int w);
void displayGraph(Graph *g);
void calculateShortestPath(Graph *g, int src, int dest);

// EXTRA GRAPH FEATURES
void DynamicWeightUpdate(Graph *g, int u, int v, int queueLength);

// QUEUE
void initQueue(Queue *q);
void VehicleArrives(Queue *q, int vehicleID);
void SignalGreen(Queue *q);
void displayQueue(Queue *q);

// SIGNAL OPTIMIZER
void SignalCycleOptimizer(Queue *q);

// LINKED LIST
Node* addToRoute(Node *head, int data);
void TraceRoute(Node *head);
void FreeRoute(Node *head);

#endif
