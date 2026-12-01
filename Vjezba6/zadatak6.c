#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE (128)
#define FILE_NAME "racuni.txt"

/* ARTIKL - cvor liste artikala jednog racuna */
typedef struct _Artikl* PositionA;
typedef struct _Artikl {
    char naziv[MAX_LINE];
    int kolicina;
    double cijena;
    PositionA next;
} Artikl;

/* RACUN - cvor liste racuna. Datum se cuva kao jedan broj GGGGMMDD (npr. 20240315),
   pa se datumi usporedjuju kao obicni brojevi. 'artikli' je Head liste artikala tog racuna. */
typedef struct _Racun* PositionR;
typedef struct _Racun {
    int datum;
    Artikl artikli;
    PositionR next;
} Racun;

int napraviDatum(int g, int m, int d);
int ispisDatum(int datum);
int umetniArtikl(PositionA head, char* naziv, int kolicina, double cijena);
int umetniRacun(PositionR head, PositionR novi);
int citajRacun(char* imeDatoteke, PositionR head);
int citajRacune(char* imeDatoteke, PositionR head);
int ispisRacuna(PositionR p);
int upit(PositionR head, char* naziv, int datumOd, int datumDo);
int oslobodiSve(PositionR head);

int main(void) {
    Racun head = { .datum = 0, .artikli = { .next = NULL }, .next = NULL };
    char naziv[MAX_LINE] = { 0 };
    int g1 = 0, m1 = 0, d1 = 0;
    int g2 = 0, m2 = 0, d2 = 0;

    /* 1. ucitaj sve racune iz racuni.txt u sortiranu listu */
    if (citajRacune(FILE_NAME, &head) != 0) {
        return -1;
    }

    printf("Ucitani racuni (sortirano po datumu):\n");
    ispisRacuna(head.next);

    /* 2. upit korisnika: artikl i vremensko razdoblje */
    printf("\nNaziv artikla: ");
    scanf(" %[^\n]", naziv);
    printf("Pocetni datum (GGGG-MM-DD): ");
    scanf("%d-%d-%d", &g1, &m1, &d1);
    printf("Zavrsni datum (GGGG-MM-DD): ");
    scanf("%d-%d-%d", &g2, &m2, &d2);

    upit(&head, naziv, napraviDatum(g1, m1, d1), napraviDatum(g2, m2, d2));

    /* 3. oslobodi sve: artikle svakog racuna pa racune */
    oslobodiSve(&head);
    return 0;
}

/* datum GGGG-MM-DD -> jedan broj GGGGMMDD, da se moze usporedjivati s < i > */
int napraviDatum(int g, int m, int d) {
    return g * 10000 + m * 100 + d;
}

/* broj GGGGMMDD -> ispis u obliku GGGG-MM-DD */
int ispisDatum(int datum) {
    printf("%04d-%02d-%02d", datum / 10000, (datum / 100) % 100, datum % 100);
    return 0;
}

/* SORTIRANI UNOS ARTIKLA po nazivu (abecedno, strcmp) u listu jednog racuna */
int umetniArtikl(PositionA head, char* naziv, int kolicina, double cijena) {
    PositionA q = head;
    PositionA novi = (PositionA)malloc(sizeof(Artikl));
    if (novi == NULL) {
        printf("Greska: neuspjela alokacija memorije.\n");
        return -1;
    }

    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;

    while (q->next != NULL && strcmp(q->next->naziv, naziv) < 0) {
        q = q->next;
    }
    novi->next = q->next;
    q->next = novi;

    return 0;
}

/* SORTIRANI UNOS RACUNA po datumu, od najstarijeg prema najnovijem */
int umetniRacun(PositionR head, PositionR novi) {
    PositionR q = head;

    while (q->next != NULL && q->next->datum < novi->datum) {
        q = q->next;
    }
    novi->next = q->next;
    q->next = novi;

    return 0;
}

/* CITANJE JEDNOG RACUNA: prvi redak je datum, svaki sljedeci je artikl u obliku
   "naziv, kolicina, cijena". %[^,] cita sve do zareza, pa naziv smije imati razmake. */
