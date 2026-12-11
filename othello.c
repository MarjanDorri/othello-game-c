/**
 * Praktikum Informatik 1
 *
 *
 * @file othello.c
 *
 * Die Funktionen fuer das Spiel Othello
 */

/**
* @mainpage Othello
*
* Dokumentation des Spiels Othello im Rahmen des Praktikums Informatik 1.
*
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "config.h"
#include "test.h"
#include "othelloKI.h"


/**
 * @brief Funktion zur ersten Initialisierung eines neuen Spielfelds
 *
 * Diese Funktion fuellt ein existierendes Spielfeld mit Nullen und erzeugt die Startaufstellung.
 *
 * @param board Spielfeld, das initialisiert wird
 */
void initializeBoard(int board[HEIGHT][WIDTH])
{
    for (int j = 0; j < HEIGHT; j++)
        {
            for(int i = 0; i < WIDTH; i++)
            {
                board[j][i] = 0;
            }
        }
        board[HEIGHT / 2 - 1][WIDTH / 2 - 1] = 1;
        board[HEIGHT / 2][WIDTH / 2 - 1] = 2;
        board[HEIGHT / 2 - 1][WIDTH / 2] = 2;
        board[HEIGHT / 2][WIDTH / 2] = 1;
}



/**
* @brief Ausgabe des Spielfelds auf der Konsole
*
* Ausgabe des aktuellen Spielfelds, 0 bedeutet leeres Feld, 1 ist Spieler 1 und 2 ist Spieler2
* Kreuze symbolisieren Spieler 1, waehrend Kreise Spieler 2 symbolisieren
*
*  @param board  Spielfeld, das ausgeben wird
*/
void showBoard(const int board[HEIGHT][WIDTH])
{
    printf("   | ");

    //Start bei ASCII 65 = A
    for (int i = 65; i < 65 + WIDTH; ++i)
        printf("%c | ", (char) i);

    printf("\n");

    for (int j = 0; j < HEIGHT; ++j)
    {
        for(int i = 0; i < WIDTH; ++i)
        {
            printf("---+");
        }
        printf("---+\n");

        printf(" %d |", j + 1);
        for (int i = 0; i < WIDTH; ++i)
        {
            switch (board[j][i])
            {
                case 0:
                    printf("   ");
                    break;
                case 1:
                    printf(" X ");
                    break;
                case 2:
                    printf(" O ");
                    break;
                default:
                    printf("Unzulaessige Daten im Spielfeld!\n");
                    printf("Abbruch .... \n");
                    exit(0);
                    break;
            }
            printf("|");
        };  //for i
        printf("\n");
    }  //for j
}

/**
 * @brief Prueft, wer Gewinner ist
 *
 * Zaehlt alle Steine auf dem Feld
 *
 * @param board Aktuelles Spielfeld, fuer das der Gewinner ermittelt wird
 * @return 0 bei Unentschieden, 1 wenn Spieler 1 gewinnt, 2 wenn Spieler 2 gewinnt.
 */
int winner(const int board[HEIGHT][WIDTH])
{
    int counterPlayer1 = 0;
    int counterPlayer2 = 0;

    for (int j = 0; j < HEIGHT; ++j)
    {
        for (int i = 0; i < WIDTH; ++i)
        {
            if (board[j][i] == 1)
            {
                ++counterPlayer1;
            }
            if (board[j][i] == 2)
            {
                ++counterPlayer2;
            }

        }
    }

    if (counterPlayer1 == counterPlayer2)
    {
        return 0;
    }
    if (counterPlayer1 < counterPlayer2)
    {
        return 2;
    }
    else
    {
        return 1;
    }
}

/**
* @brief Ueberprueft fuer zwei Indizes, ob sie auf dem Spielfeld sind
*
* @param posX Index fuer die Spalte
* @param posY Index fuer die Zeile
* @return true, wenn Spalte und Zeile innerhalb des Spielfelds sind, sonst false
*/
//111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111
bool onBoard(const int posX, const int posY) // Zeile 70 test.c
{
    if ((0<= posX && posX < WIDTH) && ( 0<=posY && posY < HEIGHT)){
        return true;
    }
    else {
        return false;  
    }
}


