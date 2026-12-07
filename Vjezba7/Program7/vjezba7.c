#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _direktorij
{
    char naziv[99];
    struct _direktorij *parent;
    struct _direktorij *child;
    struct _direktorij *next;

} Direktorij;


Direktorij* napraviDirektorij(char *naziv, Direktorij *parent)
{
    Direktorij *novi = (Direktorij*)malloc(sizeof(Direktorij));
    strcpy(novi->naziv, naziv);
    novi->parent = parent;
    novi->child = NULL;
    novi->next = NULL;

    return novi;
}

void md(Direktorij *trenutni, char *naziv)
{
    Direktorij *novi = napraviDirektorij(naziv, trenutni);

    if (trenutni->child == NULL)
    {
        trenutni->child = novi;
        return;
    }

    Direktorij *p = trenutni->child;
    while (p->next != NULL)
    {
        p = p->next;
    }
    p->next = novi;
}

Direktorij* cd(Direktorij *trenutni, char *naziv)
{
    Direktorij *p = trenutni->child;

    while (p != NULL)
    {
        if (strcmp(p->naziv, naziv) == 0)
        {
            return p;
        }
        p = p->next;
    }

    printf("Direktorij '%s' ne postoji.\n", naziv);
    return trenutni;
}

Direktorij* cdNatrag(Direktorij *trenutni)
{
    if (trenutni->parent == NULL)
    {
        printf("Vec ste u korijenskom direktoriju.\n");
        return trenutni;
    }

    return trenutni->parent;
}

void ispisiSadrzaj(Direktorij *trenutni)
{
    printf("Sadrzaj direktorija '%s':\n", trenutni->naziv);

    Direktorij *p = trenutni->child;

    if (p == NULL)
    {
        printf("   (prazno)\n");
        return;
    }

    while (p != NULL)
    {
        printf("   %s\n", p->naziv);
        p = p->next;
    }
}

void ispisiPutanju(Direktorij *trenutni)
{
    printf("Trenutni direktorij: %s\n", trenutni->naziv);
}

int main()
{
    Direktorij *root = napraviDirektorij("C:", NULL);
    Direktorij *trenutni = root;

    int izbor = 0;
    char naziv[99];

    while (izbor != 5)
    {
        ispisiPutanju(trenutni);
        printf("1-md 2-cd dir 3-cd.. 4-dir 5-izlaz\n");
        printf("Izbor: ");
        scanf("%d", &izbor);

        if (izbor == 1)
        {
            printf("Naziv novog direktorija: ");
            scanf("%s", naziv);
            md(trenutni, naziv);
        }
        else if (izbor == 2)
        {
            printf("Naziv direktorija u koji ulazite: ");
            scanf("%s", naziv);
            trenutni = cd(trenutni, naziv);
        }
        else if (izbor == 3)
        {
            trenutni = cdNatrag(trenutni);
        }
        else if (izbor == 4)
        {
            ispisiSadrzaj(trenutni);
        }
        else if (izbor == 5)
        {
            printf("Izlaz iz programa.\n");
        }
        else
        {
            printf("Nepoznata opcija.\n");
        }
    }

    return 0;
}