
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int order[MAX + 5];
    int count;
    int totalMovement;
} Result;

int compareInt(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

void addPosition(Result *r, int position) {
    r->order[r->count++] = position;
}

Result calculate(int requests[], int n, int head, int diskSize,
                 char direction, int algorithm) {

    Result r;
    r.count = 0;
    r.totalMovement = 0;

    int sorted[MAX];
    int left[MAX], right[MAX];
    int l = 0, rt = 0;

    for (int i = 0; i < n; i++) {
        sorted[i] = requests[i];
    }

    qsort(sorted, n, sizeof(int), compareInt);

    for (int i = 0; i < n; i++) {
        if (sorted[i] < head)
            left[l++] = sorted[i];
        else
            right[rt++] = sorted[i];
    }

    addPosition(&r, head);

    if (algorithm == 1) {
        for (int i = 0; i < n; i++)
            addPosition(&r, requests[i]);
    }

    else if (algorithm == 2) {
        int visited[MAX] = {0};
        int current = head;

        for (int step = 0; step < n; step++) {
            int best = -1;
            int distance = 2147483647;

            for (int i = 0; i < n; i++) {
                if (!visited[i]) {
                    int d = abs(requests[i] - current);

                    if (d < distance) {
                        distance = d;
                        best = i;
                    }
                }
            }

            visited[best] = 1;
            current = requests[best];
            addPosition(&r, current);
        }
    }

    else if (algorithm == 3) {
        if (direction == 'R') {
            for (int i = 0; i < rt; i++)
                addPosition(&r, right[i]);

            addPosition(&r, diskSize - 1);

            for (int i = l - 1; i >= 0; i--)
                addPosition(&r, left[i]);
        } else {
            for (int i = l - 1; i >= 0; i--)
                addPosition(&r, left[i]);

            addPosition(&r, 0);

            for (int i = 0; i < rt; i++)
                addPosition(&r, right[i]);
        }
    }

    else if (algorithm == 4) {
        if (direction == 'R') {
            for (int i = 0; i < rt; i++)
                addPosition(&r, right[i]);

            addPosition(&r, diskSize - 1);
            addPosition(&r, 0);

            for (int i = 0; i < l; i++)
                addPosition(&r, left[i]);
        } else {
            for (int i = l - 1; i >= 0; i--)
                addPosition(&r, left[i]);

            addPosition(&r, 0);
            addPosition(&r, diskSize - 1);

            for (int i = rt - 1; i >= 0; i--)
                addPosition(&r, right[i]);
        }
    }

    else if (algorithm == 5) {
        if (direction == 'R') {
            for (int i = 0; i < rt; i++)
                addPosition(&r, right[i]);

            for (int i = l - 1; i >= 0; i--)
                addPosition(&r, left[i]);
        } else {
            for (int i = l - 1; i >= 0; i--)
                addPosition(&r, left[i]);

            for (int i = rt - 1; i >= 0; i--)
                addPosition(&r, right[i]);
        }
    }

    else if (algorithm == 6) {
        if (direction == 'R') {
            for (int i = 0; i < rt; i++)
                addPosition(&r, right[i]);

            for (int i = 0; i < l; i++)
                addPosition(&r, left[i]);
        } else {
            for (int i = l - 1; i >= 0; i--)
                addPosition(&r, left[i]);

            for (int i = rt - 1; i >= 0; i--)
                addPosition(&r, right[i]);
        }
    }

    for (int i = 1; i < r.count; i++)
        r.totalMovement += abs(r.order[i] - r.order[i - 1]);

    return r;
}

void showResult(Result r, int n) {
    printf("\nHead Movement: ");

    for (int i = 0; i < r.count; i++) {
        printf("%d", r.order[i]);

        if (i < r.count - 1)
            printf(" -> ");
    }

    printf("\nTotal Head Movement: %d\n", r.totalMovement);
    printf("Average Seek Distance: %.2f\n",
           (double)r.totalMovement / n);
}

void compareAll(int requests[], int n, int head,
                int diskSize, char direction) {

    char *names[] = {
        "FCFS", "SSTF", "SCAN", "C-SCAN", "LOOK", "C-LOOK"
    };

    int best = 0;
    Result results[6];

    printf("\n========== ALGORITHM COMPARISON ==========\n");
    printf("%-12s %-20s %-20s\n",
           "Algorithm", "Total Movement", "Average Seek");

    for (int i = 0; i < 6; i++) {
        results[i] = calculate(requests, n, head,
                               diskSize, direction, i + 1);

        printf("%-12s %-20d %-20.2f\n",
               names[i],
               results[i].totalMovement,
               (double)results[i].totalMovement / n);

        if (results[i].totalMovement <
            results[best].totalMovement)
            best = i;
    }

    printf("\nBest Algorithm: %s\n", names[best]);
    printf("Minimum Head Movement: %d\n",
           results[best].totalMovement);
}

int main() {
    int requests[MAX];
    int n, head, diskSize;
    int mode, choice;
    char direction = 'R';

    srand(time(NULL));

    printf("====================================\n");
    printf("      DISK SCHEDULING SIMULATOR\n");
    printf("====================================\n");

    printf("Enter Disk Size: ");
    if (scanf("%d", &diskSize) != 1 || diskSize < 1) {
        printf("Invalid disk size.\n");
        return 1;
    }

    printf("Enter Initial Head Position: ");
    if (scanf("%d", &head) != 1 ||
        head < 0 || head >= diskSize) {
        printf("Invalid head position.\n");
        return 1;
    }

    printf("\n1. Manual Input\n");
    printf("2. Random Input\n");
    printf("Choose Input Mode: ");

    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("Invalid input mode.\n");
        return 1;
    }

    printf("Enter Number of Requests (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of requests.\n");
        return 1;
    }

    if (mode == 1) {
        printf("Enter %d Disk Requests:\n", n);

        for (int i = 0; i < n; i++) {
            if (scanf("%d", &requests[i]) != 1 ||
                requests[i] < 0 || requests[i] >= diskSize) {
                printf("Invalid request position.\n");
                return 1;
            }
        }
    } else {
        printf("\nGenerated Random Requests:\n");

        for (int i = 0; i < n; i++) {
            requests[i] = rand() % diskSize;
            printf("%d ", requests[i]);
        }

        printf("\n");
    }

    printf("\nInitial Head Position: %d\n", head);

    printf("\nDirection (R = Right, L = Left): ");
    scanf(" %c", &direction);

    if (direction >= 'a' && direction <= 'z')
        direction -= 32;

    if (direction != 'R' && direction != 'L') {
        printf("Invalid direction.\n");
        return 1;
    }

    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. FCFS\n");
        printf("2. SSTF\n");
        printf("3. SCAN\n");
        printf("4. C-SCAN\n");
        printf("5. LOOK\n");
        printf("6. C-LOOK\n");
        printf("7. Compare All Algorithms\n");
        printf("0. Exit\n");
        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice.\n");
            return 1;
        }

        if (choice >= 1 && choice <= 6) {
            Result result = calculate(requests, n, head,
                                      diskSize, direction, choice);

            showResult(result, n);
        }

        else if (choice == 7) {
            compareAll(requests, n, head, diskSize, direction);
        }

        else if (choice == 0) {
            printf("\nExiting Simulator. Goodbye!\n");
        }

        else {
            printf("\nInvalid Choice. Try Again.\n");
        }

    } while (choice != 0);

    return 0;
}
