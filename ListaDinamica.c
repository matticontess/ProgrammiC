/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma legge tre parole e i relativi numeri di pagina, inserendoli
 * in una lista collegata ordinata alfabeticamente. In seguito rimuove dalla
 * lista la parola specificata dall'utente e stampa l'elenco aggiornato.
 *
 * Ogni nodo contiene una parola, il numero di pagina e l'indirizzo del nodo
 * successivo. I nodi vengono creati dinamicamente con malloc e liberati con
 * free dopo la rimozione e al termine del programma.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LMAX 50

typedef struct Arg
{
    char parola[LMAX];
    int pagina;
    struct Arg *succ;
} Arg;

Arg *inizio = NULL;
Arg *nuovo = NULL;
Arg *el = NULL;
Arg *prec = NULL;
Arg *prox = NULL;
int cont = 0;

void Input()
{
    nuovo = (Arg *)malloc(sizeof(Arg));

    if (nuovo == NULL)
    {
        printf("\nErrore nell'allocazione della memoria.");
        return;
    }

    printf("\nParola:  ");
    fgets(nuovo->parola, LMAX, stdin);
    nuovo->parola[strcspn(nuovo->parola, "\n")] = '\0';

    printf("Pagina:  ");
    while (scanf("%d", &nuovo->pagina) != 1 || nuovo->pagina < 1)
    {
        while (getchar() != '\n');
        printf("\nERRORE! Il numero di pagina deve essere maggiore di 0.\nReinserire:  ");
    }
    while (getchar() != '\n');

    prec = NULL;
    prox = inizio;

    while (prox != NULL && strcmp(prox->parola, nuovo->parola) < 0)
    {
        prec = prox;
        prox = prox->succ;
    }

    nuovo->succ = prox;

    if (prec == NULL)
    {
        inizio = nuovo;
    }
    else
    {
        prec->succ = nuovo;
    }

    cont++;
}

void Output()
{
    Arg *indice = inizio;

    printf("\nELENCO ORDINATO\n");
    while (indice != NULL)
    {
        printf("%s      %d\n", indice->parola, indice->pagina);
        indice = indice->succ;
    }
}

void Rimozione()
{
    char parolaDaTrovare[LMAX];

    printf("\nParola da rimuovere:  ");
    fgets(parolaDaTrovare, LMAX, stdin);
    parolaDaTrovare[strcspn(parolaDaTrovare, "\n")] = '\0';

    prec = NULL;
    el = inizio;

    while (el != NULL && strcmp(el->parola, parolaDaTrovare) != 0)
    {
        prec = el;
        el = el->succ;
    }

    if (el == NULL)
    {
        printf("\nParola non trovata.\n");
        return;
    }

    if (prec == NULL)
    {
        inizio = el->succ;
    }
    else
    {
        prec->succ = el->succ;
    }

    free(el);
    cont--;
    printf("\nParola rimossa.\n");
}

int main()
{
    for (int i = 0; i < 3; i++)
    {
        Input();
    }

    Output();
    Rimozione();
    Output();

    while (inizio != NULL)
    {
        el = inizio;
        inizio = inizio->succ;
        free(el);
    }

    printf("\nPremere Invio per uscire...");
    while (getchar() != '\n');

    return 0;
}
