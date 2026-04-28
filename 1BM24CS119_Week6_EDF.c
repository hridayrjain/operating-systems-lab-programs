# include <stdio.h>
struct Process{
    int pid;
    int period;
    int deadline;
    int capacity;
    int remCapacity;
    int currentDeadline;
};
int gcd(int a,int b){
    while(b){
        int r=a%b;
        a=b;
        b=r;
    }
    return a;
}

int findLcm(int a,int b){
    if(a==0||b==0)return 0;
    return (a*b)/gcd(a,b);
}
int main(){
    int n;
    printf("Enter the number of processes.\n");
    scanf("%d",&n);
    struct Process p[n];

    printf("Enter the pid,period,deadline and capacity of each process.\n");

    int lcm=1;
    for(int i=0;i<n;i++){
        scanf("%d%d%d%d",&p[i].pid,&p[i].period,&p[i].deadline,&p[i].capacity);
        p[i].remCapacity=0;
        p[i].currentDeadline=0;
        lcm=findLcm(lcm,p[i].period);
    }

    int time=0;
    printf("Time | Process\n");
    while(time<lcm){

        for(int i=0;i<n;i++){
            if(time%p[i].period==0){
                p[i].currentDeadline=time+p[i].deadline;
                p[i].remCapacity=p[i].capacity;
            }
        }

        int minDeadline =9999;
        int selected =-1;
        for(int i=0;i<n;i++){
            if(p[i].remCapacity>0 && p[i].currentDeadline < minDeadline){
                minDeadline=p[i].currentDeadline;
                selected=i;
            }
        }

        printf("%d | ",time);
        if(selected!=-1){
            printf("P%d\n",p[selected].pid);
            p[selected].remCapacity--;
        }else{
            printf("IDLE\n");
        }

        time++;

    }

}
