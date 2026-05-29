CC = gcc
CFLAGS = -std=c17 -Wall -Wextra

TARGET = main
SRC_MAIN = main.c
SRC_STU  = student.c

all : build

# Schritt 1: .c → .o (Compiler)
main.o : main.c
	$(CC) $(CFLAGS) -c $(SRC_MAIN) -o main.o

student.o : student.c
	$(CC) $(CFLAGS) -c $(SRC_STU) -o student.o

# Schritt 2: .o + .o → .exe (Linker)
build : main.o student.o
	$(CC) main.o student.o -o $(TARGET).exe

# Kompilieren + Ausführen
run : build
	./$(TARGET).exe

clean :
	rm -f *.o *.exe

.PHONY : all build run clean
