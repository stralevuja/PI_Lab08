#include <stdio.h>
#include <stdlib.h>

typedef struct { //init
    char naziv[30];
    int brpost;
    int brprim;
    double brbod;
} TIM;

void ucitaj(TIM *t);
TIM* formiraj(int *n);
void sortiraj(TIM *t, int n);
void ispisi(TIM *t, int n); //protos

int main(void) {
    int n;
    TIM *timovi = formiraj(&n);
    sortiraj(timovi, n);
    ispisi(timovi, n);

    free(timovi); //frees mem

    return 0;
}

void ucitaj(TIM *t) { //ucitava jedan tim
    printf("Unesite naziv tima: ");
    scanf("%29s", t->naziv);
    printf("Unesite broj postignutih golova: ");
    scanf("%d", &t->brpost);
    printf("Unesite broj primljenih golova: ");
    scanf("%d", &t->brprim);
    printf("Unesite broj bodova: ");
    scanf("%lf", &t->brbod);
}

TIM* formiraj(int *n) {
    do {
        printf("Unesite broj timova: ");
        scanf("%d", n);
    } while (*n <= 0);

    TIM *t = malloc((*n)*sizeof(TIM)); //mem alloc
    if (!t) { //error handling
        printf("Greska pri alokaciji memorije!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < *n; i++) ucitaj(&t[i]);
    return t;
}

void sortiraj(TIM *t, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-1-i; j++) {

            if (t[j].brbod < t[j+1].brbod ||
               (t[j].brbod == t[j+1].brbod && (t[j].brpost - t[j].brprim) < (t[j+1].brpost - t[j+1].brprim)) ||
               (t[j].brbod == t[j+1].brbod && (t[j].brpost - t[j].brprim) == (t[j+1].brpost - t[j+1].brprim) && t[j].brpost < t[j+1].brpost)) {

                TIM tmp = t[j];
                t[j] = t[j+1];
                t[j+1] = tmp;
                }
        }
    }
}

void ispisi(TIM *t, int n) {
    printf("RB. NAZIV                          GPO GPR GR BOD\n");
    for (int i = 0; i < n; i++) {
        printf("%2d. %-30s %3d %3d %2d %3g\n", i+1, t[i].naziv, t[i].brpost, t[i].brprim, t[i].brpost-t[i].brprim, t[i].brbod);
    }
}