int citajRacun(char* imeDatoteke, PositionR head) {
    FILE* fp = fopen(imeDatoteke, "r");
    PositionR novi = NULL;
    char buffer[MAX_LINE] = { 0 };
    char naziv[MAX_LINE] = { 0 };
    int g = 0, m = 0, d = 0;
    int kolicina = 0;
    double cijena = 0.0;

    if (fp == NULL) {
        printf("Greska: datoteka %s se ne moze otvoriti.\n", imeDatoteke);
        return -1;
    }

    if (fgets(buffer, MAX_LINE, fp) == NULL || sscanf(buffer, "%d-%d-%d", &g, &m, &d) != 3) {
        printf("Greska: datoteka %s ne pocinje datumom.\n", imeDatoteke);
        fclose(fp);
        return -1;
    }

    novi = (PositionR)malloc(sizeof(Racun));
    if (novi == NULL) {
        printf("Greska: neuspjela alokacija memorije.\n");
        fclose(fp);
        return -1;
    }
    novi->datum = napraviDatum(g, m, d);
    novi->artikli.next = NULL;
    novi->next = NULL;

    while (fgets(buffer, MAX_LINE, fp) != NULL) {
        if (sscanf(buffer, " %[^,], %d, %lf", naziv, &kolicina, &cijena) == 3) {
            umetniArtikl(&novi->artikli, naziv, kolicina, cijena);
        }
    }
    fclose(fp);

    return umetniRacun(head, novi);
}

/* CITANJE POPISA: svaki redak racuni.txt je ime datoteke jednog racuna */
int citajRacune(char* imeDatoteke, PositionR head) {
    FILE* fp = fopen(imeDatoteke, "r");
    char imeRacuna[MAX_LINE] = { 0 };

    if (fp == NULL) {
        printf("Greska: datoteka %s se ne moze otvoriti.\n", imeDatoteke);
        return -1;
    }

    while (fscanf(fp, "%s", imeRacuna) == 1) {
        citajRacun(imeRacuna, head);
    }
    fclose(fp);

    return 0;
}

/* ispis svih racuna i njihovih artikala - vanjska petlja po racunima, unutarnja po artiklima */
int ispisRacuna(PositionR p) {
    PositionA a = NULL;

    for (; p != NULL; p = p->next) {
        printf("Racun ");
        ispisDatum(p->datum);
        printf(":\n");
        for (a = p->artikli.next; a != NULL; a = a->next) {
            printf("  %-15s %3d x %6.2f EUR\n", a->naziv, a->kolicina, a->cijena);
        }
    }

    return 0;
}

/* UPIT: prodje racune u zadanom razdoblju (lista je sortirana po datumu, pa staje kod
   prvog racuna novijeg od zavrsnog datuma), u svakom prodje artikle i za trazeni naziv
   zbroji kolicinu i potroseno (kolicina * cijena) */
int upit(PositionR head, char* naziv, int datumOd, int datumDo) {
    PositionR r = NULL;
    PositionA a = NULL;
    int ukupnaKolicina = 0;
    double ukupnoNovca = 0.0;

    for (r = head->next; r != NULL && r->datum <= datumDo; r = r->next) {
        if (r->datum >= datumOd) {
            for (a = r->artikli.next; a != NULL; a = a->next) {
                if (strcmp(a->naziv, naziv) == 0) {
                    ukupnaKolicina += a->kolicina;
                    ukupnoNovca += a->kolicina * a->cijena;
                }
            }
        }
    }

    printf("\nArtikl '%s' u razdoblju ", naziv);
    ispisDatum(datumOd);
    printf(" do ");
    ispisDatum(datumDo);
    printf(":\n  kupljeno %d kom, potroseno %.2f EUR\n", ukupnaKolicina, ukupnoNovca);

    return 0;
}

/* OSLOBADJANJE: za svaki racun prvo oslobodi njegovu listu artikala, pa sam racun */
int oslobodiSve(PositionR head) {
    PositionR r = NULL;
    PositionA a = NULL;

    while (head->next != NULL) {
        r = head->next;
        head->next = r->next;

        while (r->artikli.next != NULL) {
            a = r->artikli.next;
            r->artikli.next = a->next;
            free(a);
        }
        free(r);
    }

    return 0;
}
