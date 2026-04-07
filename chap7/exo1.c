#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <setjmp.h>
#include <sys/types.h>

void action(pid_t pid);

int main()
{
    pid_t pid_fils;
    pid_fils=fork();
    action(pid_fils);
    return 0;
}
/*
    action:fontion qui fait tout les ations
    -recois la valeur retourner par fork
    -renvois rien
*/
void action(pid_t pid)
{
    char rep;
    if(pid==-1)
    {
        printf("erreur de creation du processus fils\n");
        exit (1);
    }
    else if(pid==0)
    {
        while(1)//calcul sans fin du processu fils
        {
            
        }
        exit (0);
    }
    else
    {
        do
        {            
            printf("la touche 's', le processus père endort son ﬁls.\n");
            printf("la touche 'r', le processus père redémare son ﬁls.\n");
            printf("la touche 'q', le processus pére tue son ﬁls avant de se terminer.\n");
            printf(":");
            switch (rep=getchar())
            {
                case 's':
                    kill(pid,SIGSTOP);//envoi du signal de pause
                    printf("%d le fils stop le calcul\n\n\n",pid);
                    break;
                
                case 'r':
                    kill(pid,SIGCONT);//envoi du signal de reprise
                    printf("%d le fils reprend le calcul\n\n\n",pid);
                    break;

                case 'q':
                    kill(pid,SIGKILL);//envoi du signal arret
                    printf("processus fils tuée\n");
                    break;

                default:
                    break;
            }
            getchar();//vide le buffer
        } while (rep!='q');
        wait (NULL);
    }
}