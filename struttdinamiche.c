/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma gestisce una pila collegata di studenti.
 * Ogni elemento della pila contiene il nome dello studente, la sua altezza
 * e l'indirizzo dello studente inserito immediatamente sotto di esso.
 * Dal menu è possibile inserire uno studente in cima alla pila, rimuovere
 * lo studente che si trova in cima e visualizzare tutti gli studenti.
 *
 * La pila usa la logica LIFO (Last In, First Out): significa che l'ultimo
 * elemento inserito è il primo elemento che viene rimosso.
 * I nodi sono allocati separatamente in memoria con malloc; il puntatore p
 * collega ogni nodo al nodo sottostante. La funzione free libera la memoria
 * dei nodi rimossi o di tutti i nodi alla fine del programma.
 */

/* Librerie necessarie per memoria dinamica, input/output e funzioni sulle stringhe. */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* Struttura che rappresenta un singolo studente della pila collegata. */
struct recStudente {
    char nome[51];         /* Nome dello studente, massimo 50 caratteri più il terminatore. */
    int h;                 /* Altezza dello studente, memorizzata in centimetri. */
    struct recStudente *p; /* Puntatore al nodo successivo, cioè quello sotto nella pila. */
};

/* start contiene l'indirizzo del primo elemento della pila, oppure NULL se è vuota. */
struct recStudente *start = NULL;

/* cont tiene il numero attuale degli studenti presenti nella pila. */
int cont = 0;

/*
 * Legge e scarta i caratteri rimasti nel buffer di input fino a fine riga.
 * Questa funzione evita che un valore letto in precedenza interferisca con
 * la lettura successiva, ad esempio con scanf seguito da fgets.
 */
