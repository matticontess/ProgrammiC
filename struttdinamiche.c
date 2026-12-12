#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct recStudente{
    char nome[51];
    int h;
    struct recStudente *p;
};

int cont=0;

struct recStudente *start; //inizio coda
struct recStudente *coda; //puntatore che fa capire al quale oggetto spostarsi
struct recStudente *a;

void creaEl(){
    a=(struct recStudente *)malloc(sizeof(struct recStudente));
    printf("Inserire il nome del studente:");
    gets(a->nome);
    fflush(stdin);
    printf("Inserire altezza del studente:");
    scanf("%d", &a->h);
    fflush(stdin);
    if(start==NULL){
        start=a;
        coda=a;
        a->p=NULL;
    }else{
        coda->p=a;
        coda=a;
        a->p=NULL;
    }
    cont++;
}

void togliEl(){
    struct recStudente *punt;
    punt=start;
    start=start->p;
    free(punt);
}

void stampa(){
    struct recStudente *punt;
    punt=start;
    int i=0;
    printf("Ci sono %d studenti nella lista.\n\n", cont);

    while(punt!=NULL){
        printf("%d' studente\nNome: %s\nAltezza: %dcm\n\n", i+1, punt->nome, punt->h);
        punt=punt->p;
        i++;
    }
}

int main(){
    start=NULL;
    coda=NULL;
    int scelta, i;
    while(1){
        fflush(stdin);
        system("cls");
        printf("MENU\n");
        printf("1. Inserimento nuovo elemento.\n");
        printf("2. Stampa tutti studenti inseriti.\n");
        printf("3. Cancellare dati dell'ultimo alunno inserito.\n");
        printf("4. Uscita dal programma.\n\n");
        printf("Inserire la scelta:");
        scanf("%d", &scelta);
        while(scelta<1 || scelta>4){
            printf("ERRORE! Inserire una scelta valida:");
            scanf("%d", &scelta);
        }
        switch(scelta){
        case 1:
            system("cls");
            fflush(stdin);
            printf("Inserimento nuovo elemento\n");
            creaEl();
            break;

        case 2:
            system("cls");
            fflush(stdin);
            printf("Stampa tutti studenti inseriti\n");
            stampa();
            system("pause");
            break;

        case 3:
            system("cls");
            fflush(stdin);
            printf("Cancellare dati dell'ultimo alunno inserito\n");
            togliEl();
            break;

        case 4:
            system("cls");
            fflush(stdin);
            printf("Uscita dal programma\n");
            return;
        }
    }
}
