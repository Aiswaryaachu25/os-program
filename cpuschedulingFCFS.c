#include <stdio.h>
#include <string.h>

struct process {
    char pname[10];
    int at, bt, wt, ct, tt, status;
} p[20];

struct done {
    char name[10];
    int st, ct;
} d[20];

int main() {
    int n, i, j, k = 0, num = 0, idle = 0;
    float avg_wt = 0, avg_tt = 0;

    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1) return 1;

    for (i = 0; i < n; i++) {
        printf("\nEnter Process Name: ");
        scanf("%s", p[i].pname);
        printf("Enter Arrival Time: ");
        scanf("%d", &p[i].at);
        printf("Enter Burst Time: ");
        scanf("%d", &p[i].bt);
        p[i].status = 0;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (p[j].at > p[j + 1].at) {
                struct process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
    
    i = 0; // 'i' represents the current CPU clock time
    while (k < n) {
        if (p[k].at <= i && p[k].status == 0) {
            
            if (idle == 1) {
                d[num].ct = i;
                num++;
                idle = 0;
            }
            strcpy(d[num].name, p[k].pname);
            d[num].st = i;
            d[num].ct = i + p[k].bt;
        
            p[k].ct = d[num].ct;
            p[k].wt = d[num].st - p[k].at;
            p[k].tt = p[k].wt + p[k].bt;
            
            i = d[num].ct; // Advance clock ti
            p[k].status = 1;
            k++;
            num++;
        } 
        else {
       
            if (idle == 0) {
                strcpy(d[num].name, "IDLE");
                d[num].st = i;
                idle = 1;
            }
            i++; // Increment time step by s
        }
    }
    
    if (idle == 1) {
        d[num].ct = i;
        num++;
    }

printf("\nPname\tAT\tBT\tCT\tTT\tWT\n"); 
printf("--------------------------------------------\n");
for (i = 0; i < n; i++) {
    printf("%s\t%d\t%d\t%d\t%d\t%d\n", 
           p[i].pname, p[i].at, p[i].bt, p[i].ct, p[i].tt, p[i].wt);
    avg_wt += p[i].wt;
    avg_tt += p[i].tt;
}
    printf("+------------+----+----+----+----+----+\n");

printf("\nGantt Chart:\n");

for (i = 0; i < num; i++) {
    printf("| %s ", d[i].name);
}
printf("|\n"); // Closes the last box

printf("%d", d[0].st);
for (i = 0; i < num; i++) {
    printf("    %d", d[i].ct); // Use spaces to align roughly unde
}
printf("\n\n");

    avg_wt /= n;
    avg_tt /= n;
    printf("Average Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tt);

    return 0;
}