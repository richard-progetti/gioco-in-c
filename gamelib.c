#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include "gamelib.h"

const int NUM_TIPI_OGGETTI_INIZIALI = 5;
const int NUM_TIPI_PROVA = 4;
const int NUM_TIPI_ZONA = 7;

// Variabili globali
int num_giocatori = 0;          // Terrà traccia del numero dei giocatori
int zone_create = 0;            // Contatore delle zone create, terrà traccia di esse
struct Giocatore *giocatori[4]; // I 4 elementi di questo array puntano alla struttura Giocatore
int livello_difficolta = 0;
struct Zona_mappa *zona = NULL;         // "zona" è il puntatore alla zona attuale nella lista, viene impostato a NULL perchè ancora non punta ad essa
struct Zona_mappa *pFirst = NULL;       // "pFirst" è il puntatore alla prima zona nella lista, viene impostato a NULL perchè ancora non punta ad essa
struct Zona_mappa *pLast = NULL;        // "pLast" è il puntatore all'ultima zona nella lista, viene impostato a NULL perchè ancora non punta ad essa
struct Zona_mappa *zona_caravan = NULL; // "zona_caravan" è il puntatore alla zona in cui si trova il caravan ma viene impstato a NULL e quindi non punta a nessuna posizione
int avanza_giocatori[4];                // Array che tiene traccia dell'avanzamento dei giocatori nelle zone
int prove_raccolte = 0;                 // Servirà per tenere traccia delle prove raccolte dai giocatori
bool protezione_sanita[4];              // Ogni elemento dell'array può avere un valore di true o false, indicando se il giocatore corrispondente è protetto oppure no
bool partita_abbandonata = false;       // Indica se la partita è stata abbandonata (con false non è stata abbandonata)
bool prova_EMF_trovata = false;         // Indica se la prova EMF è stata trovata (con false non è stata trovata)
bool prova_spirit_box_trovata = false;  // Indica se la prova Spirit Box è stata trovata (...)
bool prova_videocamera_trovata = false; // Indica se la prova Videocamera è stata trovata (...)

// Funzioni usate principalmente dentro: imposta_gioco()
static int controlla_nome(const char *nome);                        // Controlla la validità del nome inserito
static void inizializza_giocatore(int);                             // Inizializza i dati di un giocatore
static char *oggetto_to_string(enum Tipo_oggetto_iniziale oggetto); // Converte un valore numerico associato a un oggetto iniziale in un nome dell' oggetto corrispondente
static void assegna_oggetti(int num_giocatori);                     // Assegna degli oggetti iniziali ai giocatori
static const char *nome_oggetto(int);                               // Restituisce il nome di un oggetto basato sul suo tipo
static const char *nome_zona(int);                                  // Restituisce il nome di una zona basata sul suo tipo
static const char *nome_prova(int);                                 // Restituisce il nome di una prova basata sul suo tipo
static void inserisci_zona(void);                                   // Serve a inserire una nuova zona nella mappa
static void cancella_zona(void);                                    // Cancella una zona dalla mappa
static void stampa_mappa(void);                                     // Stampa a schermo le informazioni su tutte le zone nella mappa create
static void chiudi_mappa(void);
static void libera_mappa(void);     // Libera la memoria utilizzata per memorizzare le zone della mappa
static void libera_giocatori(void); // Libera la memoria utilizzata per memorizzare i giocatori del gioco

// Funzioni usate principalmente dentro: gioca()
static void gioca_turno(int);                            // Gestisce il turno di un giocatore
static void randomizza_giocatori(int *ordine_giocatori); // Randomizza l'ordine dei giocatori
static void torna_caravan(int);                          // Fa tornare un giocatore al caravan
static void stampa_giocatore(int);                       // Stampa le informazioni di un giocatore
static void stampa_zona(int);                            // Stampare le informazioni di una zona
static void avanza(int);                                 // Fa avanzare un giocatore nella mappa
static void raccogli_prova(int);                         // Fa raccogliere una prova a un giocatore
static void appare_il_fantasma(int);                     // Fa apparire il fantasma a un giocatore
static void raccogli_oggetto(int);                       // Fa raccogliere un oggetto a un giocatore
static void usa_oggetto(int);                            // Permette di utilizzare un oggetto a un giocatore
static const char *mostra_oggetti_con_nome(int);         // Restituisce a parole ciò che contiene lo zaino di un giocatore
static void passa(int);                                  // Fa passare il turno a un giocatore
static void abbandona_partita(void);                     // Fa abbandonare la partita a un giocatore
static bool controllo_sanita(void);                      // Controlla se tutti i giocatori hanno perso tutta la loro "sanità mentale"
static void decremento_sanita(int);                      // Questa funzione simula un evento casuale in cui la sanità mentale del giocatore può diminuire
static void sposta_zona_giocatore(int);                  // Funzione aggiuntiva che sposta un giocatore in una zona specifica a sua scelta
static void gioco_vinto(void);
static void gioco_perso(void);

void imposta_gioco(void)
{
    system("clear");        // Serve per pulire il terminale
    if (giocatori != NULL)  // Questa condizione verifica se l'array di puntatori "giocatori" è stato precedentemente allocato in memoria
    {                       // Se questa condizione risulta vera, significa che la memoria è stata precedentemente allocata per l'array giocatori
        libera_giocatori(); // e quindi è sicuro chiamare la funzione libera_giocatori() per deallocare questa memoria e prevenire eventuali perdite di memoria (memory leaks)
    }

    if (zona != NULL) // Questa condizione verifica se la variabile "zona" è stata precedentemente allocata in memoria,
    {                 // se la condizione è vera, viene chiamata la funzione libera_mappa() per deallocare la memoria associata alla mappa di gioco
        libera_mappa();
    }

    if (zona_caravan != NULL) // Questa condizione verifica se la variabile zona_caravan è stata precedentemente allocata in memoria
    {                         // se la condizione è vera,
        free(zona_caravan);   // la memoria viene deallocata usando la funzione free(),
        zona_caravan = NULL;  // e il puntatore viene settato a NULL per evitare l'accesso a memoria non valida
    }

    // Chiede il numero di giocatori e inizializza i giocatori
    num_giocatori = leggi_numero_range("Inserisci il numero dei giocatori (da 1 a 4): ", 1, 4);

    for (int i = 0; i < num_giocatori; i++) // Questo ciclo for inizializza i dati per ogni giocatore nel gioco,
    {                                       // chiamando la funzione
        inizializza_giocatore(i);           // inizializza_giocatore(i) per ogni giocatore
    }

    // Sceglie il livello di difficoltà e assegna gli oggetti
    livello_difficolta = leggi_numero_range("\nScegli il livello di difficoltà: 1) Dilettante, 2) Intermedio, 3) Incubo: ", 1, 3);
    printf("\n");
    assegna_oggetti(num_giocatori);

    // menu per la creazione della mappa di gioco
    int scelta;
    system("clear");
    do // Continua a eseguire il menu fino a quando l'utente sceglie di terminare la creazione della mappa (opzione 4) ed è stata creata almeno una zona
    {

        printf("Menu creazione mappa:\n\n");
        printf("1) Inserisci una zona\n\n");
        printf("2) Cancella l'ultima zona\n\n");
        printf("3) Stampa la mappa\n\n");
        printf("4) Fine creazione mappa\n");

        scelta = leggi_numero_range("\nInserisci la tua scelta: ", 1, 4);

        printf("\n");

        switch (scelta) // A seconda del valore di scelta, il programma eseguirà un blocco di codice specifico all'interno del switch
        {
        case 1:
            if (zone_create < 10)
            {
                inserisci_zona(); // Questa funzione inserisce una nuova zona nella mappa

                zone_create++;

                if (zone_create == 10)
                {

                    printf("Il limite di creazione delle zone è stato raggiunto.\n");
                    printf("\n");
                }
            }
            else
            {
                printf("Hai raggiunto il limite massimo di creazione delle zone.\n");
                printf("\n");
            }
            break;
        case 2:
            cancella_zona(); // Questa funzione cancella l'ultima zona inserita nella mappa

            break;
        case 3:
            stampa_mappa(); // Questa funzione serve per visualizzare la mappa corrente
            break;
        case 4:
            chiudi_mappa();
            break;
        }
    } while (scelta != 4 || zone_create == 0);
}

void pulisci_input_buffer(void)
{ // Il buffer di input è un'area di memoria temporanea dove vengono memorizzati i caratteri inseriti dall'utente prima che il programma li utilizzi
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    { // EOF è un valore speciale utilizzato per segnalare la fine dell'input
      // Vuoto, continua a leggere e scartare i caratteri nell'input buffer
    }
}