/**
 * @brief Ueberprueft fuer zwei Indizes, ob der Zug gueltig ist
 *
 *  Ueberprueft, ob auf einem benachbarten Feld ein gegnerischer Stein liegt.
 *  Wenn ja, wird diese Richtung solange untersucht, bis ein eigener Stein
 *  gefunden wird. Wird vorher der Spielfeldrand erreicht oder ein leeres Feld
 *  gefunden, wird false zurueckgegeben, sonst true
 *
 * @param board Das aktuelle Spielfeld
 * @param currentPlayer Der aktuelle Spieler
 * @param posX Zu ueberpruefende Spalte
 * @param posY Zu ueberpruefende Zeile
 * @return true, wenn der Zug gueltig ist, sonst false.
 */
 //2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222
bool isValidMove(const int board[HEIGHT][WIDTH], const int currentPlayer, const int posX, const int posY)
{
    int opponent = 3 - currentPlayer; // dasselbe wie: if currentPlayer == 1 -> opponent = 2
                                       //               if currentPlayer == 2 -> opponent = 1
    if (onBoard(posX, posY) == false)
    {
        return false;
    }

    if (board[posY][posX] != 0) // ist das Feld leer?
    {
        return false;
    }

    // Alle Richtungen ueberpruefen bis erster gueltiger Zug gefunden
    for (int j = -1; j <= 1; j++)
    {
        for (int i = -1; i <= 1; i++)
        {
            if (i == 0 && j == 0){
                continue; // Nächste Richtung pruefen
            }
            int x = posX + i; 
            int y = posY + j;

            if (onBoard(x, y) == false){
                continue; // Kein gegnerischer Stein: nächste Richtung prüfen
            }

            if (board[y][x] != opponent){
                continue; 
            }
            x = x + i;
            y = y + j;
            while ( onBoard(x,y) && board[y][x] == opponent){    // Solange gegnerische Steine folgen, in derselben Richtung weitergehen
                x = x + i;
                y = y + j;
            }
            if (onBoard(x,y) && board[y][x] == currentPlayer){
                return true;         // Wenn ein eigener Stein erreicht wird, ist der Zug gültig
            }
        }
    }
    return false;
}


/**
 * @brief Funktion, die einen Zug ausfuehrt
 *
 * @param board Das aktuelle Spielfeld
 * @param currentPlayer Der aktuelle Spieler
 * @param posX Die aktuelle Spalte
 * @param posY Die aktuelle Zeile
 */
//3333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333
void executeMove(int board[HEIGHT][WIDTH], const int currentPlayer, const int posX, const int posY){
    int opponent = 3 - currentPlayer;
    if (isValidMove(board, currentPlayer, posX, posY) == false){
        return;// executeMove ist eine void Funktion >> return bedeutet geh raus 0
    }
    board[posY][posX] = currentPlayer; //Setzt den Stein des aktuellen Spielers auf das gewaehlte Feld.
    for (int j = -1; j <= 1; j++)
    {
        for (int i = -1; i <= 1; i++)
        {
            if (i == 0 && j == 0){
                continue;
            }
            int x = posX + i; 
            int y = posY + j;
            if (onBoard(x, y) == false){
                continue;
            }
            if (board[y][x] != opponent){
                continue;
            }
            x= x + i;
            y = y + j; 
            while ( onBoard(x,y) && board[y][x] == opponent){
                x = x + i;
                y = y + j;
            }
            if (onBoard(x,y) && board[y][x] == currentPlayer){
               x=x-i;
               y=y-j;
               while ( board[y][x] == opponent){
                board[y][x] = currentPlayer; 
                x=x-i;
                y=y-j;
               }    
            }
        }
    }
}
/**
 * @brief Zaehlt die moeglichen Zuege eines Spielers.
 *
 * Ueberprueft alle Felder des Spielfelds und zaehlt,
 * auf wie vielen Feldern der aktuelle Spieler
 * einen gueltigen Zug machen kann.
 *
 * @param board Das aktuelle Spielfeld.
 * @param currentPlayer Der Spieler, dessen Zuege gezaehlt werden.
 * @return Anzahl der gueltigen Zuege.
 */
//444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444
int possibleMoves(const int board[HEIGHT][WIDTH], const int currentPlayer)
{
    int counter = 0;
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if (isValidMove(board,currentPlayer,j,i)==true){
                counter++;
            }
        }
        
    }
    return counter;
}

