// main.c
#include <stdio.h>
#include "student.h"    
// Ohne Attribut → Compiler warnt!
void beispiel() {
    int x = 5; // warning: unused variable 'x'
}

int main() {
    Student s1 = createStudent("Taleb", 20, 70);
    Student s2 = createStudent("Ali",   25, 80);
    
    printStudent(s1);
    printStudent(s2);
    printStu();
    beispiel();
    return 0;
}
