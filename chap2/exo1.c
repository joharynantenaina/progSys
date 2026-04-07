
/*================ EXO1.C ==================*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

void message(pid_t result);
/*
    main:fonction principale
*/
int main()
{
    pid_t pid_fils;
    pid_fils=fork();
    message(pid_fils);
    return 0; 
}
/*
    message:un fonction qui renvois un message selon son arrgument
    -(-1) erreur
    -(0) entre dans le processus fils
    -(pid) dans le processus père
*/
void message(pid_t result)
{
    if(result==-1)//si result ==-1 il y a un erreur
    {
        printf("il y a une erreur lors du creation du processus fils");
        exit (errno);
    }
    else if(result==0)//si result ==0 le programme est dans le processus fils
    {
        printf("je suis le fils\n");
        exit (1);
    }
    else//sinon le programme est dans le processus père
    {
        printf("je suis le père\n");
        wait(NULL);
    }
}