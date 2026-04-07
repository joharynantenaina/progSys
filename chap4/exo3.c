#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/types.h>

void action(pid_t pid_fils , int* descripteur);

int main()
{
    pid_t pid_fils;
    int descripteur[2];
    if(pipe(descripteur)!=0)//creation des deux tube
    {
        printf("erreur lors du creation des pipe\n");
        exit (1);
    }
    pid_fils=fork();//creation du processus fils
    action(pid_fils,descripteur);
    return 0;
}
void action(pid_t pid_fils , int* descripteur)
{
    char chaine1[50];
    char* message="le message pour le fils";
    if(pid_fils==-1)
    {
        printf("erreur lors du creation du processus\n");
        exit (errno);
    }
    else if(pid_fils==0)
    {
        char *arg[3];
        close(descripteur[1]);
        read(descripteur[0],chaine1,50);
        arg[0]="progFils";
        arg[1]=chaine1;
        arg[2]=NULL;
        execv("/home/johary/code/prog_sys/chap4/progFils",arg);
        exit (1);
    }
    else
    {
        close(descripteur[0]);
        write(descripteur[1],message,strlen(message)+1);
        wait (NULL);
    }
}