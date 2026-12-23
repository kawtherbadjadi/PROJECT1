#include <stdio.h>
#include <time.h>

//sommet c'est nbElements

int tiges[3][100];
int sommet[3] = {0, 0, 0};
int nbDisques;
int afficherEtat;

int compteur = 0;

//Q3 afficher le dessin(=) 

void afficher()
{
    int i, j, k;

    printf("\n--- State of Rods ---\n\n");

    for (i = nbDisques - 1; i >= 0; i--)
    {
        for (j = 0; j < 3; j++)
        {
            if (i < sommet[j])
            {
               int disque = tiges[j][i];

                for (k = 0; k < nbDisques - disque; k++)
                    printf(" ");

                for (k = 0; k < disque; k++)
                printf("=");

            }
            else
            {
                for (k = 0; k < nbDisques - 1; k++)
                    printf(" ");

                printf("|");
            }

            printf("       ");
        }

        printf("\n");
    }

    for (j = 0; j < 3; j++)
    {
        for (k = 0; k < nbDisques; k++)
            printf("_");

        printf("       ");
    }

    printf("\n");

    printf("   A             B             C\n");
}
// Q3 Moving and displaying disks

void deplacer(char source, char destination)
{
    int disque;

    disque = tiges[source - 'A'][sommet[source - 'A'] - 1];

    sommet[source - 'A'] = sommet[source - 'A'] - 1;

    tiges[destination - 'A'][sommet[destination - 'A']] = disque;

    sommet[destination - 'A'] = sommet[destination - 'A'] + 1;

    printf("Move disk %d from %c to %c\n", disque, source, destination);

    if (afficherEtat == 1)
        afficher();
}

// Q1 

void hanoi(int n, char source, char auxiliaire, char destination)
{
    if (n == 1)
    {
        deplacer(source , destination );
        return;
    }

    hanoi(n - 1, source, destination, auxiliaire);

    deplacer(source , destination );

    hanoi(n - 1, auxiliaire, source, destination);
}

// Q4 

void hanoi_calcul(int n)
{
    if (n == 1)
    {
        compteur++;
        return;
    }

    hanoi_calcul(n - 1);
    compteur++;
    hanoi_calcul(n - 1);
}

int main()
{
    int n;
    int i, m;

    clock_t debut, fin;
    double temps;

    printf("Enter number of disks: ");
    scanf("%d", &n);

    if (n <= 0 || n > 100)
    {
        printf("Invalid number of disks.\n");
        return 0;
    }

    //Q3 Display ON /OFF

    printf("Display ON (1) / OFF (0): ");
    scanf("%d", &afficherEtat);

    if (afficherEtat != 0 && afficherEtat != 1)
    {
        printf("Invalid display choice.\n");
        return 0;
    }

    nbDisques = n;

    for (i = n; i >= 1; i--)
    {
        tiges[0][sommet[0]] = i;
        sommet[0]++;
    }

    // Q3

    if (afficherEtat == 1)
    afficher();

    // Q 1 

    hanoi(n, 'A', 'B', 'C');

    //Q4

    printf("\nLe temps d'execution :\n\n");

    for (i = 3; i <= 11; i++)
    {
        debut = clock();

        for (m = 0; m < 1000000; m++)
        {
            hanoi_calcul(i);

            temps = (double)(clock() - debut) / CLOCKS_PER_SEC;

            if (temps > 600)
            {
                printf("Execution time exceeded 10 minutes. Terminating process.\n");
                return 0;
            }
        }

        fin = clock();

        temps = (double)(fin - debut) / CLOCKS_PER_SEC;

        printf("Number of disks = %d | Execution time = %f seconds\n",i, temps);
    }

    return 0;
}