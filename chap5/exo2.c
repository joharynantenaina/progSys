#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

void* fthread(void* arg);

int main()
{
    int valeur_ret;
    int* tab;
    pthread_t mon_thread;

    srand(time(NULL));//initialisation de la creation des nombres randum
    valeur_ret=pthread_create(&mon_thread,0,fthread,(void*)NULL);//creation du thread
    if(valeur_ret!=0)
    {
        printf("erreur lors de la cretions du thread\n");
        exit (1);
    }
    pthread_join(mon_thread,(void*)&tab);//recuperation des valuer retourner du thread
    for(int i=0 ; i<10 ; i++)
    {
        printf("tab[%d]=%d\n",i,tab[i]);
    }
    return 0;
}
/*
    fthread:fonction qui s'execute dans le thread
*/
void* fthread(void* arg)
{
    int *tab;
    tab=malloc(10*sizeof(int));//allocation du tableau
    for(int i=0 ; i<10 ; i++)
    {
        tab[i]=rand()%100;//initialisation entre 0->99 des chaque tableau
    }
    pthread_exit ((void*)tab);//renvois le tableau
}