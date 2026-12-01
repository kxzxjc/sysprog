#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<stdlib.h>
#include<errno.h>
int main(int argc,char*argv[]){
    if(argc!=3){
        printf("Usage: %s <filename>\n",argv[0]);
        return 1;
    }
    
    int ret=0;
    int fdint,fdout;
    /*打开输入输出文件*/
    fdint=open(argv[1],O_RDONLY);
    if(fdint==-1){
        perror("intfile error");
        exit(-1);
    }
    fdout=open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644);
    if(fdout==-1){
        perror("outfile error");
        close(fdint);
        exit(-1);
    }
    char buf[100]={0};
    /*循环读写*/
    for(;;){
        ssize_t n=read(fdint,buf,sizeof(buf));
        if(n==0) break;
        if(n<0){
            if(errno==EINTR) continue;//判断是不是中断错误
            perror("readfile error");
            close(fdint);
            close(fdout);
            exit(-1);
        }
        char *p=buf;
        ssize_t left=n;
        while(left>0){/*短写循环*/
            ssize_t w=write(fdout,p,left);
            if(w<0)
            {
                if(errno=EINTR) continue;
                perror("writefile error");
                close(fdint);
                close(fdout);
                exit(-1);
            }
        /*?没有内存可以写，是不是报错还是返回0*/
            p+=w;
            left-=w;//c语言块作用域
        }
        close(fdout);
        close(fdint);
        exit(0);
    }
    
    
}