#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main(int argc,char**argv){
    if(argc<3) return 1;
    int in=open(argv[1],O_RDONLY);
    if(in<0) return 1;
    int out=open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644);
    if(out<0){ close(in); return 1; }
    const size_t BUF=4096;
    char buf[BUF];
    ssize_t r;
    while((r=read(in,buf,BUF))>0){
        ssize_t w=0;
        while(w<r) w+=write(out,buf+w,r-w);
    }
    close(in);
    close(out);
    return 0;
}
