#include<stdio.h>

#define MAX 20
#define TIME_LIMIT 50

struct Task {
    int id;
    int arrival;
    int burst;
    int remaining;
    int deadline;
    int period;
    int next_release;
    int abs_deadline;
};

int n;

/* INPUT FUNCTION */
void input(struct Task t[]) {
    printf("Enter number of tasks: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        t[i].id = i + 1;

        printf("\nTask %d\n", i+1);

        printf("Arrival Time: ");
        scanf("%d", &t[i].arrival);

        printf("Execution Time: ");
        scanf("%d", &t[i].burst);

        printf("Deadline: ");
        scanf("%d", &t[i].deadline);

        printf("Period: ");
        scanf("%d", &t[i].period);

        t[i].remaining = 0;
        t[i].next_release = t[i].arrival;
    }
}

/* RATE MONOTONIC */
void RM(struct Task t[]) {
    int time = 0, prev = -1;

    printf("\n===== Rate Monotonic Scheduling =====\n");

    while(time < TIME_LIMIT) {

        // Task Release
        for(int i = 0; i < n; i++) {
            if(time == t[i].next_release) {
                t[i].remaining = t[i].burst;
                t[i].abs_deadline = time + t[i].deadline;
                t[i].next_release += t[i].period;
            }
        }

        int idx = -1;
        int minPeriod = 9999;

        // Select Task (smallest period)
        for(int i = 0; i < n; i++) {
            if(t[i].remaining > 0 && t[i].period < minPeriod) {
                minPeriod = t[i].period;
                idx = i;
            }
        }

        if(idx == -1) {
            printf("Time %d : Idle\n", time);
            prev = -1;
            time++;
            continue;
        }

        if(prev != -1 && prev != idx) {
            printf("Task %d preempted by Task %d\n", t[prev].id, t[idx].id);
        }

        printf("Time %d : Task %d running\n", time, t[idx].id);

        t[idx].remaining--;
        prev = idx;
        time++;

        if(time > t[idx].abs_deadline && t[idx].remaining > 0) {
            printf("Deadline Missed by Task %d\n", t[idx].id);
        }
    }
}

/* EDF */
void EDF(struct Task t[]) {
    int time = 0, prev = -1;

    printf("\n===== Earliest Deadline First =====\n");

    while(time < TIME_LIMIT) {

        // Task Release
        for(int i = 0; i < n; i++) {
            if(time == t[i].next_release) {
                t[i].remaining = t[i].burst;
                t[i].abs_deadline = time + t[i].deadline;
                t[i].next_release += t[i].period;
            }
        }

        int idx = -1;
        int minDeadline = 9999;

        // Select Task (earliest deadline)
        for(int i = 0; i < n; i++) {
            if(t[i].remaining > 0 && t[i].abs_deadline < minDeadline) {
                minDeadline = t[i].abs_deadline;
                idx = i;
            }
        }

        if(idx == -1) {
            printf("Time %d : Idle\n", time);
            prev = -1;
            time++;
            continue;
        }

        if(prev != -1 && prev != idx) {
            printf("Task %d preempted by Task %d\n", t[prev].id, t[idx].id);
        }

        printf("Time %d : Task %d running\n", time, t[idx].id);

        t[idx].remaining--;
        prev = idx;
        time++;

        if(time > t[idx].abs_deadline && t[idx].remaining > 0) {
            printf("Deadline Missed by Task %d\n", t[idx].id);
        }
    }
}

/* MAIN */
int main() {
    struct Task t1[MAX], t2[MAX];

    input(t1);

    // Copy tasks for EDF
    for(int i = 0; i < n; i++) {
        t2[i] = t1[i];
    }

    RM(t1);
    EDF(t2);

    return 0;
}