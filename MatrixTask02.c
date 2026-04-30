//
// Created by Gruntdottir on 23.04.26.
//

#include <stdio.h>
#include <stdlib.h>
#include "MatrixTask02.h"

#define BUFFER_SIZE 64

/**
 * Funktion readMatrix:
 * Liest Werte für eine Matrix von der Standardeingabe ein.
 * @param matrix: Pointer auf den linearen Speicherblock der Matrix
 * @param rows: Anzahl der Zeilen
 * @param cols: Anzahl der Spalten
 * @berechnung (matrix + (i * cols + j)) -> zeigt auf das Element an der Position (i, j)
 * @berechnung *(matrix + (i * cols + j)) -> gibt Element zurück
 * Funktion addMatrix:
 * @var matrix1, matrix2: Die Quellmatrizen (const verhindert versehentliche Modifikation)
 * @var result: Pointer auf den Speicherbereich für das Ergebnis
 * @fgets liest eine Zeile sicher ein -> verhindert Pufferüberläufe
 * @strtof wandelt einen String sicher in einen Gleitkommawert um
 * Funktion printMatrix:
 * Gibt eine Matrix formatiert auf der Konsole aus.
 */

void readMatrix(float *matrix, int rows, int cols) {
    //Dynamische Speicherverwaltung -> temporärer Puffer
    char *tempBuffer = (char *)malloc(BUFFER_SIZE * sizeof(char));
    //Überprüfung, ob malloc erfolgreich war oder nicht (Pointer != NULL)
    if (tempBuffer == NULL) {
        fprintf(stderr, "Memory allocation failed");
        return;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("Element [%d][%d]: ", i, j);

            if (fgets(tempBuffer, BUFFER_SIZE, stdin) != NULL) {
                //Pointer Arithmetik: (i * cols + j) berechnet den korrekten Offset im 1D Block
                *(matrix + (i * cols + j)) = strtof(tempBuffer, nullptr);
            }
        }
    }
    free(tempBuffer);
    tempBuffer = nullptr;
}

void addMatrix(const float *matrix1, const float *matrix2, float *result, int rows, int cols) {
    for (int i = 0; i < rows * cols; i++) {
        *(result + i) = *(matrix1 + i) + *(matrix2 + i);
    }
}

void printMatrix(const float *matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%8.2f ", *(matrix + (i * cols +j)));
        }
        printf("\n");
    }
}