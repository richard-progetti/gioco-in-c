# Come compilare ed eseguire il gioco

Per eseguire il gioco, è necessario compilare il codice sorgente in un file eseguibile. È richiesto un compilatore C come gcc.

## 1. Prerequisiti

Su sistemi Ubuntu/Debian, se gcc non è installato, può essere installato tramite:

sudo apt update
sudo apt install build-essential

## 2. Compilazione

Dalla cartella del progetto, viene eseguito il seguente comando per generare l’eseguibile. Il comando compila main.c e gamelib.c, utilizzando le definizioni presenti in gamelib.h:

gcc main.c gamelib.c -o gioco

## 3. Esecuzione

Dopo la compilazione, il gioco può essere avviato con:

./gioco
