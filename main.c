/******************************************************************************

                            Online C Compiler.
                Code, Compile, Run and Debug C program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>


/* ---------------- Datei: DeviceOps.h ---------------- */


typedef enum
{
    RESULT_OK,
    RESULT_NOT_FOUND
} Result;


typedef struct
{
    Result (*read)(int number, int *value);
    Result (*write)(int number, int value);
    Result (*save)(void);
} DeviceOps;


/* ---------------- Datei: Application.c ---------------- */


/* Das ist unser einfacher Parameter-Speicher. */
static int parameterValue = 10;


Result app_read(int number, int *value)
{
    printf("  Callback app_read() wurde aufgerufen.\n");


    if (number != 1)
    {
        return RESULT_NOT_FOUND;
    }


    *value = parameterValue;
    return RESULT_OK;
}


Result app_write(int number, int value)
{
    printf("  Callback app_write() wurde aufgerufen.\n");


    if (number != 1)
    {
        return RESULT_NOT_FOUND;
    }


    parameterValue = value;
    return RESULT_OK;
}


Result app_save(void)
{
    printf("  Callback app_save() wurde aufgerufen.\n");
    printf("  Der Wert wird hier nur als Beispiel gespeichert.\n");


    return RESULT_OK;
}


/* ---------------- Datei: WebIfSimulator.c ---------------- */


/* Hier merkt sich das WebIf die übergebenen Funktionsadressen. */
static const DeviceOps *savedOps = NULL;


bool webif_start(const DeviceOps *ops)
{
    printf("webif_start() prüft die Callback-Tabelle.\n");


    if (ops == NULL ||
        ops->read == NULL ||
        ops->write == NULL ||
        ops->save == NULL)
    {
        printf("Fehler: Mindestens ein Callback fehlt.\n");
        return false;
    }


    savedOps = ops;
    printf("Die Callback-Adressen wurden gespeichert.\n");


    return true;
}


void handle_read_request(int number)
{
    int value = 0;


    printf("\nWebIf: Ich möchte Parameter %d lesen.\n", number);


    /* Hier wird der Callback über den Funktionszeiger aufgerufen. */
    Result result = savedOps->read(number, &value);


    if (result == RESULT_OK)
    {
        printf("WebIf: Der gelesene Wert ist %d.\n", value);
    }
    else
    {
        printf("WebIf: Der Parameter wurde nicht gefunden.\n");
    }
}


void handle_write_request(int number, int newValue)
{
    printf("\nWebIf: Ich möchte Parameter %d auf %d setzen.\n",
           number, newValue);


    /* Auch hier ruft das WebIf die Funktion über den Zeiger auf. */
    Result result = savedOps->write(number, newValue);


    if (result == RESULT_OK)
    {
        printf("WebIf: Schreiben war erfolgreich.\n");
    }
    else
    {
        printf("WebIf: Der Parameter wurde nicht gefunden.\n");
    }
}


/* ---------------- Datei: main.c ---------------- */


int main(void)
{
    /* Diese Tabelle verbindet das WebIf mit den Funktionen der Anwendung. */
    static const DeviceOps myOps =
    {
        app_read,
        app_write,
        app_save
    };


    printf("Programm startet.\n\n");


    if (!webif_start(&myOps))
    {
        printf("WebIf konnte nicht gestartet werden.\n");
        return 1;
    }


    handle_read_request(1);
    handle_write_request(1, 42);
    handle_read_request(1);


    printf("\nWebIf: Ich möchte die Daten speichern.\n");
    savedOps->save();


    return 0;
}