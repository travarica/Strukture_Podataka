#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _artikal
{
    char naziv[99];
    double kolicina;
    double cijena;
    struct _artikal *sljedeci;

} Artikal;

typedef struct _racun
{
    char datum[99];
    struct _racun *sljedeci;
    struct _artikal *artikli;

} Racun;


Artikal* dodajArtikal(Artikal *head, char *naziv, double kolicina, double cijena)
{
    Artikal *novi = (Artikal*)malloc(sizeof(Artikal));
    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->sljedeci = NULL;

    if (head == NULL || strcmp(naziv, head->naziv) < 0)
    {
        novi->sljedeci = head;
        return novi;
    }

    Artikal *p = head;
    while (p->sljedeci != NULL && strcmp(p->sljedeci->naziv, naziv) < 0)
    {
        p = p->sljedeci;
    }
    novi->sljedeci = p->sljedeci;
    p->sljedeci = novi;

    return head;
}

Racun* dodajRacun(Racun *head, char *datum, Artikal *artikli)
{
    Racun *novi = (Racun*)malloc(sizeof(Racun));
    strcpy(novi->datum, datum);
    novi->artikli = artikli;
    novi->sljedeci = NULL;

    if (head == NULL || strcmp(datum, head->datum) < 0)
    {
        novi->sljedeci = head;
        return novi;
    }

    Racun *p = head;
    while (p->sljedeci != NULL && strcmp(p->sljedeci->datum, datum) < 0)
    {
        p = p->sljedeci;
    }
    novi->sljedeci = p->sljedeci;
    p->sljedeci = novi;

    return head;
}

Artikal* ucitajRacun(char *imeDatoteke, char *datumOut)
{
    FILE *fp = fopen(imeDatoteke, "r");

    if (fp == NULL)
    {
        printf("nije dobro spojen: %s\n", imeDatoteke);
        return NULL;
    }

    char buffer[99];
    Artikal *head = NULL;

    if (fgets(buffer, 99, fp) != NULL)
    {
        sscanf(buffer, "%s", datumOut);
    }

    while (fgets(buffer, 99, fp) != NULL)
    {
        char naziv[99];
        double kolicina, cijena;

        if (sscanf(buffer, "%s %lf %lf", naziv, &kolicina, &cijena) == 3)
        {
            head = dodajArtikal(head, naziv, kolicina, cijena);
        }
    }

    fclose(fp);
    return head;
}

Racun* ucitajSveRacune(char *imeGlavneDatoteke)
{
    FILE *fp1 = fopen(imeGlavneDatoteke, "r");

    if (fp1 != NULL)
    {
        printf("dobro spojen\n");
    }
    else
    {
        printf("nije dobro spojen\n");
        return NULL;
    }

    Racun *head = NULL;
    char buffer[99];

    while (fgets(buffer, 99, fp1) != NULL)
    {
        char imeDatRacuna[99];
        sscanf(buffer, "%s", imeDatRacuna);

        char datum[99];
        Artikal *artikli = ucitajRacun(imeDatRacuna, datum);

        if (artikli != NULL)
        {
            head = dodajRacun(head, datum, artikli);
        }
    }

    fclose(fp1);
    return head;
}

void upit(Racun *head, char *trazeniNaziv, char *odDatuma, char *doDatuma)
{
    double ukupnoNovca = 0.0;
    double ukupnoKolicine = 0.0;

    Racun *r = head;
    while (r != NULL)
    {
        if (strcmp(r->datum, odDatuma) >= 0 && strcmp(r->datum, doDatuma) <= 0)
        {
            Artikal *a = r->artikli;
            while (a != NULL)
            {
                if (strcmp(a->naziv, trazeniNaziv) == 0)
                {
                    ukupnoNovca = ukupnoNovca + a->kolicina * a->cijena;
                    ukupnoKolicine = ukupnoKolicine + a->kolicina;
                }
                a = a->sljedeci;
            }
        }
        r = r->sljedeci;
    }

    printf("\nZa artikl '%s' od %s do %s:\n", trazeniNaziv, odDatuma, doDatuma);
    printf("ukupno potroseno novca: %.2f\n", ukupnoNovca);
    printf("ukupno kupljena kolicina: %.2f\n", ukupnoKolicine);
}

void ispisiSve(Racun *head)
{
    Racun *r = head;
    while (r != NULL)
    {
        printf("Racun - datum: %s\n", r->datum);

        Artikal *a = r->artikli;
        while (a != NULL)
        {
            printf("   %s, %.2f, %.2f\n", a->naziv, a->kolicina, a->cijena);
            a = a->sljedeci;
        }

        r = r->sljedeci;
    }
}

int main()
{
    Racun *head = ucitajSveRacune("racuni.txt");

    printf("\nprocitani racuni:\n");
    ispisiSve(head);

    upit(head, "Kruh", "2026-01-01", "2026-12-31");

    return 0;
}