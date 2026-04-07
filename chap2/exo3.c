#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int test(pid_t* pid);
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
    return 0;
}
/*
    test:fonction qui teste si le programme est père ou fils
    -revois 0 si père
    -renvois 1 si fils
*/
int test(pid_t* pid)
{
    for(int i=0 ; i<5 ; i++)
    {
        if(pid[i]==0)//si le pid est =0 alors ca veut dire que le programme est dens un processus fils alors on renvois 1
        {
            return 1;
        }
    }
    return 0;
}