void svuotaBufferInput(void) {
    int ch;

    /* getchar legge un carattere alla volta; il ciclo termina al carattere \n o EOF. */
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* Crea un nuovo nodo e lo inserisce in cima alla pila. */
void creaEl(void) {
    /* Allocazione dinamica della memoria per un nuovo studente. */
    struct recStudente *a = (struct recStudente *)malloc(sizeof(struct recStudente));

    /* malloc restituisce NULL quando non è possibile trovare memoria libera. */
    if (a == NULL) {
        printf("Errore: memoria insufficiente.\n");
        return;
    }

    printf("Inserire il nome dello studente: ");

    /*
     * Si svuota il buffer prima di fgets perché il contenuto precedente
     * potrebbe contenere ancora il carattere di fine riga.
     */
    svuotaBufferInput();

    /* fgets legge una riga di testo salvandola nel campo nome del nuovo nodo. */
    if (fgets(a->nome, sizeof(a->nome), stdin) == NULL) {
        free(a); /* Se la lettura fallisce, si libera subito il nodo appena creato. */
        printf("Errore nella lettura del nome.\n");
        return;
    }

    /* Sostituisce il carattere \n finale con il terminatore della stringa \0. */
    a->nome[strcspn(a->nome, "\n")] = '\0';

    printf("Inserire altezza dello studente: ");

    /* Il ciclo continua finché l'utente non inserisce un numero intero valido. */
    while (scanf("%d", &a->h) != 1) {
        svuotaBufferInput(); /* Elimina i caratteri inseriti erroneamente. */
        printf("Errore! Inserire un'altezza valida: ");
    }

    /* Il nuovo nodo punta all'attuale primo elemento della pila. */
    a->p = start;

    /* Il nuovo nodo diventa il nuovo elemento in cima alla pila. */
    start = a;

    /* Aggiorna il contatore totale degli studenti. */
    cont++;
}

/* Rimuove il primo elemento della pila, cioè quello inserito più recentemente. */
void togliEl(void) {
    struct recStudente *punt;

    /* Se start vale NULL non esistono nodi da rimuovere. */
    if (start == NULL) {
        printf("La pila e vuota.\n");
        system("pause");
        return;
    }

    /* punt memorizza temporaneamente il nodo da eliminare. */
    punt = start;

    /* start passa al nodo sottostante, che diventa il nuovo primo elemento. */
    start = start->p;

    /* free restituisce al sistema la memoria occupata dal nodo puntato da punt. */
    free(punt);

    /* Diminuisce il numero degli studenti presenti. */
    cont--;

    printf("Lo studente in cima alla pila e stato rimosso.\n");
    system("pause");
}

/* Mostra tutti gli studenti partendo dal primo elemento in cima alla pila. */
void stampa(void) {
    /* punt parte da start e viene spostato avanti fino alla fine della lista. */
    struct recStudente *punt = start;
    int i = 1; /* i indica la posizione dello studente rispetto all'alto della pila. */

    printf("Ci sono %d studenti nella pila.\n\n", cont);

    /* Controlla se la pila non contiene elementi prima di iniziare la scansione. */
    if (punt == NULL) {
        printf("La pila e vuota.\n");
        return;
    }

    /* Il ciclo visita ogni nodo finché punt non diventa NULL. */
    while (punt != NULL) {
        printf("%d' studente dall'alto\nNome: %s\nAltezza: %dcm\n\n",
               i, punt->nome, punt->h);

        /* Passa al nodo collegato tramite il puntatore p. */
        punt = punt->p;

        /* Aumenta la posizione mostrata a schermo. */
        i++;
    }
}

/* Libera tutta la memoria occupata dai nodi ancora presenti nella pila. */
void liberaPila(void) {
    struct recStudente *punt;

    /* Il ciclo termina quando start diventa NULL e tutti i nodi sono stati rimossi. */
    while (start != NULL) {
        punt = start;       /* Salva il nodo corrente. */
        start = start->p;   /* Sposta start al nodo successivo. */
        free(punt);         /* Libera il nodo salvato. */
    }
}

/* Punto di ingresso del programma. */
int main(void) {
    int scelta; /* Memorizza l'opzione scelta dall'utente nel menu. */

    /* Il ciclo mantiene visualizzato il menu fino alla scelta dell'uscita. */
    while (1) {
        system("cls"); /* Cancella il contenuto del terminale. */

        /* Visualizzazione delle opzioni disponibili. */
        printf("MENU\n");
        printf("1. Inserimento nuovo elemento.\n");
        printf("2. Stampa tutti studenti inseriti.\n");
        printf("3. Cancellare dati dell'ultimo alunno inserito.\n");
        printf("4. Uscita dal programma.\n\n");
        printf("Inserire la scelta: ");

        /* Controlla che venga digitato un numero intero. */
        while (scanf("%d", &scelta) != 1) {
            svuotaBufferInput();
            printf("ERRORE! Inserire una scelta valida: ");
        }

        /* Controlla che il numero inserito sia compreso tra 1 e 4. */
        while (scelta < 1 || scelta > 4) {
            printf("ERRORE! Inserire una scelta valida: ");
            while (scanf("%d", &scelta) != 1) {
                svuotaBufferInput();
                printf("ERRORE! Inserire una scelta valida: ");
            }
        }

        /* switch esegue una sola operazione in base al valore contenuto in scelta. */
        switch (scelta) {
        case 1:
            system("cls");
            printf("Inserimento nuovo elemento\n");
            creaEl(); /* Inserisce il nuovo studente in cima alla pila. */

            /* Pulisce eventuali caratteri lasciati nel buffer dopo l'inserimento. */
            svuotaBufferInput();
            break;

        case 2:
            system("cls");
            printf("Stampa tutti studenti inseriti\n");
            stampa(); /* Visualizza tutti i nodi della pila dall'alto verso il basso. */
            system("pause");
            break;

        case 3:
            system("cls");
            printf("Cancellare dati dell'ultimo alunno inserito\n");
            togliEl(); /* Rimuove lo studente attualmente in cima alla pila. */
            break;

        case 4:
            system("cls");
            printf("Uscita dal programma\n");
            liberaPila(); /* Prima di terminare libera tutta la memoria allocata. */
            return 0;     /* Restituisce 0 al sistema operativo: uscita corretta. */
        }
    }
}
