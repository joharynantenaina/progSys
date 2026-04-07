#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

void message(pid_t pid_fils1 , pid_t pid_fils2);
/*
    main:fonction principale
*/
int main()
{
    pid_t pid_fils1;
    pid_t pid_fils2;
    pid_fils1=fork();
    pid_fils2=fork();
    message(pid_fils1,pid_fils2);
    return 0;
}
/*
    message:un fonction qui renvois un message selon son arrgument
    -(-1 ou -1) erreur
    -(0 et !0) entre dans le processus fils 1
    -(!0 et 0) entre dans le processus fils 2
    -(pid) dans le processus père
*/
void message(pid_t pid_fils1 , pid_t pid_fils2)
{
    if(pid_fils1==-1 || pid_fils2==-1)//si l'un des deux processus ne sont pas créer
    {
        printf("il y a une erreur lors du creation du processus fils\n");
        exit (errno);
    }
    else if(pid_fils1==0 && pid_fils2!=0)//si le pid 1 est ==0 alors le programme est dans le fils 1
    {
        printf("je suis le fils 1\n");
        exit (1);
    }
    else if(pid_fils1!=0 && pid_fils2==0)//si le pid 2 est ==0 alors le programme est dans le fils 2
    {
        printf("je suis le fils 2\n");
        exit (1);
    }
    else if(pid_fils1!=0 && pid_fils2!=0)//sinon si pid 1,2 !=0 alors processus père
    {
        printf("je suis le père\n");
        waitpid(pid_fils1,NULL,0);
        waitpid(pid_fils2,NULL,0);
    }
}