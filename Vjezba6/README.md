# Vježba 6

## Zadatak 6

Napisati program koji čita datoteku `racuni.txt` u kojoj su zapisani nazivi svih datoteka koje
predstavljaju pojedini račun. Na početku svake datoteke je zapisan datum u kojem je račun
izdan u formatu YYYY-MM-DD. Svaki sljedeći red u datoteci predstavlja artikl u formatu
naziv, količina, cijena. Potrebno je formirati vezanu listu računa sortiranu po datumu. Svaki
čvor vezane liste sadržava vezanu listu artikala sortiranu po nazivu artikla. Nakon toga
potrebno je omogućiti upit kojim će korisnik saznati koliko je novaca sveukupno potrošeno na
specifični artikl u određenom vremenskom razdoblju i u kojoj je količini isti kupljen.

## Datoteke

| Datoteka | Opis |
|----------|------|
| `zadatak6.c` | rješenje zadatka (lista računa, u svakom računu lista artikala) |
| `racuni.txt` | popis datoteka računa, jedno ime po retku |
| `racun1.txt`, `racun2.txt`, `racun3.txt` | računi: prvi redak datum, zatim `naziv, kolicina, cijena` |

Sve datoteke moraju biti u mapi iz koje se program pokreće (u Visual Studiju: mapa projekta).

Primjer upita: artikl `mlijeko`, od `2024-01-01` do `2024-02-28` → kupljeno 4 kom, potrošeno 4.95 EUR.
