// student.c
#include <stdio.h>
#include "student.h"    // eigene .h mit ""

void printStudent(Student s) {
    printf("Name: %s | Alter: %d | Gewicht: %d\n",
            s.name, s.age, s.weight);
}

Student createStudent(char* name, int age, int weight) {
    Student s;
    sprintf(s.name, "%s", name);
    s.age = age;
    s.weight = weight;
    return s;
}
void printStu()
{
    status a;
    a = not_enrolled;
    printf(" this ist the %d \n",a);
}