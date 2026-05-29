// student.h
#ifndef STUDENT_H    // Schutz gegen doppeltes einbinden
#define STUDENT_H

// Struct Definition
typedef struct {
    int age;
    int weight;
    char name[20];
} Student;

typedef enum
{
    enrolled,
    not_enrolled,

}status;
// Funktions-Deklarationen (nur Versprechen, kein Code!)
void printStudent(Student s);
Student createStudent(char* name, int age, int weight);
void printStu();
#endif
