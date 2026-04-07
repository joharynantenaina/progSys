#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char fichier[50];
    char cmd[100];
    while(1)
    {
        printf("entrez le nom du repertoire destination ou 'la touche entrer' pour quiter:");
        fgets(fichier,50,stdin);
        if(strcmp(fichier,"\n")==0)//lorsque l'utilisateur tape juste entrer, le programme se termine
        {
            return 0;
        }
        fichier[strlen(fichier)-1]='\0';//pour enlever l' \n dans le chaine
        sprintf(cmd,"cp -r . %s",fichier);//ecriture de tout les commande dans cmd pour le passer a la fonction system
        system(cmd);//execution du commande 
        printf("repertoire copier dans %s avec succes\n",fichier);
    }
}