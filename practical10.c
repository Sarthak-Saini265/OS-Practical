#include <stdio.h>
#include <stdbool.h>

int main(){
    int n;
    scanf("%d", &n);
    int at[100], bt[100], pr[100];
    bool done[100] = {false};
    for(int i=0; i<n; i++) scanf("%d%d%d", &at[i], &bt[i], &pr[i]);
    int completed=0, time=0;
    while(completed<n){
        int sel=-1;
        for(int i=0; i<n; i++){
            if(done[i]) continue;
            if(at[i]<=time){
                if(sel==-1 || pr[i]<pr[sel]) sel=i;
            }
        }
        if(sel==-1){
            int mn=1000000000;
            for(int i=0; i<n; i++) if(!done[i] && at[i]<mn) mn=at[i];
            time=mn;
            continue;
        }
        int wt=time-at[sel];
        time+=bt[sel];
        int tt=time-at[sel];
        printf("P%d: Priority=%d WT=%d TT=%d\n", sel, pr[sel], wt, tt);
        done[sel]=true;
        completed++;
    }
    return 0;
}
