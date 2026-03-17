#include <stdio.h>

struct Process{
    int pid, at, bt;
    int rt, ct, tat, wt;
};

int main(){

    int n, tq;
    printf("Enter number of processes: ");
    scanf("%d",&n);

    struct Process p[n];

    printf("Enter PID ArrivalTime BurstTime\n");
    for(int i=0;i<n;i++){
        scanf("%d%d%d",&p[i].pid,&p[i].at,&p[i].bt);
        p[i].rt = p[i].bt;
    }

    printf("Enter Time Quantum: ");
    scanf("%d",&tq);

    int queue[100];
    int front=0, rear=0;

    int visited[n];
    for(int i=0;i<n;i++) visited[i]=0;

    int current_time = 0, completed = 0;

    while(completed < n){
        for(int i=0;i<n;i++){
            if(p[i].at <= current_time && visited[i]==0){
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        if(front == rear){
            current_time++;
            continue;
        }

        int idx = queue[front++];

        if(p[idx].rt > tq){
            current_time += tq;
            p[idx].rt -= tq;
        }
        else{
            current_time += p[idx].rt;
            p[idx].rt = 0;

            p[idx].ct = current_time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            completed++;
        }
        for(int i=0;i<n;i++){
            if(p[i].at <= current_time && visited[i]==0){
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        if(p[idx].rt > 0)
            queue[rear++] = idx;
    }

    printf("\nPID AT BT CT TAT WT\n");

    float avg_tat=0, avg_wt=0;

    for(int i=0;i<n;i++){
        printf("%3d %3d %3d %3d %3d %3d\n",
               p[i].pid,p[i].at,p[i].bt,p[i].ct,p[i].tat,p[i].wt);
        avg_tat += p[i].tat;
        avg_wt += p[i].wt;
    }

    printf("\nAverage TAT = %.2f",avg_tat/n);
    printf("\nAverage WT = %.2f\n",avg_wt/n);

}
