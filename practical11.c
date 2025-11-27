#include <pthread.h>
#include <stdio.h>

struct Arg{ int start; int end; int *arr; long long sum; };

void* worker(void* a){
    struct Arg *arg = (struct Arg*)a;
    long long s=0;
    for(int i=arg->start; i<arg->end; i++) s += arg->arr[i];
    arg->sum=s;
    return NULL;
}

int main(){
    int n;
    scanf("%d", &n);
    int arr[1000];
    for(int i=0; i<n; i++) scanf("%d", &arr[i]);
    int threads=4;
    struct Arg args[4];
    pthread_t tid[4];
    int chunk=(n+threads-1)/threads;
    for(int i=0; i<threads; i++){
        args[i].start=i*chunk;
        args[i].end=(n<args[i].start+chunk) ? n : args[i].start+chunk;
        args[i].arr=arr;
        pthread_create(&tid[i], NULL, worker, &args[i]);
    }
    long long total=0;
    for(int i=0; i<threads; i++){
        pthread_join(tid[i], NULL);
        total+=args[i].sum;
    }
    printf("%lld\n", total);
    return 0;
}
