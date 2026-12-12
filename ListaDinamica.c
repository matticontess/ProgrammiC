#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#define LMAX 50
typedef struct  //definizione tipo struct Arg
{
    char parola[LMAX];
    int pagina;
    struct Arg *succ; //arg --> argomento (voce) dell'indice
}Arg;

Arg *inizio, *nuovo,*el, *prec,*prox;
int cont=0; //variabile che conta le struct, comoda poi nella stampa per usare un for

void Input()
{
    nuovo=(Arg *)malloc(sizeof(Arg));
    printf("\nParola:  ");
    fflush(stdin);
    gets(nuovo->parola);
    printf("\nPagina:  ");
    scanf("%d",&nuovo->pagina);
    while (nuovo->pagina<1)
    {
        printf("\nERRORE! Il numero di pagina deve essere maggiore di 0.\nReinserire:  ");
        scanf("%d",&nuovo->pagina);
    }
    if(cont==0)
    {
        inizio=nuovo;
        nuovo->succ=NULL;
    }
    else if(cont==1)
    {
        if (strcmp(inizio->parola,nuovo->parola)<=0)
        {
            inizio->succ=nuovo;
            nuovo->succ=NULL;
            prec=inizio;
            prox=nuovo;
        }
        else
        {
            prox=nuovo;
            nuovo->succ=inizio;
            inizio=nuovo;
        }
    }
    else
    {
        for (int i=0;i<cont&&prox->succ!=NULL;i++)
        {
            if (strcmp(prec->parola,nuovo->parola)<=0&&strcmp(prox->parola,nuovo->parola)>0)
            {
                nuovo->succ=prox;
                prec->succ=nuovo;
            }
            else
            {
                prec=prox;
                prox=prox->succ;
            }
        }

    }
    cont++;
}

void Output()
{
    Arg *indice=inizio;
    for(int i = 0;i<cont && indice->succ!=NULL;i++)
    {
        printf("\n%s      %d",indice->parola,indice->pagina);
        indice=indice->succ;
    }
}

void Rimozione()
{

}

void main()
{
    for(int i=0;i<3;i++)
        Input();
    Output();
}
