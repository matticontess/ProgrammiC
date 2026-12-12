#include "stdio.h"
#include "stdlib.h"

typedef struct
{
    int num_piatt;
    struct RecPiatti *succ;
}RecPiatti;

RecPiatti *piatto, *elem;

typedef struct
{
    RecPiatti *next;
}RecPila;

RecPila *pila;


void CreaPila()
{
    pila=(RecPila *)malloc(sizeof(RecPila));
    pila->next=NULL;
}

void NuovoElemento(int *cont)
{
    piatto=(RecPiatti *)malloc(sizeof(RecPiatti));
    piatto->num_piatt=*cont++;
    printf("\nPiatto inserito.\n\n");
    elem=piatto;
    piatto->succ=pila->next;
    pila->next=piatto;

}
void EliminaElemento()
{
    pila->next=elem->succ;
    printf("\nPiatto eliminato.\n");
}

void StampaElementi() //chiedere a prof
{
    RecPiatti *indice=elem;
    while (indice!=NULL)
    {
        printf("\nPiatto n.%d ",indice->num_piatt);
        indice=indice->succ;
    }
}

void main()
{
    CreaPila();
    int cont=1;
    while (1)
    {
        system("cls");
        printf("***MENU DI SCELTA***");
        printf("\n1 - Inserimento nuovo piatto");
        printf("\n2 - Eliminazione piatto dalla pila");
        printf("\n3 - Stampa di tutta la pila");
        printf("\n4 - USCITA DAL PROGAMMA");
        printf("\nDigitare il numero corrispondente alla scelta:  ");
        int scelta;
        scanf("%d",&scelta);
        while (scelta<1 || scelta>4)
        {
            printf("\nERRORE! Scelta non presente nel menu.\nReinserire:  ");
            scanf("%d",&scelta);
        }
        switch(scelta)
        {
            case 1:
                NuovoElemento(&cont);
                system("pause");
                break;
            case 2:
                EliminaElemento(cont);
                system("pause");
                break;
            case 3:
                StampaElementi();
                system("pause");
                break;
            default:
                exit (0);
        }
    }
}
