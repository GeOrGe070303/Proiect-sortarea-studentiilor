#ifndef STUDENTI_H_INCLUDED
#define STUDENTI_H_INCLUDED
typedef struct{
    int zi, luna, an;
}DataNastere;
typedef struct{
    char *nume, *prenume;
}DataNume;
typedef struct{
    DataNastere nastere;
    DataNume numele;
    char *adresa;
}Student;
extern DataNastere d;
extern DataNume n;
extern Student s;
Student* citire(int*);
void afisare(Student*, int);
int date_valide(DataNastere);
void eliberare(Student*, int);
#endif // STUDENTI_H_INCLUDED