int leggi_numero_range(const char *messaggio, int min, int max)
{
    int numero;           // Variabile per memorizzare l'input dell'utente
    int ch;               // Variabile per memorizzare il carattere letto dall'input dell'utente
    int is_numero_valido; // Variabile che verrà usata per verificare se l'input dell'utente è un numero valido

    do // Ciclo do while che continua a chiedere all'utente di inserire un numero finchè l'input non è compreso tra min e max e finchè l'input non è valido
    {
        printf("%s", messaggio);
        numero = 0;
        is_numero_valido = 1; // Assume che l'input dell'utente sia valido finchè non viene rilevato il contrario

        // Questo ciclo legge i caratteri dell'input dell'utente fino a quando non viene premuto il tasto "Invio"
        while ((ch = getchar()) != '\n')
        {
            // Se un carattere non è un numero, imposta is_numero_valido a falso e pulisce il buffer di input
            if (ch < '0' || ch > '9')
            {
                is_numero_valido = 0;
                pulisci_input_buffer();
                break;
            }

            // Questa operazione consente di costruire un numero a più cifre concatenando i singoli caratteri numerici letti
            numero = numero * 10 + (ch - '0'); // Es. Leggere 354, numero = 0 * 10 + ('3' - '0'); numero = 3 * 10 + ('5' - '0'); numero = 35 * 10 + ('4' - '0'); diventa 354
        }

        // Se il numero non è compreso tra min e max o se l'input non è valido, mostra un messaggio di errore
        if (numero < min || numero > max || !is_numero_valido)
        {
            printf("\nInput non valido! Inserisci un numero valido\n");
        }

    } while (numero < min || numero > max || !is_numero_valido);

    return numero; // Quando l'utente inserisce un numero valido compreso tra min e max, la funzione restituisce quel numero
}

static int controlla_nome(const char *nome)
{
    // Verifica se una stringa (nome) contiene solo lettere (minuscole o maiuscole) o numeri
    for (size_t i = 0; i < strlen(nome); i++) // Questo for inizia un ciclo che analizza ogni singolo carattere nella stringa nome
    {
        char carattere = nome[i];                       // Per ogni iterazione del ciclo, viene preso un carattere dalla stringa nome e memorizzato nella variabile carattere
        if (!((carattere >= 'a' && carattere <= 'z') || // Questa condizione verifica se il carattere non è una lettera minuscola,
              (carattere >= 'A' && carattere <= 'Z') || // una lettera maiuscola
              (carattere >= '0' && carattere <= '9')))  // o un numero
        {
            return 0; // Se il carattere non è uno di questi, la funzione restituisce 0, indicando che il nome non è valido
        }
    }
    pulisci_input_buffer();
    return 1; // Nome valido
}

static void inizializza_giocatore(int i)
{ // La funzione utilizza l'indice i per tenere traccia del giocatore corrente durante l'inizializzazione

    giocatori[i] = malloc(sizeof(struct Giocatore)); // Alloca dinamicamente memoria per un nuovo giocatore
    int nome_valido = 0;

    while (!nome_valido)
    {
        printf("\nInserisci il nome del giocatore %d: ", i + 1);
        if (scanf("%20s", giocatori[i]->nome_giocatore) != 1) // Con %20s scanf leggerà una stringa di massimo 20 caratteri dalla tastiera
        {
            printf("\nErrore nella lettura del nome del giocatore.\n");
            exit(1); // Il programma viene arrestato immediatamente
        }

        // Controllo del nome
        if (controlla_nome(giocatori[i]->nome_giocatore))
        {
            nome_valido = 1;
        }
        else
        {
            printf("\nNome non valido. Assicurati che il nome sia composto solo da lettere (maiuscole o minuscole) o numeri e non superi i %d caratteri.\n", MAX_NOME);
            pulisci_input_buffer();
        }
    }
    giocatori[i]->sanita_mentale = 100;
    printf("\nLa sanità mentale del giocatore %s è %d\n", giocatori[i]->nome_giocatore, giocatori[i]->sanita_mentale);
}

static char *oggetto_to_string(enum Tipo_oggetto_iniziale oggetto)
{
    switch (oggetto)
    {
    case EMF:
        return "EMF";
    case spirit_box:
        return "spirit_box";
    case videocamera:
        return "videocamera";
    case calmanti:
        return "calmanti";
    case sale:
        return "sale";
    default:
        return "oggetto sconosciuto";
    }
}

static void assegna_oggetti(int num_giocatori)
{

    enum Tipo_oggetto_iniziale oggetti_disponibili[num_giocatori]; // Questo array verrà utilizzato per memorizzare gli oggetti disponibili per l'assegnazione ai giocatori
    int num_oggetti_disponibili = num_giocatori;
    int giocatore_casuale;
    int scelta_oggetto;
    int oggetto_scelto;
    int array_giocatori_casuali[num_giocatori]; // Viene utilizzato per tenere traccia dei giocatori che sono stati già scelti casualmente per ricevere un oggetto durante l'assegnazione degli oggetti
    int oggetto_disponibile;

    for (int i = 0; i < num_giocatori; i++)
    {
        for (int k = 0; k < MAX_ZAINO; k++)          // Questo ciclo for inizializza il campo zaino di ogni giocatore con il valore nessun_oggetto,
        {                                            // indicando che all'inizio nessun giocatore ha oggetti nel suo zaino.
            giocatori[i]->zaino[k] = nessun_oggetto; // In pratica, sta assegnando nessun_oggetto a ogni slot nell'array zaino di ogni giocatore.
        }                                            // Questo assicura che all'inizio del gioco, nessun giocatore abbia oggetti nel suo zaino,
    }                                                // poiché tutti gli slot sono stati inizializzati con il valore nessun_oggetto.

    for (int s = 0; s < num_oggetti_disponibili; s++)
    {
        array_giocatori_casuali[s] = 0; // Questo array sarà utilizzato per tracciare quali giocatori sono stati già scelti casualmente per ricevere un oggetto
    }

    for (int i = 0; i < num_oggetti_disponibili; i++) // Questo ciclo for scorre attraverso l'array oggetti_disponibili da 0 a num_oggetti_disponibili - 1
    {
        if (i == 0)
        {                                     // Per la prima iterazione (i == 0), viene generato un numero casuale tra 0 e 2 utilizzando l'operatore modulo (%),
            oggetto_disponibile = rand() % 3; // questo significa che oggetto_disponibile può essere 0, 1 o 2 (cioè gli oggetti essenziali resi disponibili all'inizio del gioco)
        }
        else                                                          // Per le successive iterazioni (i != 0),
        {                                                             // viene generato un numero casuale tra 0 e NUM_TIPI_OGGETTI_INIZIALI - 1,
            oggetto_disponibile = rand() % NUM_TIPI_OGGETTI_INIZIALI; // quindi in ogni iterazione successiva, l'indice oggetto_disponibile viene scelto casualmente tra gli indici degli oggetti disponibili
        }
        oggetti_disponibili[i] = oggetto_disponibile; // Mette il valore oggetto_disponibile nella posizione i dell'array oggetti_disponibili
    }                                                 // Alla fine, oggetti_disponibili conterrà una lista di questi oggetti pronti per essere assegnati ai giocatori

    for (int i = 0; i < num_giocatori; i++)
    // Questo for si ripete per ogni giocatore consentendo loro di scegliere un oggetto dalla lista disponibile
    {
        do // Questa do while sceglie casualmente un giocatore finché non trova uno che non è stato ancora scelto
        {
            giocatore_casuale = rand() % num_giocatori;
        } while (array_giocatori_casuali[giocatore_casuale]);

        printf("Giocatore %d, ", giocatore_casuale + 1);
        printf("scegli l'oggetto che preferisci inserendo il numero corrispondente:\n\n");

        // Questo for stampa l'elenco degli oggetti disponibili
        for (int j = 0; j < num_oggetti_disponibili; j++)
        {
            printf("%d - %s\n", j + 1, oggetto_to_string(oggetti_disponibili[j]));
        }

        while (1)
        {
            printf("\nQuindi l'oggetto che vuoi scegliere tra %d e %d risulta essere:\n", 1, num_oggetti_disponibili);
            scelta_oggetto = leggi_numero_range("", 1, num_oggetti_disponibili);

            if (scelta_oggetto >= 1 && scelta_oggetto <= num_oggetti_disponibili)
            {
                break;
            }
            else
            {
                printf("Input non valido! Inserisci un numero valido:\n");
            }
        }

        oggetto_scelto = oggetti_disponibili[scelta_oggetto - 1]; // Assegna all'oggetto_scelto l'oggetto corrispondente all'indice scelto dal giocatore
        giocatori[giocatore_casuale]->zaino[0] = oggetto_scelto;  // Mette l'oggetto scelto nello zaino del giocatore scelto.
        array_giocatori_casuali[giocatore_casuale] = 1;

        // Rimuove l'oggetto scelto dall'array degli oggetti disponibili
        for (int j = scelta_oggetto - 1; j < num_oggetti_disponibili - 1; j++)
        {
            oggetti_disponibili[j] = oggetti_disponibili[j + 1];
        }
        num_oggetti_disponibili--; // Riduce il numero di oggetti disponibili dopo che un giocatore ha fatto una scelta

        printf("\n"); // Stampa una riga vuota solo per separare i messaggi tra i giocatori
    }
}

static const char *nome_oggetto(int oggetto)
{ // Funzione che converte un numero di oggetto in un nome corrispondente
    switch (oggetto)
    {
    case 5:
        return "adrenalina";
    case 6:
        return "cento dollari";
    case 7:
        return "coltello";
    case 8:
        return "nessun oggetto";
    default:
        return "oggetto sconosciuto";
    }
}

