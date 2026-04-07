#include <stdio.h>
#include <unistd.h>

int main(int argc , char *argv[])
{
    if(argc!=2)//test si le nombre d'argument est normal
    {
        printf("l'argument doit etre 1!!!\n");
        return 0;
    }
    execlp("cp","cp","-R",".",argv[1],NULL);
    return 0;
}