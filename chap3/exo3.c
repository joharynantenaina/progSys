#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main ()
{
    char fichier[50];
    printf("entrez le nom du fichier à ouvrir:");
    fgets(fichier,50,stdin);//prend le nom du fichier a ouvrir avec emacs
    fichier[strlen(fichier)-1]='\0';//pour enlever l' \n dans le chaine
    execl("/usr/bin/emacs","emacs",fichier,NULL);//ouvre le fichier avec emacs
    return 0;
}