static const char *nome_zona(int zona)
{ // Funzione che converte un numero di zona in un nome corrispondente
    switch (zona)
    {
    case 0:
        return "caravan";
    case 1:
        return "cucina";
    case 2:
        return "soggiorno";
    case 3:
        return "camera";
    case 4:
        return "bagno";
    case 5:
        return "garage";
    case 6:
        return "seminterrato";
    default:
        return "zona sconosciuta";
    }
}

static const char *nome_prova(int prova)
{ // Funzione che converte un numero di prova in un nome corrispondente
    switch (prova)
    {
    case 9:
        return "prova EMF";
    case 10:
        return "prova spirit box";
    case 11:
        return "prova videocamera";
    case 12:
        return "nessuna prova";
    default:
        return "prova sconosciuta";
    }
}

static void inserisci_zona(void)
{
    zona = malloc(sizeof(struct Zona_mappa)); // Questa linea crea una nuova zona in memoria dinamica utilizzando la funzione malloc

    if (zona == NULL) // Questo controllo verifica se l'allocazione di memoria è avvenuta correttamente
    {                 // Se non è riuscita, viene stampato un messaggio di errore e il programma termina con exit(1)
        printf("\nErrore nell'allocazione di memoria per la nuova zona.\n");
        exit(1);
    }

    // Questa linea assegna casualmente il tipo di zona utilizzando un valore generato casualmente tra 1 e NUM_TIPI_ZONA - 1
    zona->zona = rand() % (NUM_TIPI_ZONA - 1) + 1; //(rand() %6 ) + 1 così rand varia da 0 a 5 e se aggiungo 1 il range varia a da 1 a 6 togliendo così il caravan

    // Assegna casualmente l'oggetto con una certa probabilità
    int valore_casuale_oggetto = rand() % 100; // Questa linea genera un valore casuale tra 0 e 99
    if (valore_casuale_oggetto < 40)           // Questo if else assegna casualmente un oggetto alla zona
    {                                          // Se il valore casuale è inferiore a 40, l'oggetto viene impostato come "nessun oggetto"
        zona->oggetto_zona = nessun_oggetto;
    }
    else // Altrimenti, viene assegnato un valore casuale tra 5 e 7
    {
        zona->oggetto_zona = rand() % (3) + 5;
    }

    zona->prova = nessuna_prova; // la variabile "prova" all'interno dell'oggetto "zona" viene impostata con il valore di "nessuna_prova"

    if (pFirst == NULL) // Controlla se il puntatore "pFirst" che punta alla testa della lista è vuoto, cioè se la lista delle zone è vuota
    {
        pFirst = zona;              // La variabili "pFirst", "pLast", indicano il primo elemento della lista e l'ultimo elemento della lista, vengono impostate per puntare a "zona" (cioè la nuova zona)
        pLast = zona;               // Quindi, in questo momento, "zona" (la nuova zona) è l'unico elemento nella lista, quindi è sia il primo che l'ultimo elemento
        zona->prossima_zona = zona; // Questa parte è come un "cerchio",  la "zona" (cioè la zona appena creata) è l'unico elemento nella lista, quindi punta a se stessa come elemento successivo, quindi la lista è formata da una sola zona che punta a se stessa, creando così una sorta di loop nella lista
    }
    else // Se la lista delle zone non è vuota (cioè ci sono già delle zone nella lista)
    {
        pLast->prossima_zona = zona;  // Collega "pLast" (cioè l'ultima zona esistente) a "zona" (nuova zona appena creata), quindi ora pLast punta alla nuova zona. In pratica prossima_zona è il "collegamento" che serve a collegare "pLast" con "zona"
        zona->prossima_zona = pFirst; // Collega "zona" (cioè la nuova zona) a "pFirst" (cioè la prima zona nella lista) attraverso il membro "prossima_zona"
        pLast = zona;                 // "pLast" (puntatore all'ultima zona) ora punta a "zona" (cioè la nuova zona)
    }

    // Stampa i dettagli della zona appena creata
    printf("Nuova zona creata:\n");
    printf("Tipo di zona: %s\n", nome_zona(zona->zona));                  // zona->zona è un numero che rappresenta il tipo di zona, nome_zona prende quel numero e lo traduce in una parola come cucina o bagno...
    printf("Oggetto nella zona: %s\n", nome_oggetto(zona->oggetto_zona)); // zona->oggetto_zona è un numero che rappresenta l'oggetto nella zona appena creata, nome_oggetto prende quel numero e lo traduce in una parola come coltello o nessun_oggetto...
    printf("Tipo di prova nella zona: %s\n", nome_prova(zona->prova));    // zona->oggetto_zona è un numero che rappresenta la prova nella zona appena creata, nome_oggetto prende quel numero e lo traduce in una parola come prova EMF o nessuna prova...
    printf("\n");
}

static void cancella_zona()
{
    if (pFirst == NULL) // Verifica se non c'è nessuna zona nella mappa
    {
        printf("Nessuna zona presente nella mappa.\n");
        printf("\n");
        return;
    }

    if (zone_create > 0) // Controlla se ci sono zone create nella mappa
    {
        zone_create--; // Decrementa il conteggio delle zone create
    }
    else // Se non ci sono zone create
    {
        printf("Non ci sono zone da eliminare.\n");
        return;
    }

    struct Zona_mappa *zona_da_cancellare = pLast; // Crea un puntatore chiamato "zona_da_cancellare" che punta a "pLast" (ultima zona nella lista)
    struct Zona_mappa *zona_precedente = pFirst;   //... Questo puntatore sarà utilizzato per trovare l'elemento precedente all'ultima zona

    // Trova il penultimo elemento nella lista
    while (zona_precedente->prossima_zona != pLast) // Il ciclo continua fino a quando l'elemento successivo non è uguale all'ultima zona, cioè fino a quando il puntatore "zona precedente" non punta a "pLast"
    {
        zona_precedente = zona_precedente->prossima_zona; // Il puntatore "zona_precedente" adesso punterà al campo "prossima_zona"
    }

    if (zona_da_cancellare == pFirst) // Controlla se "zona_da_cancellare" (cioè l'ultima zona da cancellare) è anche la prima zona nella lista
    {
        // Se l'ultima zona da cancellare è anche la prima nella lista, significa che l'unico elemento nella lista è stato cancellato
        // quindi per indicare che la lista è vuota, pFirst e pLast vengono impostati a NULL perchè non c'è più alcun elemento
        pFirst = NULL;
        pLast = NULL;
    }
    else // Se l'ultima zona da cancellare non è la prima nella lista fai il blocco di codice dell'else
    {
        // Rimuovi l'ultima zona
        pLast = zona_precedente;                 //"pLast" (il puntatore all'ultima zona) ora punterà a "zona_precedente" (cioè l'elemento precedente all'ultima zona nella lista)
        zona_precedente->prossima_zona = pFirst; // Il campo "prossima_zona" punterà a "pFirst" (la prima zona nella lista), così da mantenere la continuità della lista dopo la rimozione dell'ultimo elemento
    }

    //"nome ultima zona" è un puntatore a una stringa costante. Questa linea serve a ottenere il nome della zona che è stata cancellata
    const char *nome_ultima_zona = nome_zona(zona_da_cancellare->zona); // "->zona" indica che sto accedendo al valore del campo "zona" all'interno dell'oggetto "zona_da_cancellare". Questo valore rappresenta il tipo specifico di stanza che voglio cancellare, come "cucina", "soggiorno"...
    free(zona_da_cancellare);                                           // Serve a liberare la memoria che è stata precedentemente assegnata all'oggetto "zona_da_cancellare"
    printf("Ultima zona inserita (%s) è stata cancellata.\n", nome_ultima_zona);
    printf("\n");
}

static void stampa_mappa()
{
    system("clear");   // Pulisce lo schermo del terminale, assicurandosi che la stampa della mappa inizi su uno schermo vuoto
    if (pLast == NULL) // Controlla se la lista delle zone (pFirst e pLast) è vuota
    {
        printf("La mappa è vuota!\n"); // Se non ci sono zone, stampa questo messaggio
        printf("\n");
        return; // La funzione si interrompe senza eseguire il resto del codice
    }

    struct Zona_mappa *zona_corrente = pFirst; // Crea un nuovo puntatore chiamato "zona_corrente" e lo inizializza a pFirst (cioè all'inizio della lista delle zone). Questo puntatore sarà utilizzato per scorrere attraverso le zone nella mappa
    do
    { // All'interno del ciclo, vengono stampate le informazioni sulla zona corrente e poi viene spostato il puntatore "zona_corrente" alla prossima zona nella lista
        printf("\nTipo di zona: %s\n", nome_zona(zona_corrente->zona));
        printf("Oggetto nella zona: %s\n", nome_oggetto(zona_corrente->oggetto_zona));
        printf("Tipo di prova nella zona: %s\n", nome_prova(zona_corrente->prova));
        printf("\n");
        zona_corrente = zona_corrente->prossima_zona; // Sposto il puntatore "zona_corrente" alla "prossima_zona" nella lista
    } while (zona_corrente != pFirst);                // Questo ciclo viene fatto finchè "zona_corrente" == a "pFirst", così mi assicuro di stampare tutte le zone nella mappa
    // Ogni volta che attraversa una zona, stampa il tipo di zona, l'oggetto presente nella zona e il tipo di prova nella zona, e poi passa alla zona successiva. Ciò permette di visualizzare tutte le informazioni sulla mappa
}

