#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[100];
    char batch[10];
    char membership[10];
} Student;

Student* students = NULL;
int count = 0;

void loadDatabase(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return;
    fseek(f, 0, SEEK_END);
    int size = ftell(f)/sizeof(Student);
    fseek(f, 0, SEEK_SET);
    students = (Student*)malloc(size * sizeof(Student));
    fread(students, sizeof(Student), size, f);
    count = size;
    fclose(f);
}

void saveDatabase(const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) return;
    fwrite(students, sizeof(Student), count, f);
    fclose(f);
}

void addStudent(Student s, const char *filename) {
    // check duplicate
    int i;
    for (i = 0; i < count; i++) if (students[i].id == s.id) return;
    students = realloc(students, (count+1)*sizeof(Student));
    students[count++] = s;
    saveDatabase(filename);
}

void displayStudents() {
    printf("ID\tName\tBatch\tMembership\n");
    int i;
    for (i = 0; i < count; i++) {
        printf("%d\t%s\t%s\t%s\n", students[i].id, students[i].name, students[i].batch, students[i].membership);
    }
}

int main() {
    const char *file = "members.dat";
    loadDatabase(file);

    Student s1 = {101, "Alice", "CS", "IEEE"};
    Student s2 = {102, "Bob", "AI", "ACM"};
    addStudent(s1, file);
    addStudent(s2, file);

    displayStudents();

    free(students);
    return 0;
}

