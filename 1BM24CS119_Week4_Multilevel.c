# include <stdio.h>
struct Process{
    int pid,type,at,bt,ct,tat,wt;
};
void sort(struct Process p[],int n){
    for(int i=0;i<n-1;i++){
        for(int j=1;j<n-i;j++){
            if(p[j].at<p[j-1].at){
                struct Process temp=p[j];
                p[j]=p[j-1];
                p[j-1]=temp;
            }
        }
    }
}
int main(){
    int n;
    printf("Enter the number of processes.\n");
    scanf("%d",&n);
    struct Process p[n];
    int n1=0,n2=0;
    printf("Enter the pid,type,at,bt for each process.\n");
    printf("0 - System Process\n");
    printf("1 - User Process\n");
    for(int i=0;i<n;i++){
        scanf("%d%d%d%d",&p[i].pid,&p[i].type,&p[i].at,&p[i].bt);
        if(p[i].type==0) n1++; else n2++;
    }
    struct Process sq[n1],uq[n2];
    int j=0,k=0;
    for(int i=0;i<n;i++){
        if(p[i].type==0) sq[j++]=p[i]; else uq[k++]=p[i];
    }
    sort(sq,n1);
    sort(uq,n2);
    int time=0;
    for(int i=0;i<n1;i++){
        if(time<sq[i].at){
            time=sq[i].at;
        }
        time+=sq[i].bt;
        sq[i].ct=time;
        sq[i].tat=sq[i].ct-sq[i].at;
        sq[i].wt=sq[i].tat-sq[i].bt;
    }
    for(int i=0;i<n2;i++){
        if(time<uq[i].at){
            time=uq[i].at;
        }
        time+=uq[i].bt;
        uq[i].ct=time;
        uq[i].tat=uq[i].ct-uq[i].at;
        uq[i].wt=uq[i].tat-uq[i].bt;
    }
    float avg_tat=0,avg_wt=0;
    printf("Type | PID | AT | BT | CT | TAT | WT\n");
    for(int i=0;i<n1;i++){
        printf("%4d%6d%5d%5d%5d%6d%5d\n",sq[i].type,sq[i].pid,sq[i].at,sq[i].bt,sq[i].ct,sq[i].tat,sq[i].wt);
        avg_tat+=sq[i].tat;
        avg_wt+=sq[i].wt;
    }
    for(int i=0;i<n2;i++){
        printf("%4d%6d%5d%5d%5d%6d%5d\n",uq[i].type,uq[i].pid,uq[i].at,uq[i].bt,uq[i].ct,uq[i].tat,uq[i].wt);
        avg_tat+=uq[i].tat;
        avg_wt+=uq[i].wt;
    }


    printf("Average TAT = %.2f, Average WT = %.2f\n",avg_tat/n,avg_wt/n);
}
