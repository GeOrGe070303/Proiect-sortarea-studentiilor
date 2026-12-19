#include "studenti.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
DataNastere d;
DataNume n;
Student s;
Student* alocarestudenti(int n){
    Student *s = (Student*)malloc(n * sizeof(Student));
    if(s == NULL){
        exit(1);
    }
    for(int i = 0; i < n; i++){
        s[i].numele.nume = malloc(50 * sizeof(char));
        s[i].numele.prenume = malloc(50 * sizeof(char));
        s[i].adresa = malloc(120 * sizeof(char));
        if(s[i].numele.nume == NULL || s[i].numele.prenume == NULL || s[i].adresa == NULL){
            exit(1);
        }
    }
    return s;
}
Student* citire(int *n){
    printf("Cati studenti vor fi introdusi: \n");
    scanf("%d", n);
    Student *s =alocarestudenti(*n);
    for(int i = 0; i < *n; i++){
        printf("Studentul %d: \n", i + 1);
        printf("Nume: ");
        scanf("%s", s[i].numele.nume);
        printf("Prenume: ");
        scanf("%s", s[i].numele.prenume);
        printf("Data nasterii (zi/luna/an): ");
        scanf("%d/%d/%d", &s[i].nastere.zi, &s[i].nastere.luna, &s[i].nastere.an);
        printf("Adresa: ");
        scanf(" %[^\n]", s[i].adresa);
    }
    return s;
}
void swap(Student *a, Student *b){
    Student aux;
    aux = *a;
    *a = *b;
    *b = aux;
}
void sortare_nume_prenume(Student *s, int n){
    for(int i = 0; i < n - 1; i++){
        for(int j = i + 1; j < n; j++){
            if((strcmp(s[i].numele.nume, s[j].numele.nume) > 0) || (strcmp(s[i].numele.nume, s[j].numele.nume) == 0 && strcmp(s[i].numele.prenume, s[j].numele.prenume) > 0)){
              swap(&s[i], &s[j]);
            }
        }
    }
}
void sortare_data_nasterii(Student *s, int n){
    for(int i = 0; i < n - 1; i++){
        for(int j = i + 1; j < n; j++){
            if((s[i].nastere.an > s[j].nastere.an) || (s[i].nastere.an == s[j].nastere.an && s[i].nastere.luna > s[j].nastere.luna)
            || (s[i].nastere.an == s[j].nastere.an && s[i].nastere.luna == s[j].nastere.luna && s[i].nastere.zi > s[j].nastere.zi)){
                swap(&s[i], &s[j]);
            }
        }
    }
}
void sortare_adresa(Student *s, int n){
    for(int i = 0; i < n - 1; i++){
        for(int j = i + 1; j < n; j++){
            if(strcmp(s[i].adresa, s[j].adresa) > 0){
                swap(&s[i], &s[j]);
            }
        }
    }
}
void afisare(Student *s, int n){
    printf("Sortarea studentilor in functie de nume este urmatoarea: \n");
    sortare_nume_prenume(s, n);
    for(int i = 0; i < n; i++){
        printf("Studentul %d:\n", i + 1);
        printf("%s %s\n%d/%d/%d\n%s\n", s[i].numele.nume, s[i].numele.prenume,
        s[i].nastere.zi, s[i].nastere.luna, s[i].nastere.an,
        s[i].adresa);
    }
    printf("Sortarea studentilor in functie de data nasterii este urmatoarea: \n");
    sortare_data_nasterii(s, n);
    for(int i = 0; i < n; i++){
        printf("Studentul %d:\n", i + 1);
        printf("%s %s\n%d/%d/%d\n%s\n", s[i].numele.nume, s[i].numele.prenume,
        s[i].nastere.zi, s[i].nastere.luna, s[i].nastere.an,
        s[i].adresa);
    }
    printf("Sortarea studentilor in functie de adresa de resedinta este urmatoarea: \n");
    sortare_adresa(s, n);
    for(int i = 0; i < n; i++){
        printf("Studentul %d:\n", i + 1);
        printf("%s %s\n%d/%d/%d\n%s\n", s[i].numele.nume, s[i].numele.prenume,
        s[i].nastere.zi, s[i].nastere.luna, s[i].nastere.an,
        s[i].adresa);
    }
}
int an_bisect(int an){
    if((an % 4 == 0 && an % 100 != 00) || (an % 400 == 0)){
        return 366;
    }
    return 365;
}
int date_valide(DataNastere d){
     if(d.an < 0 || d.an > 2026){
        return 0;
    }
    if(d.luna < 1 || d.luna > 12){
        return 0;
    }
    int zile_luna[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(an_bisect(d.an) == 366){
        zile_luna[1] = 29;
    }
    if(d.zi < 1 || d.zi > zile_luna[d.luna - 1]){
        return 0;
    }
    return 1;
}
void eliberare(Student *s, int n){
    for(int i = 0; i < n; i++){
        free(s[i].numele.nume);
        free(s[i].numele.prenume);
        free(s[i].adresa);
    }
    free(s);
}

