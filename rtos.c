#include <stdio.h>

#define MAX 10

// Task States
typedef enum {
    READY,
    RUNNING,
    COMPLETED
} State;

// Task Control Block
typedef struct {
    int id;
    int priority;
    int burst;
    int remaining;
    int waiting;
    int turnaround;
    State state;
} Task;

Task t[MAX];
int n, tq;

// Reset function
void reset(Task backup[]) {
    for(int i=0;i<n;i++) {
        t[i] = backup[i];
    }
}

// Display Gantt Chart
void ganttChart(int order[], int size) {
    printf("\nGantt Chart:\n| ");
    for(int i=0;i<size;i++) {
        printf("T%d | ", order[i]);
    }
    printf("\n");
}

// Round Robin
void roundRobin() {
    int time = 0, completed = 0;
    int order[100], idx = 0;

    printf("\n--- Round Robin ---\n");

    while(completed < n) {
        for(int i=0;i<n;i++) {
            if(t[i].remaining > 0) {

                t[i].state = RUNNING;
                order[idx++] = t[i].id;

                if(t[i].remaining > tq) {
                    time += tq;
                    t[i].remaining -= tq;
                } else {
                    time += t[i].remaining;
                    t[i].remaining = 0;
                    t[i].state = COMPLETED;
                    t[i].turnaround = time;
                    completed++;
                }

                // waiting time update
                for(int j=0;j<n;j++) {
                    if(j!=i && t[j].remaining>0)
                        t[j].waiting += tq;
                }
            }
        }
    }

    ganttChart(order, idx);
}

// Priority Preemptive
void prioritySched() {
    int time = 0, completed = 0;
    int order[100], idx = 0;

    printf("\n--- Priority Preemptive ---\n");

    while(completed < n) {
        int high = -1;

        for(int i=0;i<n;i++) {
            if(t[i].remaining > 0) {
                if(high == -1 || t[i].priority < t[high].priority)
                    high = i;
            }
        }

        if(high != -1) {
            t[high].state = RUNNING;
            order[idx++] = t[high].id;

            t[high].remaining--;
            time++;

            if(t[high].remaining == 0) {
                t[high].state = COMPLETED;
                t[high].turnaround = time;
                completed++;
            }

            for(int i=0;i<n;i++) {
                if(i!=high && t[i].remaining>0)
                    t[i].waiting++;
            }
        }
    }

    ganttChart(order, idx);
}

// Metrics
void metrics() {
    float tw=0, tt=0;

    printf("\nID\tWT\tTAT\n");

    for(int i=0;i<n;i++) {
        printf("T%d\t%d\t%d\n", t[i].id, t[i].waiting, t[i].turnaround);
        tw += t[i].waiting;
        tt += t[i].turnaround;
    }

    printf("\nAvg Waiting = %.2f", tw/n);
    printf("\nAvg Turnaround = %.2f\n", tt/n);
}

// Main
int main() {
    Task backup[MAX];

    printf("Enter number of tasks: ");
    scanf("%d",&n);

    for(int i=0;i<n;i++) {
        t[i].id = i+1;

        printf("\nTask %d Priority: ",i+1);
        scanf("%d",&t[i].priority);

        printf("Burst Time: ");
        scanf("%d",&t[i].burst);

        t[i].remaining = t[i].burst;
        t[i].waiting = 0;
        t[i].turnaround = 0;
        t[i].state = READY;

        backup[i] = t[i];
    }

    printf("\nEnter Time Quantum: ");
    scanf("%d",&tq);

    roundRobin();
    metrics();

    reset(backup);

    prioritySched();
    metrics();

    return 0;
}