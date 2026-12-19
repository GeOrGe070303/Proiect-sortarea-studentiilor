#include <stdio.h>
#include <stdlib.h>
#include "studenti.h"
int main()
{
    int n;
    Student *s = citire(&n);
    for(int i = 0; i < n; i++){
        if(!date_valide(s[i].nastere)){
            printf("Datele introduse sunt gresite");
            eliberare(s, n);
            return 1;
        }
    }
    afisare(s, n);
    eliberare(s, n);
    return 0;
}
