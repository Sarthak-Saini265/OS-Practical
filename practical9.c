#include <stdio.h>
#include <stdbool.h>

int main(){
    int n;
    scanf("%d", &n);
    int at[100], bt[100];
    bool completed[100] = {false};
    for(int i=0; i<n; i++) scanf("%d%d", &at[i], &bt[i]);
    int time=0, count=0;
    while(count<n){
        int sel=-1;
        for(int i=0; i<n; i++){
            if(completed[i]) continue;
            if(at[i]<=time){
                if(sel==-1 || bt[i]<bt[sel]) sel=i;
            }
        }
        if(sel==-1){
            int mn=1000000000;
            for(int i=0; i<n; i++) if(!completed[i] && at[i]<mn) mn=at[i];
            time=mn;
            continue;
        }
        int wt=time-at[sel];
        time+=bt[sel];
        int tt=time-at[sel];
        printf("P%d: WT=%d TT=%d\n", sel, wt, tt);
        completed[sel]=true;
        count++;
    }
    return 0;
}