static void chiudi_mappa()
{
    if (zone_create == 0) // Se non ho creato alcuna zona stampa il messaggio nell'if altrimenti stampa il messaggio nell'else
    {
        printf("Non hai ancora creato zone della mappa.\n");
        printf("\n");
    }
    else
    {
        printf("Fine della creazione della mappa\n");
    }
}

static void libera_mappa()
{

    if (pFirst == NULL) // Controlla se non ci sono zone nella mappa
    {
        return; // Non ci sono zone da deallocare
    }

    struct Zona_mappa *current = pFirst; // Creo il puntatore "current" che punterà a "pFirst" (primo elemento della lista)
    struct Zona_mappa *next;             // Creo il puntatore "next", verrà usato per memorizzare l'indirizzo del prossimo elemento nella lista

    do
    {
        next = current->prossima_zona; // Il puntatore "next" lo faccio puntare al campo "prossima_zona"
        free(current);                 // Serve a liberare la memoria che è stata precedentemente assegnata all'oggetto "current" (cioè l'elemento corrente)
        current = next;                // Il puntatore "current" lo faccio puntare al puntatore "next"
    } while (current != pFirst);       // Questo ciclo continua a fare ciò finché "current" non è uguale a "pFirst" (quindi finché non torna al primo elemento nella lista)

    pFirst = NULL;   // Imposta "pFirst" (puntatore al primo elemento) a NULL
    pLast = NULL;    // Imposta "pLast" (puntatore all'ultimo elemento) a NULL, quindi entrambi a NULL per indicare che la lista è ora vuota
    zone_create = 0; // Imposta "zone_create" (cioè il numero di zone create) a zero, perchè ora non ci sono più zone nella mappa
}

static void libera_giocatori()
{

    for (int i = 0; i < num_giocatori; i++) // Questo ciclo scorre attraverso l'array dei giocatori
    {
        if (giocatori[i] != NULL) // Controlla se "giocatori[i]" (cioè il giocatore all'indice i) esiste (non è NULL), quindi se c'è effettivamente un giocatore nella posizione indicata dall'indice i che dipende da quanti giocatori partecipano
        {
            free(giocatori[i]);  // Libera la memoria che è stata riservata per conservare le informazioni del giocatore nella posizione indicata dall'indice i
            giocatori[i] = NULL; // Dice al computer di non far puntare più il puntatore "giocatori[i]" a nessuna parte specifica della memoria
        }
    }
    num_giocatori = 0; // Resetta il numero totale dei giocatori a 0, indicando così che non ci sono più giocatori nel gioco
}

void gioca()
{
    system("clear"); // Pulisce il terminale

    if (zone_create == 0) // Controlla se la mappa è vuota
    {
        printf("La mappa è vuota! Non puoi iniziare il gioco.\n");
        return; // Esce dalla funzione se la mappa è vuota
    }

    printf("Inizia il gioco!\n");

    zona_caravan = malloc(sizeof(struct Zona_mappa)); // Crea un nuovo spazio di memoria nella quale inserire una zona della mappa (Caravan in questo caso)
    zona_caravan->zona = caravan;                     // Assegna il valore "caravan" al campo "zona" della struttura "zona_caravan"
    zona_caravan->prossima_zona = NULL;               // Faccio puntare il campo "prossima_zona" a NULL

    for (int i = 0; i < num_giocatori; i++) // Questa parte di codice sta facendo un ciclo attraverso l'array di giocatori e imposta la posizione di ciascun giocatore nella prima zona
    {
        giocatori[i]->posizione = pFirst; // Viene fatto puntare il campo "posizione" al puntatore "pFirst"
    }

    int turno = 0;                       // Assegna 0 alla variabile turno, questa variabile verrà usata per tenere tracia di quale turno si sta giocando
    int ordine_giocatori[num_giocatori]; // Viene dichiarato un array "ordine giocatori" con una dimensione pari a "num_giocatori" (numero di giocatori che sta giocando)
    struct Zona_mappa *Fantasma = NULL;  // Il puntatore "Fantasma" è stato inizializzato e sta puntando al valore NULL

    do // Questo ciclo do...while si ferma quando succede anche solo una di queste cose: si abbandona la partita, si trovano tutte e tre le prove, i giocatori non hanno più sanità mentale sufficiente
    {
        Fantasma = pLast; // Il puntatore "Fantasma" punterà al puntatore "pLast"
        turno++;          // Viene incrementato il turno
        printf("\nTurno numero (%d)\n\n", turno);

        do // Questo ciclo viene eseguito finchè puntatore "Fantasma" non diventa uguale al puntatore "pLast"
        {
            Fantasma->fantasma = 0;             // Assegno il valore 0 al campo "fantasma"
            Fantasma = Fantasma->prossima_zona; // Il puntatore "Fantasma" punterà al campo "prossima_zona"

        } while (Fantasma != pLast);

        for (int i = 0; i < num_giocatori; i++) // Ciclo per creare la "protezione della sanità mentale" per ciascun giocatore
        {
            protezione_sanita[i] = false; // Assegno false alla "protezione della sanità mentale" di ogni giocatore (indicato da i)
            avanza_giocatori[i] = 1;      // Assegno 1 alla variabile "avanza_giocatori" di ogni giocatore (indicato da i), così il giocatore puà avanzare nel suo turno
        }

        randomizza_giocatori(ordine_giocatori); // Viene randomizzato l'ordine dei giocatori, e quell'ordine randomizzato viene memorizzato nell'array "ordine_giocatori"

        printf("L'ordine dei giocatori è:");

        for (int i = 0; i < num_giocatori; i++) // Ciclo che viene eseguito fino a qunado non i non diventa uguale o maggiore del numero di giocatori
        {
            printf(" - %d", ordine_giocatori[i] + 1); // Viene stampato il valore dell'elemento nell'array "ordine_giocatori[i]", ho inserito il +1 perchè l'array inizia da 0
        }

        printf("\n");

        for (int i = 0; i < num_giocatori; i++) // Ciclo...
        {

            if (partita_abbandonata) // Controlla se la variabile "partita_abbandonata" è vera
            {
                continue; // Se la variabile "partita_abbandonata" è vera, il programma salta il resto del ciclo e il turno passerà al prossimo giocatore
            }

            int turno_del_giocatore = ordine_giocatori[i]; // Assegna il valore dell'array "ordine_giocatori all'indice i" alla variabile "turno_del_giocatore", così da capire quale giocatore è il prossimo a giocare

            gioca_turno(turno_del_giocatore); // La funzione "gioca_turno" sarà eseguita per il giocatore corrente, permettendo al giocatore di effettuare le azioni nel suo turno di gioco
        }

    } while (!partita_abbandonata && !(prova_EMF_trovata && prova_spirit_box_trovata && prova_videocamera_trovata) && !controllo_sanita());

    if ((prova_EMF_trovata && prova_spirit_box_trovata && prova_videocamera_trovata)) // Se vengono trovate tutte e tre le prove
    {
        gioco_vinto(); // Si vince
    }
    else
    {

        gioco_perso(); // Si perde
    }

    if (giocatori != NULL) // Se l'array "giocatori" non è vuoto (cioè è stato allocato in precedenza)
    {
        libera_giocatori(); // Libera la memoria occupata dall'array dei giocatori
    }

    if (zona != NULL) // Se il puntatore "zona" non è vuoto (cioè è stato allocato spazio di memoria per la mappa)
    {
        libera_mappa(); // Libera la memoria allocata precedentemente per la mappa di gioco. Solo se era stata allocata succede ciò
    }

    if (zona_caravan != NULL) // Se il puntatore "zona_caravan" non è vuoto (cioè è stato allocato spazio di memoria per la zona caravan)
    {
        free(zona_caravan);  // Libera la memoria precedentemente allocata per la zona caravan
        zona_caravan = NULL; // Assegna NULL al puntatore "zona_caravan" per evitare che "zona_caravan" punti a qualche zona di memoria non valida
    }

    // Queste variabili vengono resettate ai loro valori iniziali all'inizio di una nuova partita nel gioco
    zone_create = 0;                   // La variabile "zone_create" viene impostata a 0 indicando che al momento non ci sono zone nella mappa
    prova_EMF_trovata = false;         // Questa variabile viene impostata a false indicando che al momento nel gioco non è stata trovata la prova EMF
    prova_spirit_box_trovata = false;  //... al momento nel gioco non è stata trovata la prova spirit box
    prova_videocamera_trovata = false; //... al momento nel gioco non è stata trovata la prova videocamera
    prove_raccolte = 0;                // Imposta il numero di prove raccolte a zero, indicando che al momento nel gioco non è stata raccolta nessuna prova
    partita_abbandonata = false;       //... al momento nel gioco la partita non è stata abbandonata
}

