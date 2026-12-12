/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma gestisce una lista concatenata di libri. Ogni nodo contiene
 * il codice identificativo, il titolo, l'anno di pubblicazione e un puntatore
 * al libro successivo. Dal menu è possibile aggiungere libri in fondo alla
 * lista, visualizzarli tutti o cercarli per anno o codice, ed eliminare un
 * libro specifico.
 *
 * I nodi della lista non occupano necessariamente celle consecutive in
 * memoria: ciascuno contiene l'indirizzo del nodo successivo. malloc alloca
 * dinamicamente i nodi, mentre free libera la memoria quando un libro viene
 * eliminato o quando il programma termina.
 */

#include "stdlib.h"
#include "stdio.h"
#include "string.h"

/* Dimensione massima del titolo: 100 caratteri più il terminatore '\0'. */
#define MAX_TITOLO 101

/* Struttura che rappresenta un singolo libro della lista. */
typedef struct RecLibro
{
    int codiceID;                 /* Codice identificativo del libro. */
    char titolo[MAX_TITOLO];      /* Titolo del libro. */
    int annoPubb;                 /* Anno di pubblicazione. */
    struct RecLibro *succ;        /* Puntatore al libro successivo. */
} RecLibro;

/* Puntatore al primo libro della lista; NULL indica una lista vuota. */
RecLibro *start = NULL;

/*
 * leggiIntero
 * Serve a leggere un numero intero da tastiera.
 * Il ciclo svuota il buffer di input eliminando eventuali caratteri extra.
 */
