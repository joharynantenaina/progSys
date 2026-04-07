#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <time.h>

void traitement(pid_t pid_fils1 , pid_t pid_fils2);
/*
    main:fonction principale
*/
int main()
{
    pid_t pid_fils1;//initialisation des deux pid_fils pour le test afin d'obtenir le temps du debut
    pid_t pid_fils2;
    srand(time(NULL));
    pid_fils1=fork();
    pid_fils2=fork();
    traitement(pid_fils1,pid_fils2);
    return 0;
}
/*
    traitement:fonction qui fait le decompte du temps pour chaque processus
    -recois le pid des deux fils
*/
void traitement(pid_t pid_fils1 , pid_t pid_fils2)
{
    int second;
    if(pid_fils1==-1 || pid_fils2==-1)//si l'un des deux processus ne sont pas créer
    {
        printf("il y a une erreur lors du creation du processus fils\n");
        exit (errno);
    }
    else if(pid_fils1==0 && pid_fils2!=0)//si le pid 1 est ==0 alors le programme est dans le fils 1
    {
        second=(rand()%10)+1;//chiffre randum de 1->10
        sleep(second);
        printf("%d\n",second);
        exit (second);
    }
    else if(pid_fils1!=0 && pid_fils2==0)//si le pid 2 est ==0 alors le programme est dans le fils 2
    {
        second=(rand()%10)+1;//chiffre randum de 1->10
        sleep(second);
        printf("%d\n",second);
        exit (second);
    }
    else if(pid_fils1!=0 && pid_fils2!=0)
    {
        int temps_1;//le temps de chaque processus
        int temps_2;
        waitpid(pid_fils1,&temps_1,0);
        waitpid(pid_fils2,&temps_2,0);
        printf("temps d'execution:%ds\n" ,WEXITSTATUS(temps_1)+WEXITSTATUS(temps_2));
    }
}