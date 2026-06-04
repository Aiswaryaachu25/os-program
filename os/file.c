#include <stdio.h>

int main() {
    int n, i;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], bt[n], wt[n], tat[n];
    float avg_wt = 0, avg_tat = 0;

    for (i = 0; i < n; i++) {
        printf("Enter PID and Burst Time for process %d: ", i+1);
        scanf("%d %d", &pid[i], &bt[i]);
    }

    wt[0] = 0;
    for (i = 1; i < n; i++)
        wt[i] = wt[i-1] + bt[i-1];

    printf("\nPID\tBT\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
        printf("%d\t%d\t%d\t%d\n", pid[i], bt[i], wt[i], tat[i]);
    }

    printf("\nAvg WT: %.2f", avg_wt / n);
    printf("\nAvg TAT: %.2f\n", avg_tat / n);
    return 0;
}