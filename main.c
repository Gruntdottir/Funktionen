#include <stdio.h>
#include <stdlib.h>
#include "CountWSTask01.h"
#include "MatrixTask02.h"
#include "TagFileTask03.h"

#define BUFFER_SIZE_T01 2048
#define BUFFER_SIZE_T02 64

int task01() {
    char *buffer = (char *) malloc(BUFFER_SIZE_T01 * sizeof(char));
    if (buffer == NULL) {
        fprintf(stderr, "Malloc Failed :( ...\n");
        return EXIT_FAILURE;
    }

    int varChar = 0;
    int lastChar = 0;
    int counter = 0;

    printf("Text eingeben und mit 2x Enter bestätigen: \n");

    while (counter < (BUFFER_SIZE_T01 - 1) && (varChar = getchar()) != EOF) {
        *(buffer + counter) = (char) varChar;
        counter++;

        if (lastChar == '\n' && varChar == '\n') {
            break;
        }
        lastChar = varChar;
    }
    *(buffer + counter) = '\0';

    int words = countWords(buffer);
    int sentences = countSentences(buffer);

    printf("\nErgebnis: %d words and %d sentences.\n", words, sentences);
    free(buffer);
    buffer = nullptr;

    return EXIT_SUCCESS;
}

int task02() {
    int row = 0;
    int col = 0;
    char *tempBuffer = (char *) malloc(BUFFER_SIZE_T02 * sizeof(char));
    char *endPtr;

    if (tempBuffer == NULL) {
        fprintf(stderr, "Memory allocation failed");
        return EXIT_FAILURE;
    }

    printf("Anzahl der Zeilen und Spalten eingeben: ");
    if (fgets(tempBuffer, BUFFER_SIZE_T02, stdin) != NULL) {
        row = (int) strtol(tempBuffer, &endPtr, 10);
        if (*endPtr != ' ' && *endPtr != '\t' && *endPtr != '\n' && *endPtr != '\0') {
            fprintf(stderr, "Ungültige Eingabe für Zeilen.\n");
            free(tempBuffer);
            return EXIT_FAILURE;
        }
        col = (int) strtol(endPtr, &endPtr, 10);
        if (*endPtr != '\n' && *endPtr != '\0') {
            fprintf(stderr, "UngültigeEingabe für Spalten.\n");
            free(tempBuffer);
            return EXIT_FAILURE;
       }
    }

    if (row <= 0 || col <= 0) {
        free(tempBuffer);
        return EXIT_FAILURE;
    }

    float *matrixA = (float *) malloc(row * col * sizeof(float));
    float *matrixB = (float *) malloc(row * col * sizeof(float));
    float *result = (float *) malloc(row * col * sizeof(float));

    if (matrixA == NULL || matrixB == NULL || result == NULL) {
        fprintf(stderr, "Malloc Failed :( ...\n");
        free(matrixA);
        free(matrixB);
        free(result);
        free(tempBuffer);
        return EXIT_FAILURE;
    }

    printf("\nMatrix A:\n");
    readMatrix(matrixA, row, col);
    printf("\nMatrix B:\n");
    readMatrix(matrixB, row, col);

    addMatrix(matrixA, matrixB, result, row, col);

    printf("\nErgebnis (A + B):\n");
    printMatrix(result, row, col);

    free(matrixA);
    free(matrixB);
    free(result);
    free(tempBuffer);
    return EXIT_SUCCESS;
}

int main(void) {
    task01();
    task02();
    task03();

    return 0;
}

