#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

int main(int argc , char *argv[])
{
    DIR *dir;
    struct dirent *contenue;
    struct stat stat_fic;
    for(int i=1 ; i<argc ; i++)
    {
        dir=opendir(argv[i]);//ouverture du repertoire
        if(dir==NULL)//test s'il est ouvert
        {
            printf("erreur lors de l'ouverture de %s\n",argv[i]);
            exit (1);
        }
        printf("CONTENUE DE %s:\n",argv[i]);
        while((contenue=readdir(dir))!=NULL)//lecture de ces contenue
        {
            char *fichier_path;
            fichier_path=malloc( (strlen(contenue->d_name) + strlen(argv[i])) * sizeof(char));//allocation du fichier_path
            sprintf(fichier_path,"%s/%s",argv[i],contenue->d_name);//ecriture du path du fichier
            if(stat(fichier_path,&stat_fic)!=0)//recupère les information et fait le test
            {
                printf("problem lors du recuperation des informations sur le fichier %s\n",contenue->d_name);
                continue;//fait un saut aux prochaine fichier
            }
            if(S_ISREG(stat_fic.st_mode))//teste si le fichier est un fichier ordinaire
            {
                if(stat_fic.st_size>1024)//teste si le fichier a un taille superieur a 1(1024 octets) Mo
                {
                    printf("nom:%s\ntaille:%ldMo\nUID propriétaire:%d\n",contenue->d_name,stat_fic.st_size/1024,stat_fic.st_uid);
                    printf("===============================================\n");
                }
            }
            free(fichier_path);
        }
    }
    return 0;
}