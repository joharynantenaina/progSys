#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

void* recherche(void* tab);
void* initialise_tab(void* nbElem);

typedef struct TypeTableau
{
    int *tab;
    int nbElem;
    int x;
}TypeTableau;

int main()
{
    int valeur_ret , nbElem , result;
    TypeTableau* mon_tab;
    pthread_t thread1;
    pthread_t thread2;

    nbElem=10;
    srand(time(NULL));
    valeur_ret=pthread_create(&thread1,0,initialise_tab,(void*)&nbElem);
    if(valeur_ret!=0)
    {
        printf("erreur lors du creation du thread1\n");
        exit (1);
    }
    pthread_join(thread1,(void*)&mon_tab);
    printf("%d\n",mon_tab->nbElem);
    printf("veuiller entrer un nombre:");
    scanf("%d",&(mon_tab->x));
    valeur_ret=pthread_create(&thread2,0,recherche,(void*)mon_tab);
    if(valeur_ret!=0)
    {
        printf("erreur lors du creation du thread2\n");
        exit (1);
    }
    pthread_join(thread2,(void*)&result);
    for(int i=0 ; i<mon_tab->nbElem ; i++)
    {
        printf("tab[%d]=%d\n",i,mon_tab->tab[i]);
    }
    printf("resultat:%d\n",result);
    return 0;
}

void* initialise_tab(void* nbElem)
{
    TypeTableau* Tab;
    Tab=(TypeTableau*)malloc(sizeof(TypeTableau));
    Tab->nbElem=*((int*)nbElem);
    Tab->tab=malloc(Tab->nbElem*sizeof(int));
    printf("nbelem:%d\n",Tab->nbElem);
    for(int i=0 ; i<Tab->nbElem ; i++)
    {
        Tab->tab[i]=rand()%100;
    }
    pthread_exit((void*)Tab);
}

void* recherche(void* tab)
{
    TypeTableau* mon_tab;
    mon_tab=(TypeTableau*)tab;
    for(int i=0 ; i<mon_tab->nbElem ; i++)
    {
        if(mon_tab->tab[i]==mon_tab->x)
        {
            pthread_exit(1);
        }
    }
    pthread_exit(0);
}
