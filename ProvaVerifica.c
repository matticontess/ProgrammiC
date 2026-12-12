#include "stdlib.h"
#include "stdio.h"
#include "string.h"
/*
Realizzare un programma in linguaggio C che gestisca una lista concatenata di libri in una biblioteca,
utilizzando una lista in cui ogni nodo rappresenti un libro e scrivendo funzioni separate per ciascuna
operazione richiesta, da richiamare attraverso un menu.

Ogni libro è caratterizzato da un codice identificativo,
un titolo (massimo 100 caratteri), un anno di pubblicazione.
Il programma deve permettere all’utente di:
1 - Aggiungere un nuovo libro alla fine della lista ->input
2 - Visualizzare l’intera lista dei libri presenti ->stampa
3 - Visualizzare i libri presenti dato un anno scelto dall'utente -> stampadaanno
4 - Cercare un libro per codice e visualizzarne le informazioni -> ricerca
5 - Cancellare un libro dato il codice liberando la memoria precedentemente occupata ->eliminazione
6 - Liberare la memoria e uscire dal programma. ->uscita (non subroutine)
*/

#define MAX_TITOLO 101

typedef struct
{
    int codiceID;
    char titolo[MAX_TITOLO];
    int annoPubb;
    struct RecLibro *succ;
}RecLibro;

RecLibro *start,*nuovo,*el,*indice;

void InputLibro(int *);

void Stampa();

void StampaDaAnno(int );

void Ricerca(int );

void Eliminazione(int );

void main()
{
    int cont=0,contID=0;
    while(1)
    {
        system("cls");
        printf("---MENU DI SCELTA---\n");
        printf("\n1. Aggiunta di un nuovo libro.");
        printf("\n2. Stampa dell'intera lista dei libri");
        printf("\n3. Stampa dei libri di un anno specifico");
        printf("\n4. Ricerca di un libro");
        printf("\n5. Cancellazione di un libro");
        printf("\n6. USCITA DAL PROGRAMMA");
        printf("\nDigitare il numero corrispondente alla scelta:  ");
        int scelta;
        scanf("%d",&scelta);
        while(scelta<1||scelta>6)
        {
            printf("\nERRORE! Scelta inesistente nel menu.\nReinserire:  ");
            scanf("%d",&scelta);
        }
        switch(scelta)
        {
            case 1:
                nuovo=(RecLibro *)malloc(sizeof(RecLibro));
                InputLibro(&contID);
                contID++;
                cont++;
                break;
            case 2:
                if (cont!=0)
                {
                    indice=start;
                    for(int i=0;i<cont;i++)
                    {
                        Stampa();
                        if (indice->succ!=NULL)
                        indice=indice->succ;
                        printf("\n\n\n");
                    }
                }
                else
                    printf("\nNessun libro inserito.\n\n");
                system("pause");
                break;
            case 3:
                if (cont!=0)
                {
                    indice=start;
                    StampaDaAnno(cont);
                }
                else
                    printf("\nNessun libro inserito.\n\n");
                system("pause");
                break;
            case 4:
                indice=start;
                Ricerca(cont);
                break;
            case 5:
                if (cont!=0)
                {
                    indice=start;
                    el=start->succ;
                    Eliminazione(&cont);
                    cont--;
                }
                else
                {
                    printf("\nNessun libro inserito.\n\n");
                    printf("\n\n");
                }
                system("pause");
                break;
            default:
                free(start);
                free(indice);
                free(el);
                free(nuovo);
                exit(1);
        }
    }
}

void InputLibro(int *cont)
{
    nuovo->codiceID=*cont+1;
    printf("\nTitolo:  ");
    fflush(stdin);
    gets(nuovo->titolo);
    printf("\nAnno di pubblicazione:  ");
    scanf("%d",&nuovo->annoPubb);
    while(nuovo->annoPubb<0)
    {
        printf("\nERRORE! L'anno di pubblicazione non può essere negativo.\nReinserire:  ");
        scanf("%d",&nuovo->annoPubb);
    }
    if (*cont==0)
    {
        start=nuovo;
        el=nuovo;
        start->succ=NULL;
    }
    else
    {
        el->succ=nuovo;
        el=nuovo;
        el->succ=NULL;
    }
}

void Stampa()
{
    printf("\nNumero identificativo: %d",indice->codiceID );
    printf("\nTitolo:  %s",indice->titolo);
    printf("\nAnno di pubblicazione:  %d",indice->annoPubb);
}

void StampaDaAnno(int cont)
{
    printf("\nInserire l'anno di pubblicazione dei libri da cercare:  ");
    int anno;
    scanf("%d",&anno);
    while(anno<0)
    {
        printf("\nERRORE! L'anno di pubblicazione non puo' essere negativo.\nReinserire:  ");
        scanf("%d",&anno);
    }
    int risult=0;
    for(int i=0;i<cont;i++)
    {
        if (indice->annoPubb==anno)
        {
            Stampa();
            printf("\n\n");
            risult++;
        }
        indice=indice->succ;
    }
    if(risult==0)
        printf("\nNessun libro trovato.\n");
}

void Ricerca(int cont)
{
    if (cont != 0)
    {
        printf("\nCodici identificativi disponibili: ");
        for(int i=0;i<cont;i++)
        {
            printf("%d ",i+1);
        }
        printf("\nInserire il codice identificativo: ");
        int cod;
        scanf("%d",&cod);
        while(cod<1||cod>cont)
        {
            printf("\nERRORE! Nessun libro presente con il codice inserito.\nReinserire:  ");
            scanf("%d",&cod);
        }
        for (int i=0;i<cont;i++)
        {
            if(indice->codiceID==cod)
                Stampa();
            indice=indice->succ;
        }
    }
    else
        printf("\nNessun libro inserito.\n\n");
    printf("\n\n");
    system("pause");

}

void Eliminazione(int cont)
{
    printf("\nCodici identificativi disponibili: ");
    for(int i=0;i<cont;i++)
    {
        printf("%d ",i+1);
    }
    printf("\nInserire il codice identificativo: ");
    int cod;
    scanf("%d",&cod);
    while(cod<1||cod>cont)
    {
        printf("\nERRORE! Nessun libro presente con il codice inserito.\nReinserire:  ");
        scanf("%d",&cod);
    }
    if (cod==1)
    {
        start=start->succ;
        free(indice);
        indice=start;
    }
    else
    {
        el=start;
        indice=start->succ;
        for (int i=0;i<cont;i++)
        {
            if(cod==indice->codiceID)
            {
                el->succ=indice->succ;
                free(el);
                break;
            }
            else
            {
                el=indice;
                indice=indice->succ;
            }
        }
    }
    cont--;
}

