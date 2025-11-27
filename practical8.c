#include <stdio.h>

int main(){
    int n;
    scanf("%d", &n);
    int at[100], bt[100];
    for(int i=0; i<n; i++) scanf("%d%d", &at[i], &bt[i]);
    int time=0;
    double totalwt=0, totaltt=0;
    for(int i=0; i<n; i++){
        if(time<at[i]) time=at[i];
        int wt=time-at[i];
        time+=bt[i];
        int tt=time-at[i];
        totalwt+=wt;
        totaltt+=tt;
        printf("P%d: WT=%d TT=%d\n", i, wt, tt);
    }
    printf("Avg WT=%.2f Avg TT=%.2f\n", totalwt/n, totaltt/n);
    return 0;
}
