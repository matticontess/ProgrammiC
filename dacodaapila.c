/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma legge N numeri e li inserisce in una coda rappresentata
 * tramite una lista collegata. In seguito sposta gli stessi nodi in una pila,
 * invertendone l'ordine, e stampa sia l'ordine iniziale sia quello invertito.
 *
 * Ogni nodo contiene un numero e l'indirizzo del nodo successivo. I nodi
 * vengono creati dinamicamente con malloc e liberati con free al termine.
 */
#include <stdio.h>
#include <stdlib.h>

/* Definizione del nodo che contiene un numero e il collegamento successivo. */
typedef struct RecNumeri
{
    int num;
    struct RecNumeri *succ;
} RecNumeri;

/* Puntatori usati per gestire la coda e la pila. */
RecNumeri *start = NULL, *nuovo = NULL, *coda = NULL;
RecNumeri *elPila = NULL, *finePila = NULL;

/* Inserisce N numeri nella coda. */
void Input(int N)
{
    for (int i = 0; i < N; i++)
    {
        nuovo = malloc(sizeof(RecNumeri));
        if (nuovo == NULL)
        {
            printf("\nAllocazione non riuscita.\n");
            exit(EXIT_FAILURE);
        }

        printf("\nInserire il numero:  ");
        if (scanf("%d", &nuovo->num) != 1)
        {
            printf("\nValore non valido.\n");
            free(nuovo);
            exit(EXIT_FAILURE);
        }
        nuovo->succ = NULL;

        /* Il primo elemento diventa la testa della coda. */
        if (start == NULL)
        {
            start = nuovo;
            coda = nuovo;
        }
        else
        {
            coda->succ = nuovo;
            coda = nuovo;
        }
    }
}

/* Stampa gli elementi partendo dalla testa della lista. */
void StampaCoda(int N)
{
    printf("\nNumeri presenti nella lista: \n");
    RecNumeri *indice = start;

    for (int i = 0; i < N && indice != NULL; i++)
    {
        printf("\n\tEl n.%d: %d\n", i + 1, indice->num);
        indice = indice->succ;
    }
}

/* Sposta i nodi dalla coda alla pila, invertendone l'ordine. */
void Spostamento(int N)
{
    RecNumeri *indice = start;
    elPila = NULL;

    /* Il vecchio ultimo elemento diventerà il fondo della pila. */
    finePila = coda;

    for (int i = 0; i < N && indice != NULL; i++)
    {
        RecNumeri *successivo = indice->succ;
        indice->succ = elPila;
        elPila = indice;
        indice = successivo;
    }

    /* La testa della lista coincide ora con la cima della pila. */
    start = elPila;
    coda = finePila;
}

int main(void)
{
    int N;

    printf("\nInserire il numero di elementi: ");
    if (scanf("%d", &N) != 1)
    {
        printf("\nValore non valido.\n");
        return EXIT_FAILURE;
    }

    while (N < 1)
    {
        printf("\nERRORE! Il numero di elementi deve essere maggiore o uguale ad 1.\nReinserire:  ");
        if (scanf("%d", &N) != 1)
        {
            printf("\nValore non valido.\n");
            return EXIT_FAILURE;
        }
    }

    Input(N);
    printf("\n--- Ordine di inserimento (coda) ---\n");
    StampaCoda(N);
    Spostamento(N);
    printf("\n--- Ordine invertito (pila) ---\n");
    StampaCoda(N);

    /* Libera i nodi allocati prima di terminare il programma. */
    while (start != NULL)
    {
        RecNumeri *successivo = start->succ;
        free(start);
        start = successivo;
    }

    /* Mantiene aperta la finestra della console fino a quando l'utente
       preme Invio, così i risultati restano visibili anche in esecuzione
       avviata con doppio clic. */
    printf("\nPremere Invio per terminare...");
    int carattere;
    while ((carattere = getchar()) != '\n' && carattere != EOF)
    {
        /* Consuma l'Invio rimasto dopo l'ultimo scanf. */
    }
    getchar();

    return EXIT_SUCCESS;
}