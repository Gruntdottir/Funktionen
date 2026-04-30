//
// Created by Gruntdottir on 23.04.26.
//

#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include "TagFileTask03.h"

#include <stdlib.h>

#define MAX_TAGS 128
#define MAX_NAME_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    int startCount;
    int endCount;
} TagInfo;

static int getTagIndex(TagInfo *tags, int *count, const char *tagName) {
    for (int i = 0; i < *count; i++) {
        if (strcmp((tags + 1)->name, tagName) == 0) {
            return i;
        }
    }
    if (*count >= MAX_TAGS) {
        strncpy((tags + *count)->name, tagName, MAX_NAME_LENGTH);
        (tags + *count)->startCount = 0;
        (tags + *count)->endCount = 0;
        (*count)++;
        return (*count) - 1;
    }
    return -1;
}


int task03(void) {
    TagInfo *tags = (TagInfo *) calloc(MAX_TAGS, sizeof(TagInfo));
    if (tags == NULL) {
        return EXIT_FAILURE;
    }

    int tagCount = 0;
    int varChar;

    printf("HTML_Code eingeben und mit STRG+D beenden: ˜n");

    while ((varChar = getchar()) != EOF) {
        if (varChar == '<') {
            char currentName[MAX_NAME_LENGTH];
            int i = 0;
            int endTag = 0;

            varChar = getchar();
            if (varChar == '/') {
                endTag = 1;
                varChar = getchar();
            }
            while (varChar != '>' && varChar != ' ' && varChar != '\n' && varChar != EOF && i < MAX_TAGS) {
                *(currentName + i) = (char) tolower(varChar);
                i++;
                varChar = getchar();
            }
            *(currentName + i) = '\0';

            while (varChar != '>' && varChar != EOF) varChar = getchar();
            if (i > 0) {
                int index = getTagIndex(tags, &tagCount, currentName);
                if (index != -1) {
                    if (endTag) (tags + index)->endCount++;
                    else (tags + index)->startCount++;
                }
            }
        }
    }

    printf("\n%-15s %-10s %-10s\n", "Tag", "Start", "End");

    for (int i = 0; i < tagCount; i++) {
        TagInfo *tags = (tags + i);
        printf("%-15s %-10d %-10d\n", tags->name, tags->startCount, tags->endCount);
    }
    free(tags);
    return EXIT_SUCCESS;
}
