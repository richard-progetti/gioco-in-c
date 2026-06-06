#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "gamelib.h"

int main()
{
    // Prepara il generatore di numeri casuali utilizzando l'orario corrente come punto di partenza
    srand(time(NULL));
    int scelta_giocatore; // Variabile per memorizzare la scelta dell'utente nel menu
    do
    {
        printf("\nEcco il menu di scelte: \n\n");
        printf("1: Imposta gioco \n\n");
        printf("2: Gioca \n\n");
        printf("3: Termina gioco \n\n");
        printf("Inserisci la tua scelta: ");
        scelta_giocatore = leggi_numero_range("", 1, 3); // Richiama la funzione per leggere un numero nell'intervallo [1, 3]

        switch (scelta_giocatore)
        {
        case 1:
            imposta_gioco(); // Chiama la funzione imposta_gioco() per impostare il gioco, se la si chiama più volte fa la deallocazione e imposta nuovamente il gioco
            break;
        case 2:
            gioca(); // Chiama la funzione gioca(), è possibile giocare solo se il gioco è stato precedentemente impostato
            break;
        case 3:
            termina_gioco(); // Chiama la funzione termina gioco, dealloca e saluta i giocatori
            break;
        default: // Gestisce il caso in cui l'utente inserisca un comando non valido
            printf("Il comando è sbagliato.\n");
            break;
        }

    } while (scelta_giocatore != 3); // Se l'utente sceglie l'opzione 3 il ciclo termina e il programma si chiude
    return 0;
}