static void gioca_turno(int i)
{
    int scelta;
    do
    {
        if (giocatori[i]->sanita_mentale == 0) // Se il campo "sanita_mentale" è uguale a 0
        {
            return; // Esci dalla funzione
        }

        scelta = leggi_numero_range("\nPremere:\n1. per tornare al caravan\n2. per stampare i tuoi dati\n3. per stampare i dati della zona in cui si è al momento\n4. per avanzare\n5. per raccogliere la prova\n6. per raccogliere l'oggetto\n7. per usare un oggetto che sta nel tuo zaino\n8. per cedere il turno al prossimo giocatore\n9. per abbandonare la partita\n10. per spostarsi nella stessa zona di un giocatore a tua scelta\n\n", 1, 10);

        switch (scelta) // Inizia una struttura di selezione basata sul valore di scelta
        {
        case 1:                                    // Se il giocatore sceglie 1
            decremento_sanita(i);                  // La sanità mentale del giocatore indicato dall'indice i viene ridotta
            if (giocatori[i]->sanita_mentale == 0) // Se il campo "sanita_mentale" del giocatore all'indice i è uguale a 0, il giocatore non può fare più azioni e la funzione termina
            {
                return; // Esci dalla funzione se la condizione dell'if è verificata
            }
            torna_caravan(i); // Fa tornare al caravan
            return;
        case 2:                  // Se il giocatore sceglie 2
            stampa_giocatore(i); // Stampa le info del giocatore
            break;               // Esce dallo switch
        case 3:                  // Se il giocatore sceglie 3
            stampa_zona(i);      // Stampa le info della zona
            break;
        case 4:                                    // Se il giocatore sceglie 4
            decremento_sanita(i);                  // Viene decrementata la sanità mentale del giocatore
            if (giocatori[i]->sanita_mentale == 0) // Se il campo "sanita_mentale" è uguale a zero, il giocatore non può fare più nulla
            {
                return;
            }

            if (avanza_giocatori[i] != 0) // Se l'array "avanza_giocatori all'indice i" è diverso da zero (e la sanità mentale del giocatore è superiore a 0)
            {
                avanza(i);             // Il giocatore avanza nella mappa
                avanza_giocatori[i]--; // Dopo che ha avanzato gli viene ridotto di uno il numero di avanzamenti che ha (ne ha solo uno)
                break;
            }
            else
            {
                printf("\nIl giocatore %d non può più avanzare per questo turno\n", i + 1); // Il messaggio stampato conterrà il numero del giocatore + 1 (perchè l'array inizia da zero)
                break;
            }

        case 5:                                    // Se il giocatore sceglie 5
            decremento_sanita(i);                  // Viene decrementata la sanità mentale del giocatore
            if (giocatori[i]->sanita_mentale == 0) // Se il campo "sanita_mentale" è uguale a zero, il giocatore non può fare più nulla
            {
                return;
            }
            raccogli_prova(i); // Funzione che fa raccogliere la prova al giocatore
            break;
        case 6:                                    // Se il giocatore sceglie 6
            decremento_sanita(i);                  // Viene decrementata la sanità mentale del giocatore
            if (giocatori[i]->sanita_mentale == 0) // Se il campo "sanita_mentale" è uguale a zero, il giocatore non può fare più nulla
            {
                return;
            }
            raccogli_oggetto(i); // Funzione che fa raccogliere un oggetto al giocatore
            break;
        case 7:                                    // Se il giocatore sceglie 7
            decremento_sanita(i);                  // Viene decrementata la sanità mentale del giocatore
            if (giocatori[i]->sanita_mentale == 0) // Se il campo "sanita_mentale" è uguale a zero, il giocatore non può fare più nulla
            {
                return;
            }
            usa_oggetto(i); // Funzione che permette al giocatore di usare l'oggetto
            break;
        case 8:       // Se il giocatore sceglie 8
            passa(i); // Funzione che permette al giocatore di far passare il proprio turno
            break;
        case 9:                         // Se il giocatore sceglie 9
            abbandona_partita();        // Funzione che permette al giocatore di abbandonare la partita
            partita_abbandonata = true; // Assegna il valore vero alla variabile "partita_abbandonata", la partita è stata abbandonata
            return;

        case 10:                                   // Se il giocatore sceglie 10
            decremento_sanita(i);                  // Viene decrementata la sanità mentale del giocatore
            if (giocatori[i]->sanita_mentale == 0) // Se il campo "sanita_mentale" è uguale a zero, il giocatore non può fare più nulla
            {
                return;
            }

            if (avanza_giocatori[i] != 0) // Se l'array "avanza_giocatori all'indice i" è diverso da zero (e la sanità mentale del giocatore è superiore a 0)
            {
                sposta_zona_giocatore(i); // Il giocatore può spostarsi nella zona di un altro giocatore a sua scelta, se non vuole spostarsi può scegliere la sua zona per rimanere nella zona dove stava
                avanza_giocatori[i]--;    // Dopo che ha avanzato gli viene ridotto di uno il numero di avanzamenti che ha (ne ha solo uno)
                break;
            }
            else
            {
                printf("\nIl giocatore %d non può spostarsi in altre zone per questo turno\n", i + 1); // Il messaggio stampato conterrà il numero del giocatore + 1 (perchè l'array inizia da zero)
                break;
            }

            break;

        default: // Opzione che viene attivata se scelta non coincide con nessuno dei casi precedentemente elencati nel blocco switch
            printf("Numero non valido.\n");
            break;
        }
    } while (scelta != 8);
}

static void randomizza_giocatori(int *ordine_giocatori)
{
    srand(time(NULL)); // Prepara il generatore di numeri casuali utilizzando l'orario corrente come punto di partenza

    for (int i = 0; i < num_giocatori; i++) // Ciclo che viene fatto finchè i non diventa maggiore o uguale a num_giocatori
    {
        ordine_giocatori[i] = i; // Assegno il valore di "i" all'array "ordine_giocatori[i]", quindi l'ordine dei giocatori è quello con cui sono stati inseriti nell'array
    }

    // Mischia l'ordine dei giocatori utilizzando l'algoritmo di Fisher-Yates
    for (int i = num_giocatori - 1; i > 0; i--) // Questo ciclo for parte dalla fine dell'array degli ordini dei giocatori infatti parte da num_giocatori - 1.
    {
        int j = rand() % i; // rand() % i genera un numero casuale tra 0 e i-1 (entrambi compresi), poi questo indice j verrà usato per scambiare gli elementi durante il mescolamento dell'array

        // Scambia gli indici i e j
        int temp = ordine_giocatori[i];            // Salvo il valore dell'array "ordine_giocatori[i]" nella variabile temp (una variabile temporanea)
        ordine_giocatori[i] = ordine_giocatori[j]; // Assegno all'elemento ordine_giocatori in posizione "i" il valore dell'elemento ordine_giocatori in posizione "j"
        ordine_giocatori[j] = temp;                // Assegno all'elemento ordine_giocatori in posizione "j" il valore salvato inizialmente nella variabile temp
    }
}

