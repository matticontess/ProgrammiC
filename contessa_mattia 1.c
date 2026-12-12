/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma gestisce una lista collegata di dipendenti. Ogni dipendente
 * contiene un codice identificativo, un nome e un puntatore al dipendente
 * successivo. Dal menu si possono inserire, visualizzare ed eliminare nodi;
 * inoltre si può creare una coda separata con copie dei dipendenti il cui
 * codice supera una soglia scelta dall'utente.
 *
 * Una lista collegata non occupa necessariamente celle consecutive in
 * memoria: ogni nodo contiene l'indirizzo del nodo successivo. malloc crea
 * dinamicamente i nodi, mentre free restituisce la memoria quando non serve.
 */

/* Librerie standard: input/output, gestione della memoria e funzioni sulle stringhe. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXNOME 30  // Dimensione dell'array del nome: al massimo 29 caratteri più il terminatore '\0'.

/* Modello di un nodo della lista (e anche della coda):
 * codice_id è il numero assegnato dal programma, nome è una stringa C e
 * succ contiene l'indirizzo del nodo successivo. */
typedef struct RecDipendente
{
    int codice_id;               // gestito dal programma
    char nome[MAXNOME];          // letto in input
    struct RecDipendente *succ;  // puntatore al prossimo elemento
} RecDipendente;

// Puntatori globali della lista: nuovo viene usato per il nodo appena creato,
// inizio indica il primo nodo ed el tiene traccia dell'ultimo nodo.
RecDipendente *nuovo, *inizio, *el;                // lista
// Puntatori equivalenti per la coda, che contiene copie dei nodi selezionati.
RecDipendente *inizioCoda, *nuovoCoda, *elCoda;    // coda

int cont = 0;     // Numero di nodi attualmente presenti nella lista.
int contdip = 1;  // Prossimo codice da assegnare: non diminuisce quando si elimina un nodo.


/* Prototipi: dichiarano al compilatore nome e tipo restituito dalle funzioni,
 * così main può chiamarle anche se le loro definizioni si trovano più avanti.
 * void significa che la funzione non restituisce un valore; int indica un intero. */
void InserisciElemento();
void StampaLista();
int  LunghezzaLista();
void CancellaElemento();
void CopiaListaInCoda();
void StampaCoda();
void SvuotaCoda();

/* Punto di partenza dell'esecuzione. Il ciclo ripropone il menu finché l'utente
 * sceglie di uscire; main restituisce 0 per indicare una terminazione normale. */
int main()
{
    while (1)
    {
        system("cls"); // Pulisce lo schermo usando il comando di Windows.
        /*
         * Stampa di una specie di menu di scelta per l'utente
        */
        printf("\n---MENU DI SCELTA---");
        printf("\n1 - Inserisci un elemento nella lista");
        printf("\n2 - Stampa la lista");
        printf("\n3 - Rimuovi un elemento dalla lista");
        printf("\n4 - Copia nella coda gli elementi con codice maggiore di un valore dato");
        printf("\n5 - Stampa la coda");
        printf("\n6 - ESCI");
        int scelta; // Qui viene memorizzato il numero digitato nel menu.
        printf("\nDigitare il numero corrispondente alla scelta:  ");
        scanf("%d", &scelta); // %d legge un intero; & indica l'indirizzo dove salvarlo.
        while (scelta < 1 || scelta > 6) // Ripete la richiesta finché la scelta non è tra 1 e 6.
        {
            printf("\nERRORE! La scelta non corrisponde a nessuna voce del menu.\nReinserire:  ");
            scanf("%d", &scelta);
        }
        // switch esegue il ramo corrispondente al valore di scelta; break evita
        // di proseguire automaticamente nel ramo successivo.
        switch (scelta)
        {
            case 1:
                InserisciElemento();
                break;
            case 2:
                // Prima mostra la lunghezza calcolata percorrendo la lista, poi stampa i nodi.
                printf("\nIl numero di dipendenti e': %d\n", LunghezzaLista());
                StampaLista();
                system("pause");
                break;
            case 3:
                CancellaElemento();
                system("pause");
                break;
            case 4:
                CopiaListaInCoda();
                system("pause");
                break;
            case 5:
                StampaCoda();
                system("pause");
                break;
            default:
                // L'unico valore valido rimasto è 6: termina main e quindi il programma.
                return 0;
        }
    }
}

/* Alloca e aggiunge un nuovo dipendente in fondo alla lista. */
void InserisciElemento()
{
    nuovo = (RecDipendente *)malloc(sizeof(RecDipendente));
    // malloc riserva memoria sufficiente per un nodo; se fallisce restituisce NULL.
    if (nuovo == NULL)
    {
        printf("\nALLOCAZIONE NON RIUSCITA.\n");
        return;
    }
    printf("\nNome:  ");
    // Legge fino a fine riga, includendo eventuali spazi, e lascia spazio a '\0'.
    // Il carattere iniziale dello specificatore ignora gli spazi/newline precedenti.
    scanf(" %29[^\n]", nuovo->nome);
    nuovo->codice_id = contdip;
    nuovo->succ = NULL;

    // Se la lista è vuota il nuovo nodo diventa il primo; altrimenti si collega
    // dopo l'ultimo nodo già noto. In entrambi i casi el viene aggiornato.
    if (cont == 0)
        inizio = nuovo;
    else
        el->succ = nuovo;
    el = nuovo;

    cont++;     // È stato aggiunto un nodo: aggiorna il numero di elementi presenti.
    contdip++;  // Prepara un codice nuovo, senza riutilizzare quelli già assegnati.
}

