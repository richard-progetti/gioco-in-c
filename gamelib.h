// Definizione di costanti
#define MAX_NOME 21 // Lunghezza massima per il nome del giocatore
#define MAX_ZAINO 4 // Numero massimo di oggetti che il giocatore può portare nello zaino

// Dichiarazioni delle funzioni
void imposta_gioco();
void gioca();
void termina_gioco(); //Si occupa di pulire la memoria utilizzata dal gioco e di dire addio ai giocatori una volta che il gioco è terminato

int leggi_numero_range(const char *messaggio, int min, int max); // Funzione per leggere un numero all'interno di un intervallo
void pulisci_input_buffer(void);                                 // Funzione per pulire il buffer di input

// Definizione di enumerazioni (insiemi di costanti con nomi associati)
enum Tipo_oggetto_iniziale
{
    EMF = 0,
    spirit_box,
    videocamera,
    calmanti,
    sale
};

enum Tipo_oggetto_zona
{
    adrenalina = 5,
    cento_dollari,
    coltello,
    nessun_oggetto
};

enum Tipo_zona
{
    caravan,
    cucina,
    soggiorno,
    camera,
    bagno,
    garage,
    seminterrato
};

enum Tipo_prova
{
    prova_EMF = 9,
    prova_spirit_box,
    prova_videocamera,
    nessuna_prova
};

// Dichiarazione di una struttura per rappresentare una zona nella mappa del gioco
struct Zona_mappa
{
    enum Tipo_zona zona;
    enum Tipo_oggetto_zona oggetto_zona;
    enum Tipo_prova prova;
    struct Zona_mappa *prossima_zona; // Puntatore alla prossima zona nella mappa
    int fantasma; // Questo campo fantasma è utilizzato per rappresentare se il fantasma è presente in una determinata zona (1 se è presente, 0 se non è presente)
};

// Dichiarazione di una struttura per rappresentare un giocatore nel gioco
struct Giocatore
{
    char nome_giocatore[MAX_NOME];
    unsigned char sanita_mentale;
    struct Zona_mappa *posizione; // Puntatore alla struttura "Zona_mappa"
    unsigned char zaino[MAX_ZAINO]; // Array di oggetti nello zaino del giocatore
};