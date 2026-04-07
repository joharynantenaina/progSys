#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int test(pid_t* pid);
void message(pid_t* pid , int nbPidFils);
/*
    main:fonction principale
*/
int main()
{
    pid_t pid_fils[5]={1,1,1,1,1};//on initialise les pid_fils pour bien etre sur de leur valeur initial avant fork()
    for(int i=0 ; i<5 ; i++)
    {
        if(test(pid_fils))//on passe tout les pid_fils pour le test et si test ==1 alors break
        {
            break;
        }
        pid_fils[i]=fork();//crée les 5 processus fils via for
    }
    message(pid_fils,5);
    return 0;
}
/*
    test:fonction qui teste si le programme est père ou fils ou erreur
    -revois 0 si père
    -renvois 1 si fils
    -renvois -1 s'il y a un -1 parmis les pid
*/
int test(pid_t* pid)
{
    for(int i=0 ; i<5 ; i++)
    {
        if(pid[i]==0)//si le pid est =0 alors ca veut dire que le programme est dens un processus fils alors on renvois 1
        {
            return 1;
        }
        else if(pid[i]==-1)
        {
            return -1;
        }
    }
    return 0;
}
/*
    message:un fonction qui renvois un message selon son arrgument
    -(-1) erreur
    -(0i)for i=0->5 entre dans le processus fils i
    -(!0i) dans le processus père
*/
void message(pid_t* pid , int nbPidFils)
{
    if(test(pid))
    {
        for(int i=0 ; i<nbPidFils ; i++)
        {
            if(pid[i]==0)
            {
                printf("je suis fils %d\n",i+1);
                exit (0);
            }
            if(pid[i]==0)
            {
                printf("il y a une erreur lors du creation du processus fils\n");
                exit (errno);
            }
        }
    }
    else
    {
        printf("je suis le père\n");
        wait(NULL);
    }

}