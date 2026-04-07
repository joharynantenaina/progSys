#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* fthread(void* arg);

int main()
{
    int tab_int[]={1,2,3,4,5,6,7};
    int valeur_ret;
    pthread_t mon_thread;
    valeur_ret=pthread_create(&mon_thread,0,fthread,(void*)tab_int);//creation du thread
    if(valeur_ret!=0)
    {
        printf("erreur lors de la cretions du thread\n");
        exit (1);
    }
    pthread_join(mon_thread,NULL);
    return 0;
}
/*
    fthread:fonction qui s'execute dans le thread
*/
void* fthread(void* arg)
{
    int *tab;
    tab=(int*)arg;
    for(int i=0 ; i<7 ; i++)
    {
        printf("tab[%d]=%d\n",i,tab[i]);
    }
    pthread_exit (NULL);
}