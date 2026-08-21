#include <stdio.h>
#include <stdlib.h>

#define BESKONACNO 99999999
#define MAKS_USPUTNIH 8


struct Cvor {
    int idDestinacije;
    int tezinaPuta;
    struct Cvor* naredni;
};

struct Graf {
    int brojLokacija;
    struct Cvor** nizPuteva;
};

void dodajNovuGranu(struct Graf* g, int pocetak, int kraj, int tezina) {
    struct Cvor* veza1 = (struct Cvor*)malloc(sizeof(struct Cvor));
    veza1->idDestinacije = kraj;
    veza1->tezinaPuta = tezina;
    veza1->naredni = g->nizPuteva[pocetak];
    g->nizPuteva[pocetak] = veza1;

    struct Cvor* veza2 = (struct Cvor*)malloc(sizeof(struct Cvor));
    veza2->idDestinacije = pocetak;
    veza2->tezinaPuta = tezina;
    veza2->naredni = g->nizPuteva[kraj];
    g->nizPuteva[kraj] = veza2;
}

struct Graf* ucitajPodatke(const char* imeFajla) {
    FILE* datoteka = fopen(imeFajla, "r");
    if (!datoteka) {
        printf("Greska pri otvaranju datoteke %s!\n", imeFajla);
        return NULL;
    }

    int cvorovi;
    long long grane;
    fscanf(datoteka, "%d %lld", &cvorovi, &grane);

    struct Graf* g = (struct Graf*)malloc(sizeof(struct Graf));
    g->brojLokacija = cvorovi;
    g->nizPuteva = (struct Cvor**)malloc(cvorovi * sizeof(struct Cvor*));

    for (int i = 0; i < cvorovi; i++) g->nizPuteva[i] = NULL;

    printf("Parsiranje grafa iz datoteke... ");
    for (long long i = 0; i < grane; i++) {
        int v1, v2, dist;
        fscanf(datoteka, "%d %d %d", &v1, &v2, &dist);
        dodajNovuGranu(g, v1, v2, dist);
    }
    fclose(datoteka);
    printf("Graf uspjesno ucitan!\n\n");
    return g;
}

void ispisRute(int* istorija, int trenutni, int preskoci) {
    if (istorija[trenutni] != -1) {
        ispisRute(istorija, istorija[trenutni], preskoci);
        printf(" >>> %d", trenutni);
    } else if (!preskoci) {
        printf("%d", trenutni);
    }
}

