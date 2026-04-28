#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int tickets;
    int capacity;
    int remCapacity;
};

int main() {
    int n, totalTickets = 0, totalCapacity = 0;

    printf("Enter the number of processes.\n");
    scanf("%d", &n);
    struct Process p[n];

    printf("Enter the pid, capacity, and tickets for each process.\n");
    for (int i = 0; i < n; i++) {
        scanf("%d%d%d", &p[i].pid, &p[i].capacity, &p[i].tickets);
        p[i].remCapacity = p[i].capacity;
        totalTickets += p[i].tickets;
        totalCapacity += p[i].capacity;
    }

    printf("\nTime | Winning Ticket | Process\n");
    for (int t = 0; t < totalCapacity; t++) {
        int winner = rand() % totalTickets;
        int currentSum = 0;
        int selected = -1;

        for (int i = 0; i < n; i++) {
            if (p[i].remCapacity > 0) {
                currentSum += p[i].tickets;
                if (winner < currentSum) {
                    selected = i;
                    break;
                }
            }
        }

        printf("%2d   | %14d | ", t, winner);
        if (selected != -1) {
            printf("P%d\n", p[selected].pid);
            p[selected].remCapacity--;
            if (p[selected].remCapacity == 0) {
                totalTickets -= p[selected].tickets;
            }
        } else {
            printf("IDLE\n");
        }
    }

    return 0;
}