/* Visita i nodi partendo da inizio e mostra nome e codice di ciascuno. */
void StampaLista()
{
    // Il puntatore p scorre la lista senza modificare il puntatore inizio.
    if (cont == 0)
    {
        printf("\nLa lista e' vuota.\n");
        return;
    }
    RecDipendente *p = inizio;
    while (p != NULL)
    {
        printf("\nNome: %s", p->nome);
        printf("\nCodice identificativo: %d\n", p->codice_id);
        p = p->succ; // Avanza al nodo successivo; NULL segnala la fine della lista.
    }
    printf("\n");
}

/* Conta i nodi attraversando la lista e restituisce il totale trovato. */
int LunghezzaLista()
{
    int lung = 0;
    RecDipendente *p = inizio;
    while (p != NULL)
    {
        lung++;       // Conta il nodo attuale.
        p = p->succ;  // Passa al nodo seguente.
    }
    return lung;
}

/* Cerca un codice identificativo e, se presente, scollega e libera quel nodo. */
void CancellaElemento()
{
    if (cont == 0)
    {
        printf("\nLista vuota.\n");
        return;
    }

    printf("\nCodici disponibili: ");
    for (RecDipendente *p = inizio; p != NULL; p = p->succ)
        printf("%d ", p->codice_id);

    int cod;
    printf("\nInserire il codice da eliminare:  ");
    scanf("%d", &cod);

    // p indica il nodo da esaminare e prec quello che lo precede. Servono entrambi
    // per ricollegare correttamente la lista quando il nodo viene rimosso.
    RecDipendente *prec = NULL, *p = inizio;
    while (p != NULL && p->codice_id != cod)
    {
        prec = p;
        p = p->succ;
    }

    // Se si è arrivati a NULL, il codice non compare in nessun nodo.
    if (p == NULL)
    {
        printf("\nERRORE! Codice inesistente.\n");
        return;
    }

    // Se prec è NULL, il nodo da cancellare era il primo: sposta inizio.
    if (prec == NULL)
        inizio = p->succ;
    else                     // Altrimenti collega il precedente al successivo del nodo eliminato.
        prec->succ = p->succ;

    if (p == el)             // Se era l'ultimo nodo, l'ultimo diventa prec (anche NULL se era l'unico).
        el = prec;

    free(p);  // Restituisce la memoria del nodo rimosso al sistema.
    cont--;   // Aggiorna il numero di dipendenti rimasti.
    printf("\nElemento eliminato.\n");
}

/* Libera tutti i nodi della coda e riporta i puntatori allo stato vuoto. */
void SvuotaCoda()
{
    RecDipendente *p = inizioCoda;
    while (p != NULL)
    {
        RecDipendente *prossimo = p->succ; // Salva il collegamento prima di liberare p.
        free(p);                            // Dopo free non si deve più usare p.
        p = prossimo;                       // Continua con il nodo che era successivo.
    }
    inizioCoda = NULL;
    elCoda = NULL;
}

/* Ricrea la coda copiando dalla lista i nodi con codice maggiore della soglia. */
void CopiaListaInCoda()
{
    int valmin;
    printf("\nInserire il valore minimo per mettere in coda:  ");
    scanf("%d", &valmin);
    while (valmin < 0)
    {
        printf("\nERRORE! Il valore non puo' essere negativo.\nReinserire:  ");
        scanf("%d", &valmin);
    }

    // Elimina un eventuale risultato precedente: ogni chiamata crea una nuova copia.
    SvuotaCoda();

    // Scorre la lista originale. La coda riceverà nuovi nodi, quindi non condivide
    // la memoria con la lista e può essere liberata senza modificarla.
    for (RecDipendente *p = inizio; p != NULL; p = p->succ)
    {
        if (p->codice_id > valmin)
        {
            nuovoCoda = (RecDipendente *)malloc(sizeof(RecDipendente)); // Alloca un nodo indipendente per la copia.
            if (nuovoCoda == NULL)
            {
                printf("\nALLOCAZIONE NON RIUSCITA.\n");
                return;
            }
            nuovoCoda->codice_id = p->codice_id; // Copia il codice identificativo.
            strcpy(nuovoCoda->nome, p->nome);     // Copia i caratteri del nome (incluso '\0').
            nuovoCoda->succ = NULL;              // La copia è per ora l'ultimo nodo.

            // Se la coda non ha ancora nodi, questo è il primo; altrimenti si
            // collega in fondo. elCoda conserva sempre l'indirizzo dell'ultimo.
            if (inizioCoda == NULL)
                inizioCoda = nuovoCoda;
            else
                elCoda->succ = nuovoCoda;
            elCoda = nuovoCoda;
        }
    }
    printf("\nCopia completata.\n");
}

/* Visualizza tutti gli elementi copiati nella coda, senza rimuoverli. */
void StampaCoda()
{
    if (inizioCoda == NULL)
    {
        printf("\nLa coda e' vuota.\n");
        return;
    }
    // Il ciclo visita la coda dall'inizio alla fine, seguendo i puntatori succ.
    for (RecDipendente *p = inizioCoda; p != NULL; p = p->succ)
    {
        printf("\nNome: %s", p->nome);
        printf("\nCodice identificativo: %d\n", p->codice_id);
    }
    printf("\n");
}