/**
 * @brief Fuehrt den Spielzug eines menschlichen Spielers aus.
 *
 * Prueft, ob der Spieler gueltige Zuege hat.
 * Falls ja, wird eine Position vom Benutzer eingelesen,
 * bis ein gueltiger Zug eingegeben wird.
 * Anschliessend wird der Zug ausgefuehrt.
 *
 * @param board Das aktuelle Spielfeld.
 * @param currentPlayer Der aktuelle Spieler (1 oder 2).
 * @return true, wenn ein Zug ausgefuehrt wurde,
 *         sonst false.
 */
bool humanMove(int board[HEIGHT][WIDTH], const int currentPlayer)
{
    if (possibleMoves(board, currentPlayer) == 0)
    {
        return false;
    }

    int posX;
    int posY;
    char playerSymbol;
    if (currentPlayer == 1)
    {
        playerSymbol = 'X';
    }
    else
    {
        playerSymbol = 'O';
    }

    while (true)
    {
        char input[10];
        printf("\nDu bist %c. Dein Zug (z.B. A1, a1): ", playerSymbol);
        scanf("%9s", input);
        posX = (int) input[0] % 32 -1;
        posY = (int) input[1] - 49;

        if (isValidMove(board, currentPlayer, posX, posY))
        {
            //accept turn;
            break;
        }
        else
        {
            printf("\nUngueltige Eingabe !\n");
        }
    }

    executeMove(board, currentPlayer, posX, posY);
    printf("\nSpieler %d setzt auf %c%d\n", currentPlayer, (char) (posX + 65), posY + 1);

    return true;
}
/**
 * @brief Fuehrt ein Othello-Spiel durch.
 *
 * Initialisiert das Spielfeld und laesst die Spieler
 * abwechselnd ziehen, bis keine gueltigen Zuege mehr
 * moeglich sind. Am Ende wird der Gewinner ausgegeben.
 *
 * @param playerType Array mit den Spielertypen (HUMAN oder COMPUTER).
 */
//5555555555555555555555555555555555555555555555555555555555555555555555555555555555555555555555555555555555555
void play(const int playerType[2]) // Legt fest, ob die Spieler Menschen oder Computer sind.
{
    int board[HEIGHT][WIDTH];

    //Erzeuge Startaufstellung
    initializeBoard(board); //  Initialisiert das Spielfeld fuer den Spielbeginn.

    int currentPlayer = 1;
    showBoard(board);
    while (possibleMoves(board, 1) > 0 || possibleMoves(board, 2) > 0){    //what I wrote
        if ( possibleMoves(board,currentPlayer)> 0 ){
            if (playerType[currentPlayer -1 ] == HUMAN ){ // Spielernummern beginnen bei 1, Array-Indizes bei 0.
                humanMove(board ,currentPlayer);                  // what I wrote
            }
            else{
                computerMove(board,currentPlayer);// in othelloKI.c         // what I wrote
            }
            showBoard(board); // Zeigt das Spielfeld nach jedem Zug an.
        }
        currentPlayer = 3-currentPlayer;// Wechselt zum naechsten Spieler, auch wenn kein Zug moeglich war.
    }
    switch (winner(board))
    {
        case 0 :                                  // what I wrote
            printf("Unentschieden!\n");            // what I wrote
            break;                                  // what I wrote
        case 1 :                                    //....
            printf("Person 1 hat gewonnen!\n");     //....
            break;                                  //....
        case 2 :                                    //....
            printf("Person 2 hat gewonnen!\n");     //....
            break;                                  //...
    }
}
//666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666
/**
 * @brief Startet das Othello-Spiel.
 *
 * @return 0 bei erfolgreicher Ausführung.
 */
int main()
{
    if (TEST == 1)
    {
        bool overallResult = runAllTests();
        if (overallResult == true)
        {
            printf("ALLE TESTS BESTANDEN!\n");
        }
        else
        {
            printf("MINDESTENS EIN TEST IST FEHLGESCHLAGEN!\n");
            exit(1);
        }
        printf("\n\n");
    }

/*    int board[HEIGHT][WIDTH];

    initializeBoard(board);                      Diese Aufrufe sind deaktiviert, da play() das Spielfeld bereits anzeigt.

    showBoard(board);*/          
    //int playerType[2] = { HUMAN, HUMAN }; // Die Beiden sind Menschen
    //play(playerType);  

    int playerType[2] = { COMPUTER, COMPUTER }; // Die Beiden sind Computer
    play(playerType);

    //int playerType[2] = { HUMAN , COMPUTER }; // Einer ist Mensch und anderer is Computer
    // play(playerType);

    return 0;
}
