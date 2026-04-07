#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

int main()
{
    int fd,taille;
    FILE* fp;
    int* tab;
    char* fichier="tabFic";
 
    printf("entrer la taille du tableaux:");
    scanf("%d",&taille);
    tab=malloc(taille*sizeof(int));
    for (int i=0 ; i<taille; i++)
    {
        printf("tableau N°%d:",i+1);
        scanf("%d",tab+i);
    }
    fd=open(fichier,O_CREAT | O_WRONLY,0624);//creation du fichier avec permission -rw--w-r--
    fp=fdopen(fd,"w");
    if(fp==NULL)//teste si le fichier a bien été ouvert
    {
        printf("ouverture du fichier failed\n");
        exit (1);
    }
    for(int i=0 ; i<taille ; i++)
    {
        fprintf(fp,"%i ",tab[i]);
    }
    pclose(fp);
    return 0;   
}