void leggiIntero(const char *messaggio, int *valore)
{
    printf("%s", messaggio);
    scanf("%d", valore);

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/*
 * leggiTitolo
 * Legge il titolo usando fgets, in modo da poter inserire anche spazi.
 * Elimina il carattere 'a capo' finale, se presente.
 */
void leggiTitolo(char *titolo)
{
    printf("\nTitolo:  ");
    if (fgets(titolo, MAX_TITOLO, stdin) != NULL)
    {
        size_t lunghezza = strlen(titolo);
        if (lunghezza > 0 && titolo[lunghezza - 1] == '\n')
            titolo[lunghezza - 1] = '\0';
        else
        {
            /* Se il titolo supera la dimensione prevista, svuota il buffer. */
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }
    }
}

/*
 * AggiungiLibro
 * Crea un nuovo nodo, lo inizializza e lo aggiunge alla fine della lista.
 */
void AggiungiLibro(int *numeroLibri, int *prossimoCodice)
{
    /* Allocazione dinamica della memoria necessaria per il nuovo libro. */
    RecLibro *nuovo = (RecLibro *)malloc(sizeof(RecLibro));
    if (nuovo == NULL)
    {
        printf("Errore: memoria insufficiente.\n");
        return;
    }

    /* Il codice viene assegnato automaticamente e non viene più riutilizzato. */
    nuovo->codiceID = (*prossimoCodice)++;
    leggiTitolo(nuovo->titolo);

    /* Lettura dell'anno con controllo: l'anno non può essere negativo. */
    leggiIntero("\nAnno di pubblicazione:  ", &nuovo->annoPubb);
    while (nuovo->annoPubb < 0)
    {
        leggiIntero("\nERRORE! L'anno non puo' essere negativo. Reinserire:  ", &nuovo->annoPubb);
    }
    nuovo->succ = NULL;

    if (start == NULL)
    {
        /* Primo caso: la lista è vuota, quindi il nuovo libro è la testa. */
        start = nuovo;
    }
    else
    {
        /* Secondo caso: si arriva all'ultimo nodo e si collega il nuovo libro. */
        RecLibro *corrente = start;
        while (corrente->succ != NULL)
            corrente = corrente->succ;
        corrente->succ = nuovo;
    }

    /* Aggiorna il numero totale dei libri presenti. */
    (*numeroLibri)++;
}

/*
 * StampaLibro
 * Visualizza i dati di un solo libro ricevuto come parametro.
 */
void StampaLibro(const RecLibro *libro)
{
    printf("\nNumero identificativo: %d", libro->codiceID);
    printf("\nTitolo:  %s", libro->titolo);
    printf("\nAnno di pubblicazione:  %d", libro->annoPubb);
}

/*
 * StampaTutti
 * Scorre tutti i nodi della lista e stampa le informazioni di ogni libro.
 */
void StampaTutti(int numeroLibri)
{
    if (numeroLibri == 0)
    {
        printf("\nNessun libro inserito.\n\n");
        return;
    }

    RecLibro *corrente = start;
    while (corrente != NULL)
    {
        StampaLibro(corrente);
        printf("\n\n");
        corrente = corrente->succ;
    }
}

/*
 * StampaDaAnno
 * Chiede un anno e stampa tutti i libri pubblicati in quell'anno.
 */
void StampaDaAnno(void)
{
    int anno;
    leggiIntero("\nInserire l'anno di pubblicazione dei libri da cercare:  ", &anno);

    /* Controlla che l'anno inserito sia non negativo. */
    while (anno < 0)
    {
        leggiIntero("\nERRORE! L'anno non puo' essere negativo. Reinserire:  ", &anno);
    }

    int trovati = 0;
    RecLibro *corrente = start;
    while (corrente != NULL)
    {
        if (corrente->annoPubb == anno)
        {
            StampaLibro(corrente);
            printf("\n\n");
            trovati++;
        }
        corrente = corrente->succ;
    }

    /* Mostra un messaggio solo quando nessun libro corrisponde all'anno. */
    if (trovati == 0)
        printf("\nNessun libro trovato.\n");
}

/*
 * Ricerca
 * Cerca un libro confrontando il codice inserito con i codici della lista.
 */
void Ricerca(void)
{
    if (start == NULL)
    {
        printf("\nNessun libro inserito.\n\n");
        return;
    }

    int cod;
    leggiIntero("\nInserire il codice identificativo: ", &cod);

    /* Scorrimento della lista fino alla fine o fino al codice trovato. */
    RecLibro *corrente = start;
    while (corrente != NULL && corrente->codiceID != cod)
        corrente = corrente->succ;

    if (corrente != NULL)
        StampaLibro(corrente);
    else
        printf("\nNessun libro trovato con quel codice.\n");

    printf("\n\n");
}

/*
 * Eliminazione
 * Cerca un libro tramite codice e lo elimina liberando la memoria del nodo.
 */
void Eliminazione(int *numeroLibri)
{
    if (start == NULL)
    {
        printf("\nNessun libro inserito.\n\n");
        return;
    }

    int cod;
    leggiIntero("\nInserire il codice identificativo da eliminare: ", &cod);

    RecLibro *precedente = NULL;
    RecLibro *corrente = start;

    /* precedente punta al nodo precedente; serve per scollegare il nodo trovato. */
    while (corrente != NULL && corrente->codiceID != cod)
    {
        precedente = corrente;
        corrente = corrente->succ;
    }

    if (corrente == NULL)
    {
        printf("\nNessun libro trovato con quel codice.\n");
        return;
    }

    if (precedente == NULL)
    {
        /* Il libro da eliminare è il primo della lista. */
        start = corrente->succ;
    }
    else
    {
        /* Si collega il nodo precedente direttamente al nodo successivo. */
        precedente->succ = corrente->succ;
    }

    /* La memoria del nodo eliminato viene restituita al sistema. */
    free(corrente);
    (*numeroLibri)--;
    printf("\nLibro eliminato.\n");
}

/*
 * LiberaLista
 * Scorre tutta la lista e libera la memoria di ogni singolo nodo.
 * Alla fine assegna NULL alla testa, così la lista risulta vuota.
 */
void LiberaLista(void)
{
    RecLibro *corrente = start;
    while (corrente != NULL)
    {
        RecLibro *daLiberare = corrente;
        corrente = corrente->succ;
        free(daLiberare);
    }
    start = NULL;
}

/*
 * main
 * Contiene il menu principale e richiama le funzioni in base alla scelta.
 */
int main(void)
{
    int numeroLibri = 0;
    int prossimoCodice = 1;

    /* Il ciclo ripresenta il menu fino alla scelta dell'uscita. */
    while (1)
    {
        system("cls");
        printf("---MENU DI SCELTA---\n");
        printf("\n1. Aggiunta di un nuovo libro.");
        printf("\n2. Stampa dell'intera lista dei libri");
        printf("\n3. Stampa dei libri di un anno specifico");
        printf("\n4. Ricerca di un libro");
        printf("\n5. Cancellazione di un libro");
        printf("\n6. USCITA DAL PROGRAMMA");

        int scelta;
        leggiIntero("\nDigitare il numero corrispondente alla scelta:  ", &scelta);

        /* Il controllo impedisce di inserire scelte fuori dal menu. */
        while (scelta < 1 || scelta > 6)
        {
            leggiIntero("\nERRORE! Scelta inesistente nel menu. Reinserire:  ", &scelta);
        }

        /* Richiamo della funzione corrispondente alla scelta digitata. */
        switch (scelta)
        {
            case 1:
                AggiungiLibro(&numeroLibri, &prossimoCodice);
                break;
            case 2:
                StampaTutti(numeroLibri);
                system("pause");
                break;
            case 3:
                if (numeroLibri != 0)
                    StampaDaAnno();
                else
                    printf("\nNessun libro inserito.\n\n");
                system("pause");
                break;
            case 4:
                Ricerca();
                system("pause");
                break;
            case 5:
                Eliminazione(&numeroLibri);
                system("pause");
                break;
            default:
                /* Prima dell'uscita libera tutta la memoria occupata dalla lista. */
                LiberaLista();
                return 0;
        }
    }
}

