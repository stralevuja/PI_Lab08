#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char naziv[30];
    char ekstenzija[10];
    int velicina;
} DOKUMENT;

DOKUMENT* formiraj(int *n);
void ispisi(DOKUMENT d);

int main(void) {
    int n;
    int vel;
    printf("Unesite broj dokumenata: ");
    scanf("%d", &n);
    DOKUMENT* d = formiraj(&n);
    printf("\nUnesi minimalnu velicinu: ");
    scanf("%d", &vel);
    for (int i = 0; i < n; i++) {
        if (d[i].velicina > vel) {
            ispisi(d[i]);
        }
    }
    free(d);
    return 0;
}

DOKUMENT* formiraj(int *n) {
    DOKUMENT* d = malloc(*n * sizeof(DOKUMENT)); //mem alloc

    if (!d) { //err
        printf("Greska pri alokaciji memorije!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < *n; i++) {
        printf("Unesite naziv dokumenta: ");
        scanf("%29s", d[i].naziv);
        printf("Unesite ekstenziju dokumenta: ");
        scanf("%9s", d[i].ekstenzija);
        printf("Unesite velicinu dokumenta: ");
        scanf("%d", &d[i].velicina);
    }

    return d;
}

void ispisi(DOKUMENT d) {
    printf("%s.%s | %d [B]\n", d.naziv, d.ekstenzija, d.velicina);
}