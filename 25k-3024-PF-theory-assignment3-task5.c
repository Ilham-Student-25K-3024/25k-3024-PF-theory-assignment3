#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **lines;
int count = 0;
int capacity = 5;

void initBuffer() {
    lines = (char**)malloc(capacity * sizeof(char*));
}

void insertLine(int index, char *text) {
    if (count >= capacity) {
        capacity *= 2;
        lines = (char**)realloc(lines, capacity * sizeof(char*));
    }
    int i;
    // shift pointers
    for (i = count; i > index; i--) lines[i] = lines[i-1];
    lines[index] = strdup(text); // allocate exact memory
    count++;
}

void deleteLine(int index) {
    free(lines[index]);
    int i;
    for (i = index; i < count-1; i++) lines[i] = lines[i+1];
    count--;
}

void printAllLines() {
	int i;
    for (i = 0; i < count; i++) printf("%s\n", lines[i]);
}

void freeAll() {
	int i;
    for (i = 0; i < count; i++) free(lines[i]);
    free(lines);
}

void shrinkToFit() {
    lines = (char**)realloc(lines, count * sizeof(char*));
}

int main() {
    initBuffer();
    insertLine(0, "Hello World");
    insertLine(1, "FAST University");
    insertLine(1, "CS-1002 Class");
    printAllLines();
    deleteLine(1);
    printf("\nAfter deletion:\n");
    printAllLines();
    shrinkToFit();
    freeAll();
    return 0;
}

