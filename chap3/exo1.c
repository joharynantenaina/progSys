#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc , char *argv[])
{
    int somme=0;//variable qui contiendra la somme des arguments
    if(argc!=3)
    {
        printf("les arguments doivent etre 2!!!\n");
        return 0;
    }
    for(int i=1 ; i<argc ; i++)
    {
        somme+=atoi(argv[i]);//converti les arrguments en int et fait l'addition
    }
    printf("%s+%s=%d\n",argv[1],argv[2],somme);
    return 0;
}