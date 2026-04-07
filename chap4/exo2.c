#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
#include <errno.h>
#include <string.h>

int recherche(char* mot, FILE* fichier);
void action(pid_t pid_fils , int* descripteur1 , int* descripteur2);

int main()
{
    pid_t pid_fils;
    int descripteur1[2],descripteur2[2];
    if(pipe(descripteur1)!=0 || pipe(descripteur2)!=0)//creation des deux tube
    {
        printf("erreur lors du creation des pipe\n");
        exit (1);
    }
    pid_fils=fork();//creation du processus fils
    action(pid_fils,descripteur1,descripteur2);
    return 0;
}

/*
    action:fonction qui fait tout les actions(echange,lecture,ecriture,...)
    -parametre:le pid_fils,les deux descripteur du tube
*/
void action(pid_t pid_fils , int* descripteur1 , int* descripteur2)
{
    if(pid_fils==-1)
    {
        printf("erreur lors da la creation du processus\n");
        exit (errno);
    }
    else if (pid_fils==0)
    {
        char mot[50];
        int result;
        printf("saisis le mot a rechercher dans texte.txt:");
        fgets(mot,50,stdin);
        mot[strlen(mot)-1]='\0';//enleve l' \n a la fin du mot
        close(descripteur1[0]);//fermature du sortie du tube1
        write(descripteur1[1],mot,sizeof(mot));//envois du mot via tube1 vers processus père
        dup2(descripteur1[0], STDIN_FILENO);//on lie la sortie du tube avec l'entrée standard
        close(descripteur2[1]);//fermature du sortie du tube2
        read(descripteur2[0],&result,sizeof(result));//recois le resultat via tube2 venant processus père
        printf("resultat:%d\n",result);
        exit (1);
    }
    else
    {
        char mot[256];
        int result;
        FILE* fichier;

        fichier=fopen("texte.txt","r");
        if(fichier!=NULL)
        {
            close(descripteur1[1]);
            scanf("%s",mot);//lecture du mot dans l'entrée standard apres liaisons du pipe 1 avec stdout
            result=recherche(mot,fichier);
            close(descripteur2[0]);
            write(descripteur2[1],&result,sizeof(result));
        }
        else
        {
            printf("erreur lors de l'ouverture du fichier");
        }
        wait (NULL);
    }
}

/*
    recherche:fonction qui recherche le mot dans le fichier
    -parametre:le mot et le fichier
    -renvois: 1 si trouver, 0 si non
*/
int recherche(char* mot, FILE* fichier)
{
    char chaine[256],mot_chaine[256];
    while(fgets(chaine,256,fichier)!=NULL)
    {
        int i=0;
        while(chaine[i]!='\n' && chaine[i]!='\0')
        {
            int j=0;
            //copie chaque mot du ligne dans mot_chaine
            while(chaine[i]!=' ' && chaine[i]!='\n' && chaine[i]!='\0')
            {
                mot_chaine[j]=chaine[i];
                j++;
                i++;
                mot_chaine[j]='\0';
            }
            //compare les deux chaine
            if(strcmp(mot_chaine,mot)==0)
            {
                return 1;
            }
            i++;
        }
    }
    return 0;
}