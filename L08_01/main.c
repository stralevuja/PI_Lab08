#include <stdio.h>
#include <math.h>

typedef struct {
    char ime;
    double xpos;
    double ypos;
} TACKA; //def tacka

typedef struct {
    TACKA tacke[3];
} TROUGAO; //def trougao

void citaj(TACKA *t);
int provjera(TACKA *t);
TROUGAO trougao(TACKA *t);
double obim(TROUGAO tr);

int main(void) {
    TROUGAO tr;
    TACKA t[3];

    printf("Unesi tri tacke: ");
    for (int i=0; i<3; i++) citaj(&t[i]);

    if (provjera(t)) {
        tr=trougao(t);
        printf("Obim trougla je %.2lf.\n", obim(tr));
    }

    else printf("Ove tri tacke ne mogu sastaviti trougao.\n");
    return 0;
}

void citaj(TACKA *t) {
    printf("Unesi tacku (oznaka x y): ");
    scanf(" %c %lf %lf", &t->ime, &t->xpos, &t->ypos); //mijenja direktno originale
}

int provjera(TACKA *t) {
    //provjerava jesu bilo koje dvije tacke iste
    if (t->xpos==(t+1)->xpos&&t->ypos==(t+1)->ypos) return 0;
    if ((t+1)->xpos==(t+2)->xpos&&(t+1)->ypos==(t+2)->ypos) return 0;
    if ((t+2)->xpos==t->xpos&&(t+2)->ypos==t->ypos) return 0;
    //provjerava kolinearnost (ima formula ne pitaj)
    if (((t+1)->xpos-t->xpos)*((t+2)->ypos-t->ypos)-((t+2)->xpos-t->xpos)*((t+1)->ypos-t->ypos)==0) return 0;

    return 1;
}

TROUGAO trougao(TACKA *t) {
    TROUGAO tr;
    tr.tacke[0]=*t;
    tr.tacke[1]=*(t+1);
    tr.tacke[2]=*(t+2);
    return tr; //definise trougao
}

double obim(TROUGAO tr) {
    double l1, l2, l3, o;
    l1=sqrt(pow(tr.tacke[1].xpos-tr.tacke[0].xpos, 2)+pow(tr.tacke[1].ypos-tr.tacke[0].ypos, 2)); //distanca ab
    l2=sqrt(pow(tr.tacke[2].xpos-tr.tacke[1].xpos, 2)+pow(tr.tacke[2].ypos-tr.tacke[1].ypos, 2)); //distanca bc
    l3=sqrt(pow(tr.tacke[0].xpos-tr.tacke[2].xpos, 2)+pow(tr.tacke[0].ypos-tr.tacke[2].ypos, 2)); //distanca ca
    o=l1+l2+l3; //obim
    return o;
}