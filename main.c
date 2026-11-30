
#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 100

// Structure for storing room details
struct Room {
    int roomID;
    char roomType[30];
    float price;
    int isAvailable;
};
#define MAX_BOOKINGS 100

struct Booking {
    int bookingID;
    int startTime;
    int endTime;
    int assignedRoomID;
};

struct Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

// Global room array
struct Room rooms[MAX_ROOMS];
int roomCount = 0;

// Function declarations
void addRoom();
void displayRooms();
void mergeSort();
void binarySearch();
void manageBookings();
void housekeeping();
void dijkstra();
void knapsack();
void huffman();

// Main function
int main() {
    int choice;

    do {
        printf("\n==========================================\n");
        printf(" HOTEL ROOM PRICING AND MANAGEMENT SYSTEM\n");
        printf("==========================================\n");

        printf("\n1. Add Room");
        printf("\n2. Display All Rooms");
        printf("\n3. Sort Rooms by Price (Merge Sort)");
        printf("\n4. Search Room by ID (Binary Search)");
        printf("\n5. Manage Bookings");
        printf("\n6. Housekeeping Scheduler");
        printf("\n7. Shortest Housekeeping Route (Dijkstra)");
        printf("\n8. Task Selection (Knapsack)");
        printf("\n9. Compress Records (Huffman Coding)");
        printf("\n10. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addRoom();
                break;

            case 2:
                displayRooms();
                break;

            case 3:
                mergeSort();
                break;

            case 4:
                binarySearch();
                break;

            case 5:
                manageBookings();
                break;

            case 6:
                housekeeping();
                break;

            case 7:
                dijkstra();
                break;

            case 8:
                knapsack();
                break;

            case 9:
                huffman();
                break;

            case 10:
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 10);

    return 0;
}

// Add a new room
void addRoom() {

    if (roomCount >= MAX_ROOMS) {
        printf("\nRoom limit reached!\n");
        return;
    }

    printf("\nEnter Room ID: ");
    scanf("%d", &rooms[roomCount].roomID);

    printf("Enter Room Type: ");
    scanf("%29s", rooms[roomCount].roomType);

    printf("Enter Room Price: ");
    scanf("%f", &rooms[roomCount].price);

    rooms[roomCount].isAvailable = 1;

    roomCount++;

    printf("\nRoom added successfully!\n");
}

// Display all rooms
void displayRooms() {

    if (roomCount == 0) {
        printf("\nNo rooms available!\n");
        return;
    }

    printf("\n========== ROOM DETAILS ==========\n");

    printf("\nID\tType\tPrice\tAvailability\n");

    for (int i = 0; i < roomCount; i++) {

        printf("%d\t%s\t%.2f\t%s\n",
               rooms[i].roomID,
               rooms[i].roomType,
               rooms[i].price,
               rooms[i].isAvailable ? "Available" : "Booked");
    }
}

// Temporary function placeholders

// Merge two sorted parts
void merge(struct Room arr[], struct Room temp[],
           int left, int mid, int right) {

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {

        if (arr[i].price <= arr[j].price) {
            temp[k++] = arr[i++];
        }
        else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (int x = left; x <= right; x++) {
        arr[x] = temp[x];
    }
}

// Recursive Merge Sort function
void mergeSortRecursive(struct Room arr[],
                        struct Room temp[],
                        int left, int right) {

    if (left < right) {

        int mid = left + (right - left) / 2;

        mergeSortRecursive(arr, temp, left, mid);

        mergeSortRecursive(arr, temp, mid + 1, right);

        merge(arr, temp, left, mid, right);
    }
}

// Main Merge Sort function
void mergeSort() {

    if (roomCount == 0) {
        printf("\nNo rooms available to sort!\n");
        return;
    }

    struct Room temp[MAX_ROOMS];

    mergeSortRecursive(rooms, temp, 0, roomCount - 1);

    printf("\nRooms sorted successfully by price!\n");

    displayRooms();
}


void sortRoomsByID() {
    int i, j;
    struct Room key;

    for (i = 1; i < roomCount; i++) {
        key = rooms[i];
        j = i - 1;

        while (j >= 0 && rooms[j].roomID > key.roomID) {
            rooms[j + 1] = rooms[j];
            j--;
        }

        rooms[j + 1] = key;
    }
}

void binarySearch() {
    if (roomCount == 0) {
        printf("\nNo rooms available!\n");
        return;
    }

    sortRoomsByID();

    int id;
    int low = 0;
    int high = roomCount - 1;
    int mid;
    int found = 0;

    printf("\nEnter Room ID to search: ");
    scanf("%d", &id);

    while (low <= high) {
        mid = (low + high) / 2;

        if (rooms[mid].roomID == id) {
            printf("\nRoom Found!\n");
            printf("Room ID: %d\n", rooms[mid].roomID);
            printf("Room Type: %s\n", rooms[mid].roomType);
            printf("Room Price: %.2f\n", rooms[mid].price);
            printf("Availability: %s\n",
                   rooms[mid].isAvailable ? "Available" : "Booked");

            found = 1;
            break;
        }
        else if (rooms[mid].roomID < id) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    if (found == 0) {
        printf("\nRoom not found!\n");
    }
}


void manageBookings() {
    if (roomCount == 0) {
        printf("\nPlease add hotel rooms first!\n");
        return;
    }

    int newBookings;

    printf("\nEnter number of new bookings: ");
    scanf("%d", &newBookings);

    if (newBookings <= 0 ||
        bookingCount + newBookings > MAX_BOOKINGS) {
        printf("\nInvalid number of bookings!\n");
        return;
    }

    // Take booking details
    for (int i = 0; i < newBookings; i++) {
        printf("\nEnter Booking ID: ");
        scanf("%d", &bookings[bookingCount].bookingID);

        printf("Enter Check-in hour (0-23): ");
        scanf("%d", &bookings[bookingCount].startTime);

        printf("Enter Check-out hour (1-24): ");
        scanf("%d", &bookings[bookingCount].endTime);

        if (bookings[bookingCount].startTime < 0 ||
            bookings[bookingCount].startTime > 23 ||
            bookings[bookingCount].endTime <=
            bookings[bookingCount].startTime ||
            bookings[bookingCount].endTime > 24) {
            printf("\nInvalid time! Booking not added.\n");
            return;
        }

        bookingCount++;
    }

    // Sort bookings by check-in time
    for (int i = 1; i < bookingCount; i++) {
        struct Booking key = bookings[i];
        int j = i - 1;

        while (j >= 0 &&
               bookings[j].startTime > key.startTime) {
            bookings[j + 1] = bookings[j];
            j--;
        }

        bookings[j + 1] = key;
    }

    // Track when each room becomes free
    int roomAvailableAt[MAX_ROOMS];

    for (int i = 0; i < roomCount; i++) {
        roomAvailableAt[i] = 0;
    }

    // Greedy Interval Partitioning
    for (int i = 0; i < bookingCount; i++) {
        int assigned = 0;

        for (int j = 0; j < roomCount; j++) {
            if (roomAvailableAt[j] <= bookings[i].startTime) {

                bookings[i].assignedRoomID = rooms[j].roomID;

                roomAvailableAt[j] = bookings[i].endTime;

                assigned = 1;
                break;
            }
        }

        if (!assigned) {
            bookings[i].assignedRoomID = -1;
        }
    }

    // Display booking schedule
    printf("\n========== BOOKING SCHEDULE ==========\n");

    for (int i = 0; i < bookingCount; i++) {
        printf("\nBooking ID: %d", bookings[i].bookingID);
        printf("\nCheck-in: %d", bookings[i].startTime);
        printf("\nCheck-out: %d", bookings[i].endTime);

        if (bookings[i].assignedRoomID != -1) {
            printf("\nAssigned Room: %d",
                   bookings[i].assignedRoomID);
        }
        else {
            printf("\nNo room available!");
        }

        printf("\n----------------------------------\n");
    }
}


void housekeeping() {
    printf("\nHousekeeping scheduler will be implemented in the next stage.\n");
}


void dijkstra() {
    #define V 5
    #define INF 9999

    int graph[V][V] = {
        {0, 5, INF, INF, INF},
        {5, 0, 3, 4, 6},
        {INF, 3, 0, 2, INF},
        {INF, 4, 2, 0, INF},
        {INF, 6, INF, INF, 0}
    };

    char *locations[V] = {
        "Lobby",
        "Main Corridor",
        "Room 101",
        "Room 102",
        "Room 103"
    };

    int distance[V];
    int visited[V] = {0};
    int parent[V];

    int source;

    printf("\n========== HOTEL LOCATIONS ==========\n");

    for (int i = 0; i < V; i++) {
        printf("%d. %s\n", i, locations[i]);
    }

    printf("\nEnter starting location (0-4): ");
    scanf("%d", &source);

    if (source < 0 || source >= V) {
        printf("\nInvalid location!\n");
        return;
    }

    // Initialize distances
    for (int i = 0; i < V; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }

    distance[source] = 0;

    // Dijkstra's Algorithm
    for (int count = 0; count < V - 1; count++) {

        int min = INF;
        int u = -1;

        // Find nearest unvisited location
        for (int i = 0; i < V; i++) {
            if (!visited[i] && distance[i] < min) {
                min = distance[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        // Update distances of neighbouring locations
        for (int v = 0; v < V; v++) {

            if (!visited[v] &&
                graph[u][v] != INF &&
                distance[u] + graph[u][v] < distance[v]) {

                distance[v] = distance[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Display shortest distances and paths
    printf("\n========== SHORTEST HOUSEKEEPING ROUTES ==========\n");

    for (int i = 0; i < V; i++) {

        printf("\nDestination: %s\n", locations[i]);

        if (distance[i] == INF) {
            printf("No route available.\n");
            continue;
        }

        printf("Shortest Distance: %d meters\n", distance[i]);

        int path[V];
        int pathCount = 0;
        int current = i;

        while (current != -1 && pathCount < V) {
            path[pathCount++] = current;
            current = parent[current];
        }

        printf("Route: ");

        for (int j = pathCount - 1; j >= 0; j--) {
            printf("%s", locations[path[j]]);

            if (j > 0)
                printf(" -> ");
        }

        printf("\n");
    }

    #undef V
    #undef INF
}


void knapsack() {
    int n = 4;
    int capacity = 5;

    int time[5] = {0, 2, 3, 1, 2};
    int priority[5] = {0, 40, 50, 20, 30};

    char *tasks[5] = {
        "",
        "Clean Room 101",
        "Clean Room 102",
        "Clean Lobby",
        "Clean Corridor"
    };

    int dp[5][6] = {0};

    // Build the DP table
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= capacity; w++) {

            if (time[i] <= w) {
                int include = priority[i] +
                              dp[i - 1][w - time[i]];

                int exclude = dp[i - 1][w];

                if (include > exclude)
                    dp[i][w] = include;
                else
                    dp[i][w] = exclude;
            }
            else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    printf("\n========== HOUSEKEEPING TASK SELECTION ==========\n");
    printf("Available working time: %d hours\n", capacity);

    printf("\nSelected Tasks:\n");

    int w = capacity;

    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            printf("%s - %d hours, Priority: %d\n",
                   tasks[i], time[i], priority[i]);

            w = w - time[i];
        }
    }

    printf("\nMaximum Priority Value: %d\n",
           dp[n][capacity]);
}



void huffman() {
    char data[] = {'A', 'B', 'C', 'D', 'E', 'F'};
    int freq[] = {5, 9, 12, 13, 16, 45};

    int n = 6;

    char nodes[20][20];
    int weight[20];
    int parent[20];
    int left[20];
    int right[20];

    for (int i = 0; i < 2 * n - 1; i++) {
        parent[i] = -1;
        left[i] = -1;
        right[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        nodes[i][0] = data[i];
        nodes[i][1] = '\0';
        weight[i] = freq[i];
    }

    // Build Huffman Tree
    for (int i = n; i < 2 * n - 1; i++) {
        int min1 = -1, min2 = -1;

        for (int j = 0; j < i; j++) {
            if (parent[j] == -1) {
                if (min1 == -1 || weight[j] < weight[min1]) {
                    min2 = min1;
                    min1 = j;
                }
                else if (min2 == -1 || weight[j] < weight[min2]) {
                    min2 = j;
                }
            }
        }

        weight[i] = weight[min1] + weight[min2];
        left[i] = min1;
        right[i] = min2;

        parent[min1] = i;
        parent[min2] = i;

        strcpy(nodes[i], "Internal");
    }

    printf("\n========== HUFFMAN CODING ==========\n");
    printf("\nCharacter\tFrequency\tHuffman Code\n");

    int totalBits = 0;

    for (int i = 0; i < n; i++) {
        char code[20];
        int codeLength = 0;
        int current = i;

        while (parent[current] != -1) {
            int p = parent[current];

            if (left[p] == current)
                code[codeLength++] = '0';
            else
                code[codeLength++] = '1';

            current = p;
        }

        printf("%c\t\t%d\t\t", data[i], freq[i]);

        for (int j = codeLength - 1; j >= 0; j--) {
            printf("%c", code[j]);
        }

        printf("\n");
        totalBits += freq[i] * codeLength;
    }

    int totalFrequency = 0;

    for (int i = 0; i < n; i++) {
        totalFrequency += freq[i];
    }

    printf("\nTotal Characters: %d", totalFrequency);
    printf("\nTotal Bits After Compression: %d", totalBits);
    printf("\nAverage Bits Per Character: %.2f\n",
           (float)totalBits / totalFrequency);
}

