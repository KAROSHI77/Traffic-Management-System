#include "traffic.h"

int main() {
    Graph city;
    Queue q;
    Node *route = NULL;

    int n;
    printf("Enter number of intersections (max %d): ", MAX_NODES);
    scanf("%d", &n);
    initGraph(&city, n);
    initQueue(&q);

    int choice;
    do {
        printf("\n===== 🚦 CITY TRAFFIC MANAGEMENT SYSTEM =====\n");
        printf("1. Add Road Segment\n");
        printf("2. Display City Map\n");
        printf("3. Calculate Shortest Path\n");
        printf("4. Vehicle Arrives\n");
        printf("5. Signal Green (Allow Next Vehicle)\n");
        printf("6. Display Vehicles in Queue\n");
        printf("7. Trace Vehicle Route (Linked List)\n");
        printf("8. Dynamic Weight Update\n");
        printf("9. Optimize Signal Cycle\n");
        printf("0. Exit\n");
        printf("===========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1: {
            int u, v, w;
            printf("Enter intersections (u v) and travel time: ");
            scanf("%d %d %d", &u, &v, &w);
            addRoadSegment(&city, u, v, w);
            break;
        }

        case 2:
            displayGraph(&city);
            break;

        case 3: {
            int src, dest;
            printf("Enter source and destination: ");
            scanf("%d %d", &src, &dest);
            calculateShortestPath(&city, src, dest);
            break;
        }

        case 4: {
            int vehicleID;
            printf("Enter vehicle ID: ");
            scanf("%d", &vehicleID);
            VehicleArrives(&q, vehicleID);
            break;
        }

        case 5:
            SignalGreen(&q);
            break;

        case 6:
            displayQueue(&q);
            break;

        case 7: {
            int nodes;
            printf("Enter number of intersections in the route: ");
            scanf("%d", &nodes);
            FreeRoute(route);
            route = NULL;
            printf("Enter route intersections: ");
            for (int i = 0; i < nodes; i++) {
                int x;
                scanf("%d", &x);
                route = addToRoute(route, x);
            }
            TraceRoute(route);
            break;
        }

        case 8: {
            int u, v;
            printf("Enter road (u v): ");
            scanf("%d %d", &u, &v);
            int queueLength = (q.rear == -1) ? 0 : (q.rear - q.front + 1);
            DynamicWeightUpdate(&city, u, v, queueLength);
            break;
        }

        case 9:
            SignalCycleOptimizer(&q);
            break;

        case 0:
            printf("Exiting... Goodbye!\n");
            break;

        default:
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    FreeRoute(route);
    return 0;
}