static void torna_caravan(int i)
{

    if (giocatori[i]->posizione->fantasma == 1) // Se il campo "fantasma" dell'elemento "posizione" nel giocatore all'indice "i" è uguale a 1
    {

        printf("\nIl giocatore %d non può entrare nel caravan perchè è presente il fantasma nella zona in cui si trova\n", i + 1);
        return; // Il giocatore non può avanzare nel caravan, quindi esce dalla funzione
    }

    giocatori[i]->posizione = zona_caravan; // Viene fatto puntare il campo "posizione" (dell'elemento "giocatori[i]") al puntatore "zona_caravan"
    printf("\nIl giocatore %s (%d) si è spostato nel caravan.\n\n", giocatori[i]->nome_giocatore, i + 1);

    int posizione_prova = -1;

    for (int j = 0; j < MAX_ZAINO; j++) // Ciclo che termina quando "j" è maggiore o uguale a "MAX_ZAINO"
    {
        // Questo if controlla se uno degli oggetti nello zaino del giocatore è uguale a "prova_EMF", "prova_spirit_box" o "prova_videocamera"
        if (giocatori[i]->zaino[j] == prova_EMF || giocatori[i]->zaino[j] == prova_spirit_box || giocatori[i]->zaino[j] == prova_videocamera)
        { // Se almeno uno di questi oggetti viene trovato nello zaino del giocatore

            posizione_prova = j; // La variabile "posizione_prova" viene impostata con il valore di "j"

            break; // Dopo aver trovato uno di questi oggetti il ciclo for viene interrotto immediatamente con l'istruzione break
        }
    }

    if (posizione_prova == -1) // Controlla se posizione_prova è ancora -1, ciò significa che il giocatore non ha nessuna delle prove necessarie nel suo zaino
    {
        printf("Non c'è nessun prova\n");
        giocatori[i]->posizione = pFirst; // Il campo "posizione" dell'elemento giocatori[i] viene fatto puntare al puntatore "pFirst", il giocatore viene riportato nella prima zona della mappa
        return;                           // Grazie a questo return viene impedito al giocatore di procedere ulteriormente nel gioco senza avere le prove richieste
    }

    if (giocatori[i]->zaino[posizione_prova] == prova_EMF) // Controlla se l'oggetto nel zaino del giocatore nella "posizione_prova" è uguale alla "prova_EMF"
    {
        if (prova_EMF_trovata == false) // Se la prova EMF non è stata ancora trovata
            prove_raccolte++;

        prova_EMF_trovata = true; // Qui viene impostata a true per indicare che la prova EMF è stata trovata con successo
        printf("Hai consegnato con successo la prova EMF\n");

        if (!prova_spirit_box_trovata) // Se la prova spirit box non è stata ancora trovata
        {
            giocatori[i]->zaino[posizione_prova] = spirit_box; // Il giocatore all'indice "i" nel suo zaino alla posizione specificata da "posizione_prova" ottiene l'oggetto "spirit_box"
            printf("Il giocatore ha ottenuto spirit box\n");
            giocatori[i]->posizione = pFirst; // Il campo "posizione" dell'elemento giocatori all'indice i viene fatto puntare a "pFirst", così il giocatore torna nella prima zona della mappa
            printf("Il giocatore è tornato nella zona %s\n", nome_zona(pFirst->zona));
            return;
        }

        if (!prova_videocamera_trovata) // Se la prova videocamera non è stata ancora trovata
        {
            giocatori[i]->zaino[posizione_prova] = videocamera; // Il giocatore all'indice "i" nel suo zaino alla posizione specificata da "posizione_prova" ottiene l'oggetto "videocamera"
            printf("Il giocatore ha ottenuto videocamera\n");
            giocatori[i]->posizione = pFirst; // Il campo "posizione" dell'elemento giocatori all'indice i viene fatto puntare a "pFirst", così il giocatore torna nella prima zona della mappa
            printf("Il giocatore è tornato nella zona %s\n", nome_zona(pFirst->zona));
            return;
        }
    }

    if (giocatori[i]->zaino[posizione_prova] == prova_spirit_box) // Controlla se l'oggetto nel zaino del giocatore nella "posizione_prova" è uguale alla "prova_spirit_box"
    {
        if (prova_spirit_box_trovata == false) // Se la prova spirit box non è stata ancora trovata
            prove_raccolte++;

        prova_spirit_box_trovata = true; // Qui viene impostata a true per indicare che la prova spirit box è stata trovata con successo
        printf("Hai consegnato con successo la prova spirit box\n");

        if (!prova_EMF_trovata) // Se la prova EMF non è stata ancora trovata
        {
            giocatori[i]->zaino[posizione_prova] = EMF; // Il giocatore all'indice "i" nel suo zaino alla posizione specificata da "posizione_prova" ottiene l'oggetto "EMF"
            printf("Il giocatore ha ottenuto EMF\n");
            giocatori[i]->posizione = pFirst; // Il campo "posizione" dell'elemento giocatori all'indice i viene fatto puntare a "pFirst", così il giocatore torna nella prima zona della mappa
            printf("Il giocatore è tornato nella zona %s\n", nome_zona(pFirst->zona));
            return;
        }

        if (!prova_videocamera_trovata) // Se la prova videocamera non è stata ancora trovata
        {
            giocatori[i]->zaino[posizione_prova] = videocamera; // Il giocatore all'indice "i" nel suo zaino alla posizione specificata da "posizione_prova" ottiene l'oggetto "videocamera"
            printf("Il giocatore ha ottenuto videocamera\n");
            giocatori[i]->posizione = pFirst; // Il campo "posizione" dell'elemento giocatori all'indice i viene fatto puntare a "pFirst", così il giocatore torna nella prima zona della mappa
            printf("Il giocatore è tornato nella zona %s\n", nome_zona(pFirst->zona));
            return;
        }
    }

    if (giocatori[i]->zaino[posizione_prova] == prova_videocamera) // Controlla se l'oggetto nel zaino del giocatore nella "posizione_prova" è uguale alla "videocamera"
    {
        if (prova_videocamera_trovata == false) //...
            prove_raccolte++;

        prova_videocamera_trovata = true; //...
        printf("Hai consegnato con successo la prova videocamera\n");

        if (!prova_EMF_trovata) //...
        {
            giocatori[i]->zaino[posizione_prova] = EMF; //...
            printf("Il giocatore ha ottenuto EMF\n");
            giocatori[i]->posizione = pFirst; //...
            printf("Il giocatore è tornato nella zona %s\n", nome_zona(pFirst->zona));
            return;
        }

        if (!prova_spirit_box_trovata) //...
        {
            giocatori[i]->zaino[posizione_prova] = spirit_box; //...
            printf("Il giocatore ha ottenuto spirit box\n");
            giocatori[i]->posizione = pFirst; //...
            printf("Il giocatore è tornato nella zona %s\n", nome_zona(pFirst->zona));
            return;
        }
    }
}

static void stampa_giocatore(int i)
{ // Vengono stampati tutti i dati del giocatore
    printf("\nGiocatore numero: %d\n\n", i + 1);
    printf("Nome: %s\n\n", giocatori[i]->nome_giocatore);
    printf("La sanità mentale è: %d\n\n", giocatori[i]->sanita_mentale);
    printf("Lo zaino contiene i seguenti oggetti: \n\n%s\n%s\n%s\n%s\n\n", mostra_oggetti_con_nome(giocatori[i]->zaino[0]), mostra_oggetti_con_nome(giocatori[i]->zaino[1]), mostra_oggetti_con_nome(giocatori[i]->zaino[2]), mostra_oggetti_con_nome(giocatori[i]->zaino[3]));
    printf("Posizione: %s\n", nome_zona(giocatori[i]->posizione->zona));
}

static void stampa_zona(int i)
{ // Vengono stampati tutti i dati della zona, anche il nome della prossima zona
    printf("\nNome: %s\n\n", nome_zona(giocatori[i]->posizione->zona));
    printf("Oggetto zona: %s\n\n", nome_oggetto(giocatori[i]->posizione->oggetto_zona));
    printf("Prova: %s\n\n", nome_prova(giocatori[i]->posizione->prova));
    printf("Nome prossima zona: %s\n", nome_zona(giocatori[i]->posizione->prossima_zona->zona));
}

static void avanza(int i)
{

    struct Zona_mappa *zona_attuale = giocatori[i]->posizione; // Viene fatto puntare il puntatore "zona_attuale" al campo "posizione" dell'oggetto giocatori all'indice i. "zona_attuale" ora punta alla zona in cui il giocatore si trova attualmente

    if (giocatori[i]->posizione->prossima_zona == NULL) // Se la "prossima zona" in cui il giocatore dovrebbe avanzare è NULL, il che significa che il giocatore è arrivato alla fine della mappa
        giocatori[i]->posizione = pFirst;               // Il giocatore viene riportato alla prima zona della mappa

    giocatori[i]->posizione = zona_attuale->prossima_zona; // Qui il giocatore viene spostato nella "prossima zona" sulla mappa. "zona_attuale" è stata utilizzata per mantenere il riferimento alla zona precedente prima di avanzare

    int valore_casuale_prova = rand() % 100; // Genera casualmente una prova nella zona in cui il giocatore è appena arrivato

    if (valore_casuale_prova < 40) // Se il valore casuale è inferiore a 40 (sarebbe il 40%)
    {
        giocatori[i]->posizione->prova = nessuna_prova; // Non c'è alcuna prova nella zona
    }
    else
    {
        giocatori[i]->posizione->prova = rand() % (NUM_TIPI_PROVA - 1) + 9; // Viene assegnato casualmente uno dei tipi di prova disponibili, +9 perchè prova_EMF=9, quindi il range inizia da 9, quindi verrà scelto casualmente un numero tra 9 e 11
    }

    printf("\nIl giocatore %s è avanzato nella zona %s\n", giocatori[i]->nome_giocatore, nome_zona(giocatori[i]->posizione->zona));
}

static void raccogli_prova(int i)
{

    if (giocatori[i]->posizione->prova == prova_EMF) // Controlla se il giocatore nella sua zona ha la prova EMF
    {
        for (int k = 0; k < MAX_ZAINO; k++) // Ciclo che scorre attraverso l'array zaino
        {
            if ((giocatori[i]->zaino[k]) + 9 == prova_EMF) // Controlla se l'oggetto nell'array "zaino" del giocatore è la prova EMF (+9 perchè prova_EMF=9 su enum Tipo_prova)
            {

                giocatori[i]->zaino[k] = prova_EMF; // Assegna alla posizione k nell'array "zaino" del giocatore la prova EMF

                printf("\nLa prova EMF è stata raccolta con successo\n");
                appare_il_fantasma(i); // Dopo che si raccoglie la prova questa funzione fa apparire il fantasma (con una certa probabilità)
                return;
            }
            else
            {
                printf("\nIl giocatore non ha lo strumento necessario per raccogliere la prova EMF\n");
                return;
            }
        }
    }

    if (giocatori[i]->posizione->prova == prova_spirit_box) //...
    {
        for (int k = 0; k < MAX_ZAINO; k++) //...
        {
            if ((giocatori[i]->zaino[k]) + 9 == prova_spirit_box) //...
            {

                giocatori[i]->zaino[k] = prova_spirit_box; //...

                printf("\nLa prova spirit box è stata raccolta con successo\n");
                appare_il_fantasma(i); //...
                return;
            }
            else
            {
                printf("\nIl giocatore non ha lo strumento necessario per raccogliere la prova spirit box\n");
                return;
            }
        }
    }

    if (giocatori[i]->posizione->prova == prova_videocamera) //...
    {
        for (int k = 0; k < MAX_ZAINO; k++) //...
        {
            if ((giocatori[i]->zaino[k]) + 9 == prova_videocamera) //...
            {

                giocatori[i]->zaino[k] = prova_videocamera; //...

                printf("\nLa prova videocamera è stata raccolta con successo\n");
                appare_il_fantasma(i); //...
                return;
            }
            else
            {
                printf("\nIl giocatore non ha lo strumento necessario per raccogliere la prova videocamera\n");
                return;
            }
        }
    }

    if (giocatori[i]->posizione->prova == nessuna_prova) // Verifica se il campo "prova" dell'oggetto "posizione" dell'elemento "giocatori[i]" è uguale a nessuna_prova
    {
        printf("\nNella zona non è presente nessuna prova da raccogliere\n");
        return;
    }
}

