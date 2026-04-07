#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>

int main()
{
    int nb;
    char *fichier="/tmp/entier.txt";
    FILE* fp;
    printf("veuiller saisir un nombre:");
    scanf("%d",&nb);
    fp=fopen(fichier,"w");
    if(fp==NULL)
    {
        printf("erreur lors de l'ouverture du fichier\n");
        exit (1);
    }
    fprintf(fp,"%d",nb);
    return SIGUSR1;
}