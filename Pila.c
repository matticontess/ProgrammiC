/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma gestisce una pila collegata di piatti. Ogni nodo contiene
 * il numero identificativo di un piatto e un puntatore al piatto sottostante.
 * Dal menu è possibile inserire un piatto in cima alla pila, rimuovere quello
 * in cima e visualizzare tutti i piatti dall'alto verso il basso.
 *
 * La pila segue la regola LIFO (Last In, First Out): l'ultimo piatto inserito
 * è il primo a essere rimosso. I nodi non occupano necessariamente celle
 * consecutive in memoria: ciascuno contiene l'indirizzo del nodo successivo.
 * malloc alloca dinamicamente i nodi, mentre free libera la memoria quando
 * i nodi non sono più necessari.
 */
#include "stdio.h"
#include "stdlib.h"

/* Nodo della pila: identifica un piatto e collega il nodo sottostante. */
typedef struct RecPiatti
{
    int num_piatt;                 // Numero identificativo del piatto
    struct RecPiatti *succ;        // Puntatore al piatto sottostante
} RecPiatti;

/* Puntatori di lavoro usati durante inserimento ed eliminazione. */
RecPiatti *piatto, *elem;

/* Sentinella della pila: next punta alla cima, oppure è NULL se è vuota. */
typedef struct
{
    RecPiatti *next;
} RecPila;

RecPila *pila;


/* Alloca la sentinella e inizializza la pila vuota. */
void CreaPila()
{
    pila = (RecPila *)malloc(sizeof(RecPila));

    if (pila == NULL)
    {
        printf("\nErrore di allocazione della memoria.\n");
        exit(1);
    }

    pila->next = NULL;
}

/* Inserisce un piatto in cima, assegnandogli il numero corrente. */
void NuovoElemento(int *cont)
{
    piatto = (RecPiatti *)malloc(sizeof(RecPiatti));

    if (piatto == NULL)
    {
        printf("\nErrore di allocazione della memoria.\n");
        return;
    }

    piatto->num_piatt = *cont;
    (*cont)++;                     // Prepara il numero per il prossimo piatto

    piatto->succ = pila->next;     // Collega il nuovo nodo alla vecchia cima
    pila->next = piatto;           // Il nuovo nodo diventa la cima della pila
    elem = piatto;                 // Memorizza il puntatore al nodo inserito

    printf("\nPiatto inserito.\n\n");
}

/* Rimuove dalla cima il piatto presente e libera la memoria del nodo. */
void EliminaElemento()
{
    RecPiatti *da_eliminare;

    if (pila->next == NULL)
    {
        printf("\nLa pila e' vuota: nessun piatto da eliminare.\n");
        return;
    }

    da_eliminare = pila->next;
    pila->next = da_eliminare->succ;

    if (elem == da_eliminare)
    {
        elem = pila->next;         // Aggiorna il puntatore dopo la rimozione
    }

    free(da_eliminare);            // Libera la memoria del nodo eliminato
    printf("\nPiatto eliminato.\n");
}

/* Stampa i piatti dalla cima verso il fondo senza modificare la pila. */
void StampaElementi()
{
    RecPiatti *indice = pila->next;

    if (indice == NULL)
    {
        printf("\nLa pila e' vuota.\n");
        return;
    }

    while (indice != NULL)
    {
        printf("\nPiatto n.%d", indice->num_piatt);
        indice = indice->succ;
    }
}

int main()
{

    CreaPila();                    // Crea e inizializza la pila vuota
    int cont = 1;                  // Contatore dei numeri dei piatti

    while (1)
    {
        system("cls");
        printf("*** MENU DI SCELTA ***");
        printf("\n1 - Inserimento nuovo piatto");
        printf("\n2 - Eliminazione piatto dalla pila");
        printf("\n3 - Stampa di tutta la pila");
        printf("\n4 - USCITA DAL PROGRAMMA");
        printf("\nDigitare il numero corrispondente alla scelta: ");

        int scelta;
        scanf("%d", &scelta);

        while (scelta < 1 || scelta > 4)
        {
            printf("\nERRORE! Scelta non presente nel menu.\nReinserire: ");
            scanf("%d", &scelta);
        }

        switch (scelta)
        {
            case 1:
                NuovoElemento(&cont);
                system("pause");
                break;

            case 2:
                EliminaElemento();
                system("pause");
                break;

            case 3:
                StampaElementi();
                system("pause");
                break;

            default:
                if (pila != NULL)
                {
                    /* Libera tutti i nodi e la sentinella prima di uscire. */
                    while (pila->next != NULL)
                    {
                        EliminaElemento();
                    }
                    free(pila);
                }
                exit(0);
        }
    }
}