void pronadjiPuteve(struct Graf* g, int izvor, int* dist, int* roditelj) {
    int V = g->brojLokacija;
    int* posjecen = (int*)calloc(V, sizeof(int));

    for (int i = 0; i < V; i++) {
        dist[i] = BESKONACNO;
        roditelj[i] = -1;
    }
    dist[izvor] = 0;

    for (int i = 0; i < V - 1; i++) {
        int minUdaljenost = BESKONACNO, u = -1;

        for (int j = 0; j < V; j++) {
            if (!posjecen[j] && dist[j] < minUdaljenost) {
                minUdaljenost = dist[j];
                u = j;
            }
        }

        if (u == -1) break;
        posjecen[u] = 1;

        struct Cvor* susjed = g->nizPuteva[u];
        while (susjed != NULL) {
            int v = susjed->idDestinacije;
            int w = susjed->tezinaPuta;

            if (!posjecen[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                roditelj[v] = u;
            }
            susjed = susjed->naredni;
        }
    }
    free(posjecen);
}

void evaluirajKombinaciju(int* perm, int brTacki, int* zadaniCvorovi, int** matriceDist, int* najboljiSkor, int* najboljaPerm) {
    int lokalniTrosak = 0;
    int indeksPrethodnog = 0;

    for (int i = 0; i < brTacki; i++) {
        int idIduceg = perm[i];
        int put = matriceDist[indeksPrethodnog][zadaniCvorovi[idIduceg]];
        if (put == BESKONACNO) return;
        lokalniTrosak += put;
        indeksPrethodnog = idIduceg;
    }

    int putKraj = matriceDist[indeksPrethodnog][zadaniCvorovi[brTacki + 1]];
    if (putKraj == BESKONACNO) return;
    lokalniTrosak += putKraj;

    if (lokalniTrosak < *najboljiSkor) {
        *najboljiSkor = lokalniTrosak;
        for (int i = 0; i < brTacki; i++) najboljaPerm[i] = perm[i];
    }
}

void permutujNiz(int* niz, int poc, int kraj, int brTacki, int* zadaniCvorovi, int** matriceDist, int* najboljiSkor, int* najboljaPerm) {
    if (poc == kraj) {
        evaluirajKombinaciju(niz, brTacki, zadaniCvorovi, matriceDist, najboljiSkor, najboljaPerm);
    } else {
        for (int i = poc; i <= kraj; i++) {
            int temp = niz[poc]; niz[poc] = niz[i]; niz[i] = temp;
            permutujNiz(niz, poc + 1, kraj, brTacki, zadaniCvorovi, matriceDist, najboljiSkor, najboljaPerm);
            temp = niz[poc]; niz[poc] = niz[i]; niz[i] = temp;
        }
    }
}

void kalkulisiTranzitnePuteve(struct Graf* g, int start, int cilj, int* usputne, int brUsputnih) {
    int brojTacakaTSP = brUsputnih + 2;
    int* sveTacke = (int*)malloc(brojTacakaTSP * sizeof(int));
    sveTacke[0] = start;
    for (int i = 0; i < brUsputnih; i++) sveTacke[i + 1] = usputne[i];
    sveTacke[brUsputnih + 1] = cilj;

    int** udaljenosti = (int**)malloc((brUsputnih + 1) * sizeof(int*));
    int** roditelji = (int**)malloc((brUsputnih + 1) * sizeof(int*));

    for (int i = 0; i <= brUsputnih; i++) {
        udaljenosti[i] = (int*)malloc(g->brojLokacija * sizeof(int));
        roditelji[i] = (int*)malloc(g->brojLokacija * sizeof(int));
        pronadjiPuteve(g, sveTacke[i], udaljenosti[i], roditelji[i]);
    }

    int* tekuciRedoslijed = (int*)malloc(brUsputnih * sizeof(int));
    int* idealanRedoslijed = (int*)malloc(brUsputnih * sizeof(int));
    for (int i = 0; i < brUsputnih; i++) tekuciRedoslijed[i] = i + 1;

    int apsolutniMinimum = BESKONACNO;
    permutujNiz(tekuciRedoslijed, 0, brUsputnih - 1, brUsputnih, sveTacke, udaljenosti, &apsolutniMinimum, idealanRedoslijed);

    if (apsolutniMinimum == BESKONACNO) {
        printf("\nGRESKA: Neke usputne stanice su izolovane od ostatka mreze!\n");
    } else {
        printf("\n+++ OPTIMALNA RUTA +++\n");
        printf("Putanja putovanja: ");

        int indeksPrethodnog = 0;
        for (int i = 0; i < brUsputnih; i++) {
            int idSljedeceg = idealanRedoslijed[i];
            int preskoci = (i > 0) ? 1 : 0;
            ispisRute(roditelji[indeksPrethodnog], sveTacke[idSljedeceg], preskoci);
            indeksPrethodnog = idSljedeceg;
        }
        int preskoci = (brUsputnih > 0) ? 1 : 0;
        ispisRute(roditelji[indeksPrethodnog], sveTacke[brUsputnih + 1], preskoci);

        printf("\n\nSveukupna potrosnja / distanca iznosi: %d\n", apsolutniMinimum);
        printf("++++++++++++++++++++++\n");
    }

    for (int i = 0; i <= brUsputnih; i++) {
        free(udaljenosti[i]); free(roditelji[i]);
    }
    free(udaljenosti); free(roditelji);
    free(sveTacke); free(tekuciRedoslijed); free(idealanRedoslijed);
}

int main() {
    char datotekaUnos[100];
    printf("Unesite naziv datoteke za ucitavanje (npr. moja_mapa.txt): ");
    scanf("%s", datotekaUnos);

    struct Graf* glavniGraf = ucitajPodatke(datotekaUnos);
    if (!glavniGraf) return 1;

    int polaziste, odrediste, brStanica;

    printf("Unesite broj polaznog grada (0 do %d): ", glavniGraf->brojLokacija - 1);
    scanf("%d", &polaziste);

    printf("Unesite broj odredisnog grada (0 do %d): ", glavniGraf->brojLokacija - 1);
    scanf("%d", &odrediste);

    printf("Koliko usputnih gradova zelite posjetiti? (0 za direktnu rutu, max %d): ", MAKS_USPUTNIH);
    scanf("%d", &brStanica);

    if (brStanica > MAKS_USPUTNIH) {
        printf("Prevelik broj usputnih stanica!\n");
        return 1;
    }

    if (brStanica > 0) {
        int* stanice = (int*)malloc(brStanica * sizeof(int));
        for (int j = 0; j < brStanica; j++) {
            printf("Unesite broj grada za usputnu stanicu %d: ", j + 1);
            scanf("%d", &stanice[j]);
        }
        kalkulisiTranzitnePuteve(glavniGraf, polaziste, odrediste, stanice, brStanica);
        free(stanice);
    } else {
        int* dist = (int*)malloc(glavniGraf->brojLokacija * sizeof(int));
        int* roditelj = (int*)malloc(glavniGraf->brojLokacija * sizeof(int));

        pronadjiPuteve(glavniGraf, polaziste, dist, roditelj);

        if (dist[odrediste] != BESKONACNO) {
            printf("\n+++ OPTIMALNA RUTA +++\nPutanja putovanja: ");
            ispisRute(roditelj, odrediste, 0);
            printf("\n\nSveukupna potrosnja / distanca iznosi: %d\n", dist[odrediste]);
            printf("++++++++++++++++++++++\n");
        } else {
            printf("Nazalost, ne postoji prohodan put.\n");
        }
        free(dist); free(roditelj);
    }

    return 0;
}
