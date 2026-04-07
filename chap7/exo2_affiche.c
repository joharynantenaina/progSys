#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void affichage(int sig);

int main()
{
    struct sigaction action;
    action.sa_handler=affichage;
    sigemptyset(&action.sa_mask);
    action.sa_flags=0;
    if(sigaction(SIGINT, &action, NULL) != 0)
    {
        fprintf(stderr, "Erreur sigaction\n");
        exit(1);
    }
    sleep(1000);
    return 0;
}
void affichage(int sig)
{
    int nb;
    FILE* fp;
    char *fichier="/tmp/entier.txt";
    if(sig == SIGUSR1)
    {
        fp=fopen(fichier,"r");
        if(fp==NULL)
        {
            printf("erreur lors de l'ouverture du fichier\n");
            exit (1);
        }
        fscanf(fp,"%d",&nb);
        printf("%d\n",nb);
    }
    exit (1);
}