#include <stdio.h>
#include <unistd.h>

int main()
{
    int n,k;
    printf("entrez n:");
    scanf("%d",&n);
    printf("entrez k:");
    scanf("%d",&k);
    execl("/home/johary/code/prog_sys/chap2/exo6","./exo6",NULL);
    return 0;
}