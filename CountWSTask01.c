//
// Created by Gruntdottir on 23.04.26.
//
//
// Created by Gruntdottir on 23.04.26.
//

#include <ctype.h>
#include "CountWSTask01.h"

/**
 * Funktion countWords:
 * Zählt die Wörter in einem String.
 * Ein Wort wird durch Whitespace oder Satzzeichen abgegrenzt
 * @param text: Pointer auf den Anfang des Strings (const = nur lesender Zugriff)
 * Funktion countSentences:
 * Zählt die Sätze in einem String basierend auf den Endzeichen '.', '?' und '!' [3].
 * @param text: Pointer auf den zu analysierenden Textblock
 */

int countWords(const char *text) {
    int words = 0;
    bool inWord = false; //Status Flag: False -> außerhalb des Wortes
    //Pointer-Iteration: Speicher wird durchlaufen bis '\0' erreicht ist
    while (*text != '\0') {
        if (isspace((unsigned char) *text) || ispunct((unsigned char) *text)) {
            inWord = false;
        //keine Trennung und außerhalb des Wortes -> neues Wort
        } else if (!inWord) {
            inWord = true; //Status Flag: True innerhalb des Wortes
            words++; //Zähler Wortanfang
        }
        //Pointer Arithmetik: Adresse im Pointer wird erhöht
        text++;
    }
    return words;
}

int countSentences(const char *text) {
    int sentences = 0;
    //Iteration durch den Text mittels Dereferenzierung
    while (*text != '\0') {
        //Prüfung auf Satzendkennzeichen
        if (*text == '.' || *text == '?' || *text == '!') {
            sentences++;
        }
        text++;
    }
    return sentences;
}
