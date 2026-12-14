#include <stdio.h>
#include <stdlib.h>

typedef struct _cvor
{
    int vrijednost;
    struct _cvor *left;
    struct _cvor *right;

} Cvor;


Cvor* noviCvor(int vrijednost)
{
    Cvor *novi = (Cvor*)malloc(sizeof(Cvor));
    novi->vrijednost = vrijednost;
    novi->left = NULL;
    novi->right = NULL;

    return novi;
}

Cvor* ubaci(Cvor *root, int vrijednost)
{
    if (root == NULL)
    {
        return noviCvor(vrijednost);
    }

    if (vrijednost < root->vrijednost)
    {
        root->left = ubaci(root->left, vrijednost);
    }
    else if (vrijednost > root->vrijednost)
    {
        root->right = ubaci(root->right, vrijednost);
    }
    else
    {
        printf("Vrijednost %d vec postoji u stablu.\n", vrijednost);
    }

    return root;
}

Cvor* pronadi(Cvor *root, int vrijednost)
{
    if (root == NULL)
    {
        return NULL;
    }

    if (vrijednost == root->vrijednost)
    {
        return root;
    }
    else if (vrijednost < root->vrijednost)
    {
        return pronadi(root->left, vrijednost);
    }
    else
    {
        return pronadi(root->right, vrijednost);
    }
}

Cvor* pronadiMin(Cvor *root)
{
    Cvor *p = root;

    while (p->left != NULL)
    {
        p = p->left;
    }

    return p;
}

Cvor* obrisi(Cvor *root, int vrijednost)
{
    if (root == NULL)
    {
        printf("Vrijednost %d ne postoji u stablu.\n", vrijednost);
        return NULL;
    }

    if (vrijednost < root->vrijednost)
    {
        root->left = obrisi(root->left, vrijednost);
    }
    else if (vrijednost > root->vrijednost)
    {
        root->right = obrisi(root->right, vrijednost);
    }
    else
    {
        if (root->left == NULL && root->right == NULL) //nema djece
        {
            free(root);
            return NULL;
        }
        else if (root->left == NULL) //jedno dite
        {
            Cvor *desni = root->right;
            free(root);
            return desni;
        }
        else if (root->right == NULL) // jedno dite
        {
            Cvor *lijevi = root->left;
            free(root);
            return lijevi;
        }
        else  //oboje dijece
        {
            Cvor *nasljednik = pronadiMin(root->right);
            root->vrijednost = nasljednik->vrijednost;
            root->right = obrisi(root->right, nasljednik->vrijednost);
        }
    }

    return root;
}

void inorder(Cvor *root)
{
    if (root == NULL)
    {
        return;
    }

    inorder(root->left);
    printf("%d ", root->vrijednost);
    inorder(root->right);
}

void preorder(Cvor *root)
{
    if (root == NULL)
    {
        return;
    }

    printf("%d ", root->vrijednost);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Cvor *root)
{
    if (root == NULL)
    {
        return;
    }

    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->vrijednost);
}

void levelorder(Cvor *root)
{
    if (root == NULL)
    {
        return;
    }

    Cvor *red[1000];
    int pocetak = 0;
    int kraj = 0;

    red[kraj] = root;
    kraj++;

    while (pocetak < kraj)
    {
        Cvor *trenutni = red[pocetak];
        pocetak++;

        printf("%d ", trenutni->vrijednost);

        if (trenutni->left != NULL)
        {
            red[kraj] = trenutni->left;
            kraj++;
        }
        if (trenutni->right != NULL)
        {
            red[kraj] = trenutni->right;
            kraj++;
        }
    }
}

int main()
{
    Cvor *root = NULL;

    int izbor = 0;
    int vrijednost;

    while (izbor != 8)
    {
        printf("\n1-unos 2-inorder 3-preorder 4-postorder 5-levelorder 6-brisanje 7-pronalazenje 8-izlaz\n");
        printf("Izbor: ");
        scanf("%d", &izbor);

        if (izbor == 1)
        {
            printf("Unesi vrijednost: ");
            scanf("%d", &vrijednost);
            root = ubaci(root, vrijednost);
        }
        else if (izbor == 2)
        {
            printf("Inorder: ");
            inorder(root);
            printf("\n");
        }
        else if (izbor == 3)
        {
            printf("Preorder: ");
            preorder(root);
            printf("\n");
        }
        else if (izbor == 4)
        {
            printf("Postorder: ");
            postorder(root);
            printf("\n");
        }
        else if (izbor == 5)
        {
            printf("Levelorder: ");
            levelorder(root);
            printf("\n");
        }
        else if (izbor == 6)
        {
            printf("Unesi vrijednost za brisanje: ");
            scanf("%d", &vrijednost);
            root = obrisi(root, vrijednost);
        }
        else if (izbor == 7)
        {
            printf("Unesi vrijednost za pronalazenje: ");
            scanf("%d", &vrijednost);
            Cvor *nadjeni = pronadi(root, vrijednost);

            if (nadjeni != NULL)
            {
                printf("Vrijednost %d postoji u stablu.\n", vrijednost);
            }
            else
            {
                printf("Vrijednost %d ne postoji u stablu.\n", vrijednost);
            }
        }
        else if (izbor == 8)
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