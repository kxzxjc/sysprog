#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<stdlib.h>
int main(int argc,char*argv[]){
    if(argc<2){
        printf("Usage: %s <filename>\n",argv[0]);
        return 1;
    }
    
    int ret=0;
    int fdint,fdout;
    /*打开输入输出文件*/
    fdint=open(argv[1],O_RDONLY);
    if(fdint==-1){
        perror("intfile error");
        ret=-1;
        goto out1;
    }
    fdout=open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644);
    if(fdout==-1){
        perror("outfile error");
        ret=-1;
        goto out2;
    }
    char buf[100]={0};
    /*循环读写*/
    while(ret=read(fdint,buf,sizeof(buf))){
        if(ret<0){
            perror("readfile error");
            goto out3;
        }
        ret=write(fdout,buf,sizeof(buf));
        if(ret<0)
        {
            perror("writefile error");
            goto out3;
        }
        /*?没有内存可以写，是不是报错还是返回0*/
    }
out3:
    close(fdout);
out2:
    close(fdint);
out1:
    exit(ret);
}