static void appare_il_fantasma(int i)
{

    int probabilita_base;

    if (livello_difficolta == 1)
        probabilita_base = 5; // Questa è la probabilità base per la difficoltà 1

    if (livello_difficolta == 2)
        probabilita_base = 10; // Questa è la probabilità base per la difficoltà 2

    if (livello_difficolta == 3)
        probabilita_base = 20; // Questa è la probabilità base per la difficoltà 3

    // Grazie alla linea in cui viene assegnata la probabilità alla variabile "probabilita_apparizione" essa:
    // quando si raccolgono 0 prove diventa 5, poi a 1 prova raccolta diventa 15 poi a 2 prove raccolte diventa 25
    // quando si raccolgono 0 prove diventa 10, poi a 1 prova raccolta diventa 30 poi a 2 prove raccolte diventa 50
    // quando si raccolgono 0 prove diventa 20, poi a 1 prova raccolta diventa 60 poi a 2 prove raccolte diventa 100 (100% significa che il fantasma appare per forza)

    int probabilita_apparizione = probabilita_base * (1 + (prove_raccolte * 2));

    int apparizione_fantasma = rand() % 100; //"apparizione_fantasma" viene generata casualmente

    if (apparizione_fantasma < probabilita_apparizione) // Controlla se il numero casuale "apparizione_fantasma" è minore della "probabilità_apparizione"
    {
        giocatori[i]->posizione->fantasma = 1;                                                     // Imposta il campo "fantasma" del puntatore "posizione" puntato dall'elemento giocatori all'indice i a 1, indicando che il fantasma è ora presente in quella zona fino alla fine del turno
        printf("il fantasma è apparso nella zona %s\n", nome_zona(giocatori[i]->posizione->zona)); // Il fantasma appare nella zona dove si trova il giocatore
        int sanita_mentale_diminuzione = 15 * livello_difficolta;                                  // Verrà usata per togliere 15, 30 o 45, a seconda del livello di difficoltà scelto

        for (int j = 0; j < num_giocatori; j++) // Ciclo che continua fino a quando j non diventa maggiore o uguale a num_giocatori
        {
            if (giocatori[j]->posizione->zona == giocatori[i]->posizione->zona) // Se la "zona" in cui si trova il "giocatore j" è uguale alla "zona" in cui si trova il "giocatore i"
            {

                if (protezione_sanita[j] == true) // Se la "sanità mentale" del "giocatore j" non è diminuita
                {
                    printf("Il fantasma non ha provocato nessun decremento di sanità al giocatore %d in quanto il sale lo ha protetto\n", j + 1);
                    continue; // Il codice sottostante al continue verrà saltato per quel particolare giocatore j e si passerà alla valutazione del prossimo giocatore j nel ciclo
                }

                if (giocatori[j]->sanita_mentale <= sanita_mentale_diminuzione) // Controlla se la "sanità mentale" del giocatore è così bassa da essere inferiore o uguale alla "sanita_mentale_diminuzione" (quantità di sanità mentale che verrà sottratta)
                {
                    giocatori[j]->sanita_mentale = 0; // La "sanità mentale" del giocatore j viene impostata a 0, quindi muore
                    printf("Il giocatore %d è morto\n", j + 1);
                }
                else
                {
                    printf("La sanità del giocatore %d passa da (%d) a ", j + 1, giocatori[j]->sanita_mentale); // Verrà mostrata la sanità mentale prima di diminuire
                    giocatori[j]->sanita_mentale -= sanita_mentale_diminuzione;                                 // Qui viene diminuita la sanità mentale del giocatore
                    printf("(%d)\n", giocatori[j]->sanita_mentale);                                             // Verrà mostrata la sanità mentale dopo essere diminuita
                }
            }
        }
    }
}

static void raccogli_oggetto(int i)
{

    if (giocatori[i]->posizione->oggetto_zona == nessun_oggetto) // Controlla se nella zona dove si trova il giocatore non c'è alcun oggetto
    {
        printf("\nNon è presente nessun oggetto nella zona\n");
        return;
    }

    for (int j = 0; j < MAX_ZAINO; j++) // Ciclo che scorre lo zaino del giocatore
    {
        if (giocatori[i]->zaino[j] == nessun_oggetto) // Controlla se nello "zaino del giocatore all'indice j" c'è nessun oggetto, quindi se c'è spazio per raccogliere un oggetto
        {
            giocatori[i]->zaino[j] = giocatori[i]->posizione->oggetto_zona; // Se c'è spazio nello "zaino", raccoglie "l'oggetto dalla zona" e lo mette nello zaino del giocatore
            printf("\nOggetto (%s) raccolto con successo\n", mostra_oggetti_con_nome(giocatori[i]->zaino[j]));
            giocatori[i]->posizione->oggetto_zona = nessun_oggetto; // Adesso l'oggetto che c'era in quella zona non c'è più
            return;
        }
    }
    // Viene mostrato questo printf se nello zaino non c'è uno spazio vuoto
    printf("Lo zaino è pieno, quindi non è stato possibile raccogliere l'oggetto %s\n", mostra_oggetti_con_nome(giocatori[i]->posizione->oggetto_zona));
}

static void usa_oggetto(int i)
{
    int scelta_oggetto;
    do
    {

        printf("\nLo zaino contiene i seguenti oggetti: \n(1) %s\n(2) %s\n(3) %s\n(4) %s\n\n", mostra_oggetti_con_nome(giocatori[i]->zaino[0]), mostra_oggetti_con_nome(giocatori[i]->zaino[1]), mostra_oggetti_con_nome(giocatori[i]->zaino[2]), mostra_oggetti_con_nome(giocatori[i]->zaino[3]));

        printf("Effetti degli oggetti:\n\nsale: se si usa il sale, se il fantasma apparirà non provocherà nessun decremento di sanità mentale\n\ncalmanti: aumenta di 40 punti la sanità mentale.\n\n100 dollari: se si usano i dollari, al posto dei dollari nello zaino compare un oggetto a caso tra calmante e sale.\n\ncoltello: se si usa il coltello e la propria sanità mentale è sotto 30, si uccidono tutti gli altri membri nella zona in cui ci si trova (se ci sono).\n\nadrenalina: se si usa adrenalina si può avanzare una volta in più\n");

        scelta_oggetto = leggi_numero_range("\nScegli l'oggetto dallo zaino inserendo il numero corrispondente (premere 0 per uscire dallo zaino):\n\n", 0, 4);

        int oggetto_da_usare = giocatori[i]->zaino[scelta_oggetto - 1]; // Il valore del campo "zaino" dell'elemento "giocatori[i]" all'indice scelta_oggetto - 1 (perchè l'array inizia da 0) viene assegnato alla variabile "oggetto_da_usare". Si è scelto l'oggetto che si vuole usare dallo zaino

        switch (oggetto_da_usare) // Verifica il valore della variabile "oggetto_da_usare", a seconda del suo valore, verrà eseguito un determinato case
        {

        case sale:

            printf("Il giocatore ha usato il sale\n");
            printf("Nel caso di apparizione del fantasma la tua sanità mentale non verrà decrementata\n");
            protezione_sanita[i] = true; // Il giocatore all'indice i è protetto

            giocatori[i]->zaino[scelta_oggetto - 1] = nessun_oggetto; // Il campo "zaino all'indice scelta oggetto -1" viene impostato a "nessun_oggetto", l'oggetto che il giocatore ha selezionato per usarlo viene rimosso dallo zaino

            printf("Il sale si è consumato\n");

            break;

        case calmanti:

            printf("Il giocatore ha usato i calmanti\n");
            printf("La tua sanità mentale è aumentata di 40 punti\n");

            if (giocatori[i]->sanita_mentale >= 215) // Controlla che il campo "sanita_mentale" del giocatore i sia maggiore o uguale a 215
            {

                giocatori[i]->sanita_mentale = 255; // Il campo "sanita_mentale" viene impostato a 255
                printf("La tua sanità mentale ha raggiunto il massimo\n");
            }
            else
            {
                giocatori[i]->sanita_mentale = giocatori[i]->sanita_mentale + 40; // La sanità mentale aumentata di 40
            }

            giocatori[i]->zaino[scelta_oggetto - 1] = nessun_oggetto; // L'oggetto che il giocatore ha selezionato per usarlo viene rimosso dallo zaino
            printf("I calmanti si sono consumati\n");

            break;

        case cento_dollari:

            printf("Il giocatore ha usato i 100 dollari\n");
            int risultato = rand() % 2; // Il risultato può essere o 0 o 1 in modo casuale

            if (risultato == 0) // Se il risultato è 0
            {

                printf("Nel tuo zaino è apparso il sale\n");
                giocatori[i]->zaino[scelta_oggetto - 1] = sale; // Nello slot dello zaino ci mette il sale al posto dei cento dollari
            }
            else
            {
                printf("Nel tuo zaino sono apparsi dei calmanti\n");
                giocatori[i]->zaino[scelta_oggetto - 1] = calmanti; // Nello slot dello zaino ci mette i calmanti al posto dei cento dollari
            }

            break;

        case coltello:

            printf("Il giocatore ha usato il coltello\n");

            if (giocatori[i]->sanita_mentale <= 30) // Controlla che il campo "sanita_mentale" del giocatore i sia minore o uguale a 30
            {
                for (int k = 0; k < num_giocatori; k++) // Ciclo che viene eseguito per ciascun giocatore
                {
                    if (k == i) // Controlla se l'indice del giocatore k è uguale all'indice del giocatore i che ha usato il coltello
                    {
                        continue; // Se il giocatore ha usato il coltello allora si esce dal for
                    }

                    if (giocatori[i]->posizione == giocatori[k]->posizione) // Se il campo "posizione" del giocatore i è uguale al campo "posizione" del giocatore k
                    {
                        giocatori[k]->sanita_mentale = 0; // La sanità mentale del giocatore k scende a 0
                        printf("Il giocatore %d è morto\n", k + 1);
                    }
                }

                giocatori[i]->zaino[scelta_oggetto - 1] = nessun_oggetto; // L'oggetto che il giocatore ha selezionato per usarlo viene rimosso dallo zaino
                printf("Il coltello si è rotto\n");
            }
            else
            {
                printf("Il coltello non ha effetto\n");
            }

            break;

        case adrenalina:

            printf("Il giocatore ha usato adrenalina\n");
            avanza_giocatori[i]++; // Questo contatore tiene traccia del numero di passi extra che il giocatore può avanzare durante il suo turno

            printf("L'adrenalina si è consumata\n");
            giocatori[i]->zaino[scelta_oggetto - 1] = nessun_oggetto; // L'oggetto che il giocatore ha selezionato per usarlo viene rimosso dallo zaino
            break;

        default:

            printf("\nQuesto oggetto non ha nessun effetto\n");

            break;
        }
    } while (scelta_oggetto != 0); // Il ciclo do...while si interrompe quando scelta_oggetto diventa 0
    system("clear");
}

