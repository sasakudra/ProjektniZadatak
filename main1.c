#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int ukupanBrojCvorova;
    double procenatGustine;
    char nazivDatoteke[100];

    printf("=========================================\n");
    printf("       SISTEM ZA GENERISANJE MAPA        \n");
    printf("=========================================\n");

    printf("Unesite zeljeni broj gradova (cvorova): ");
    scanf("%d", &ukupanBrojCvorova);

    printf("Unesite gustinu puteva (npr. 0.40 za 40%%): ");
    scanf("%lf", &procenatGustine);

    printf("Unesite naziv izlazne datoteke (npr. moja_mapa.txt): ");
    scanf("%s", nazivDatoteke);

    long long maksimalnoMogucihPuteva = ((long long)ukupanBrojCvorova * (ukupanBrojCvorova - 1)) / 2;
    long long brojPutevaZaKreiranje = (long long)(maksimalnoMogucihPuteva * procenatGustine);

    printf("\nPokrecem generisanje %lld puteva izmedju %d gradova...\n", brojPutevaZaKreiranje, ukupanBrojCvorova);

    // Upotreba 1D niza za simulaciju 2D matrice
    // calloc automatski postavlja sve vrijednosti na 0
    char* mapaVeza = (char*)calloc((long long)ukupanBrojCvorova * ukupanBrojCvorova, sizeof(char));

    if (mapaVeza == NULL) {
        printf("Greska: Nema dovoljno radne memorije za ovako veliku mapu!\n");
        return 1;
    }

    FILE* izlazniFajl = fopen(nazivDatoteke, "w");
    if (izlazniFajl == NULL) {
        printf("Greska pri kreiranju datoteke!\n");
        free(mapaVeza);
        return 1;
    }

    fprintf(izlazniFajl, "%d %lld\n", ukupanBrojCvorova, brojPutevaZaKreiranje);

    long long trenutnoKreirano = 0;
    while (trenutnoKreirano < brojPutevaZaKreiranje) {
        int gradA = rand() % ukupanBrojCvorova;
        int gradB = rand() % ukupanBrojCvorova;

        if (gradA != gradB) {
            long long indeksAB = (long long)gradA * ukupanBrojCvorova + gradB;
            long long indeksBA = (long long)gradB * ukupanBrojCvorova + gradA;

            // Provjera da li put vec postoji
            if (mapaVeza[indeksAB] == 0) {
                mapaVeza[indeksAB] = 1;
                mapaVeza[indeksBA] = 1;

                int udaljenost = (rand() % 150) + 10; // Udaljenosti su sada od 10 do 159
                fprintf(izlazniFajl, "%d %d %d\n", gradA, gradB, udaljenost);
                trenutnoKreirano++;
            }
        }
    }

    fclose(izlazniFajl);
    free(mapaVeza);

    printf("Uspjesno zavrseno! Podaci su upisani u datoteku: %s\n", nazivDatoteke);
    return 0;
}