static const char *mostra_oggetti_con_nome(int posizione)
{
    switch (posizione)
    {

    case EMF:
        return "EMF";
    case spirit_box:
        return "spirit_box";
    case videocamera:
        return "videocamera";
    case calmanti:
        return "calmanti";
    case sale:
        return "sale";
    case adrenalina:
        return "adrenalina";
    case cento_dollari:
        return "cento_dollari";
    case coltello:
        return "coltello";
    case nessun_oggetto:
        return "nessun_oggetto";
    case prova_EMF:
        return "prova_EMF";
    case prova_spirit_box:
        return "prova_spirit_box";
    case prova_videocamera:
        return "prova_videocamera";
    case nessuna_prova:
        return "nessuna_prova";
    }

    return "Sconosciuto"; // Se il valore della variabile posizione non corrisponde a nessuno dei casi specificati nello switch, la funzione restituirà la stringa "Sconosciuto"
}

static void passa(int i)
{
    printf("\nTurno del giocatore %d finito\n", i + 1);
    return;
}

static void abbandona_partita(void)
{
    printf("\nHai abbandonato la partita\n");
    return;
}

static bool controllo_sanita(void)
{
    int giocatori_senza_sanita = 0;         // Tiene traccia del numero di giocatori che hanno perso completamente la loro sanità mentale
    for (int i = 0; i < num_giocatori; i++) // Ciclo eseguito per ogni giocatore
    {

        if (giocatori[i]->sanita_mentale == 0) // Controlla per ogni giocatore se la sua sanità mentale è uguale a 0
        {
            giocatori_senza_sanita++;
        }
    }

    if (giocatori_senza_sanita == num_giocatori) // Controlla se tutti i giocatori hanno perso la propria sanità mentale
    {
        return true;
    }
    return false; // Significa che almeno un giocatore non ha perso completamente la sua sanità mentale
}

static void decremento_sanita(int i)
{

    int decremento = rand() % 100; //"decremeto" verrà impostato a un numero compreso tra 0 e 99 (inclusi) in maniera casuale
    if (decremento < 20)           // Controlla se il valore generato casualmente di "decremento" è minore di 20
    {
        if (giocatori[i]->sanita_mentale <= 15) // Se la sanità mentale del giocatore è già minore o uguale a 15
        {
            giocatori[i]->sanita_mentale = 0; // La sanità mentale viene azzerata e il giocatore i muore
            printf("Il giocatore %d è morto\n", i + 1);
        }
        else
        {
            printf("\nLa sanità del giocatore %d passa da (%d) ", i + 1, giocatori[i]->sanita_mentale);
            giocatori[i]->sanita_mentale -= 15;               // Viene sottratta 15 di sanità mentale
            printf("a (%d)\n", giocatori[i]->sanita_mentale); // Viene fatto vedere che la sanità mentale del giocatore i passa a quella decrementata
        }
    }
}

static void sposta_zona_giocatore(int i)
{

    printf("\nScegli in quale posizione ti vuoi spostare:\n");
    for (int j = 0; j < num_giocatori; j++) // Ciclo che scorre attraverso tutti i giocatori
    {
        printf("\nPosizione del giocatore (%d)", j + 1); // Per ogni giocatore, stampa il suo numero di indice nel menu di scelta, in modo che il giocatore possa vedere quale numero corrisponde a quale giocatore
        printf("\n");
    }
    printf("\n");
    int scelta = leggi_numero_range("", 1, num_giocatori);
    printf("\nIl giocatore %d si è spostato da %s a ", i + 1, nome_zona(giocatori[i]->posizione->zona)); // Stampa un messaggio che indica da quale zona il giocatore si sta spostando
    giocatori[i]->posizione = giocatori[scelta - 1]->posizione;                                          // Qui avviene l'effettivo spostamento del giocatore. Il campo "posizione" del giocatore i viene impostato uguale al campo "posizione" del giocatore scelto
    printf("%s\n", nome_zona(giocatori[i]->posizione->zona));                                            // Stampa il nome della nuova zona in cui il giocatore si è spostato
}

static void gioco_vinto(void)
{

    printf("\n\n\n\n   _____ _                         _       _        _ \n");
    printf("  / ____(_)                       (_)     | |      | |\n");
    printf(" | |  __ _  ___   ___ ___   __   ___ _ __ | |_ ___ | |\n");
    printf(" | | |_ | |/ _ \\ / __/ _ \\  \\ \\ / / | '_ \\| __/ _ \\| |\n");
    printf(" | |__| | | (_) | (_| (_) |  \\ V /| | | | | || (_) |_|\n");
    printf("  \\_____|_|\\___/ \\___\\___/    \\_/ |_|_| |_|\\__\\___/(_)\n\n\n\n\n");
}

static void gioco_perso(void)
{

    printf("\n\n\n\n   _____ _                                                  \n");
    printf("  / ____(_)                                                 \n");
    printf(" | |  __ _  ___   ___ ___    _ __   ___ _ __ ___  ___       \n");
    printf(" | | |_ | |/ _ \\ / __/ _ \\  | '_ \\ / _ \\ '__/ __|/ _ \\      \n");
    printf(" | |__| | | (_) | (_| (_) | | |_) |  __/ |  \\__ \\ (_) | _ _ \n");
    printf("  \\_____|_|\\___/ \\___\\___/  | .__/ \\___|_|  |___/\\___(_|_|_)\n");
    printf("                            | |                             \n");
    printf("                            |_|                             \n\n\n\n\n");
}

void termina_gioco()
{
    system("clear");
    if (giocatori != NULL) // Controlla se il puntatore "giocatori" non è vuoto (NULL)
    {
        libera_giocatori(); // Libera la memoria occupata dagli oggetti giocatore
    }

    if (zona != NULL) // Controlla se il puntatore "zona" non è vuoto (NULL)
    {
        libera_mappa(); // Libera la memoria occupata dalla mappa del gioco
    }

    if (zona_caravan != NULL) // Controlla se il puntatore "caravan" non è vuoto (NULL)
    {
        free(zona_caravan);  // Libera la memoria occupata dal puntatore "zona_caravan"
        zona_caravan = NULL; // Imposta il puntatore "zona_caravan" a NULL dopo la deallocazione per evitare problemi di gestione della memoria
    }

    printf("Grazie per aver giocato! Arrivederci!\n\n");
}