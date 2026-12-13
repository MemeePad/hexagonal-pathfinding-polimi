#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define MAX_ROTTE_AERE 5
#define KO printf("KO\n")
#define OK printf("OK\n")


typedef struct NodoCP {
    int x, y, costo;
} NodoCP;

typedef struct CP {
    NodoCP* nodi;
    int dimensione;
    int capacita;
} CP;

typedef struct {
    int dest_x, dest_y, costo;
} RottaAerea;

typedef struct {
    int costo;
    int num_rotte_aeree;
    RottaAerea rotte_aeree[MAX_ROTTE_AERE];
} Esagono;

struct {
    int righe, colonne;
    Esagono* griglia;
} Mappa;


void pulisci_mappa();
int e_valido(int x, int y);
int ottieni_indice(int x, int y);
void ottieni_vicini(int x, int y, int vicini[6][2]);
void init(int c, int r);
void change_cost(int x, int y, int v, int raggio);
void toggle_air_route(int x1, int y1, int x2, int y2);
void travel_cost(int xs, int ys, int xd, int yd);

void scambia_nodi(NodoCP* a, NodoCP* b);
void heap_y_giu(CP* cp, int i);
void heap_y_su(CP* cp, int i);
void crea_cp(CP* cp, int capacita);
void distruggi_cp(CP* cp);
void inserisci_cp(CP* cp, int x, int y, int costo);
NodoCP estrae_min_cp(CP* cp);
int cp_vuota(CP* cp);


void pulisci_mappa() {
    if (Mappa.griglia != NULL) {
        free(Mappa.griglia);
        Mappa.griglia = NULL;
        Mappa.righe = 0;
        Mappa.colonne = 0;
    }
}

int e_valido(int x, int y) {
    return x >= 0 && x < Mappa.colonne && y >= 0 && y < Mappa.righe;
}

int ottieni_indice(int x, int y) {
    if (!e_valido(x, y)) return -1;
    return y * Mappa.colonne + x;
}

void ottieni_vicini(int x, int y, int vicini[6][2]) {
    vicini[0][0] = x + 1; vicini[0][1] = y;
    vicini[1][0] = x - 1; vicini[1][1] = y;

    if (y % 2 != 0) {
        vicini[2][0] = x;     vicini[2][1] = y + 1;
        vicini[3][0] = x + 1; vicini[3][1] = y + 1;
        vicini[4][0] = x;     vicini[4][1] = y - 1;
        vicini[5][0] = x + 1; vicini[5][1] = y - 1;
    } else {
        vicini[2][0] = x - 1; vicini[2][1] = y + 1;
        vicini[3][0] = x;     vicini[3][1] = y + 1;
        vicini[4][0] = x - 1; vicini[4][1] = y - 1;
        vicini[5][0] = x;     vicini[5][1] = y - 1;
    }
}

void scambia_nodi(NodoCP* a, NodoCP* b) {
    NodoCP temp = *a;
    *a = *b;
    *b = temp;
}

void heap_y_giu(CP* cp, int i) {
    int ind_min = i;
    int ind_sx = 2 * i + 1;
    int ind_dx = 2 * i + 2;

    if (ind_sx < cp->dimensione && cp->nodi[ind_sx].costo < cp->nodi[ind_min].costo)
        ind_min = ind_sx;

    if (ind_dx < cp->dimensione && cp->nodi[ind_dx].costo < cp->nodi[ind_min].costo)
        ind_min = ind_dx;

    if (ind_min != i) {
        scambia_nodi(&cp->nodi[i], &cp->nodi[ind_min]);
        heap_y_giu(cp, ind_min);
    }
}

void heap_y_su(CP* cp, int i) {
    while (i != 0 && cp->nodi[(i - 1) / 2].costo > cp->nodi[i].costo) {
        scambia_nodi(&cp->nodi[i], &cp->nodi[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void crea_cp(CP* cp, int capacita) {
    cp->nodi = (NodoCP*)malloc(sizeof(NodoCP) * capacita);
    if (!cp->nodi) exit(1);
    cp->dimensione = 0;
    cp->capacita = capacita;
}

void distruggi_cp(CP* cp) {
    free(cp->nodi);
}

void inserisci_cp(CP* cp, int x, int y, int costo) {
    if (cp->dimensione >= cp->capacita) {
        return;
    }

    cp->dimensione++;
    int i = cp->dimensione - 1;
    cp->nodi[i] = (NodoCP){x, y, costo};
    heap_y_su(cp, i);
}

NodoCP estrae_min_cp(CP* cp) {
    if (cp->dimensione <= 0) {
        return (NodoCP){-1, -1, INT_MAX};
    }

    NodoCP radice = cp->nodi[0];
    cp->nodi[0] = cp->nodi[cp->dimensione - 1];
    cp->dimensione--;

    if (cp->dimensione > 0) {
        heap_y_giu(cp, 0);
    }
    return radice;
}

int cp_vuota(CP* cp) {
    return cp->dimensione == 0;
}


void init(int c, int r) {
    pulisci_mappa();
    Mappa.colonne = c;
    Mappa.righe = r;
    Mappa.griglia = (Esagono*)malloc(sizeof(Esagono) * Mappa.colonne * Mappa.righe);

    if (!Mappa.griglia) {
        KO;
        return;
    }

    for (int i = 0; i < Mappa.colonne * Mappa.righe; i++) {
        Mappa.griglia[i].costo = 1;
        Mappa.griglia[i].num_rotte_aeree = 0;
    }
    OK;
}


void change_cost(int x, int y, int v, int raggio) {
    if (Mappa.griglia == NULL) {
        KO;
        return;
    }

    if (!e_valido(x, y) || raggio <= 0 || v < -10 || v > 10) {
        KO;
        return;
    }

    int dimensione_mappa = Mappa.colonne * Mappa.righe;
    int* distanze = (int*)malloc(sizeof(int) * dimensione_mappa);

    if (!distanze) exit(1);
    for (int i = 0; i < dimensione_mappa; i++) {
        distanze[i] = INT_MAX;
    }

    int* coda_x = (int*)malloc(sizeof(int) * dimensione_mappa);
    int* coda_y = (int*)malloc(sizeof(int) * dimensione_mappa);
    if (!coda_x || !coda_y) exit(1);
    int inizio = 0, fine = 0;
    distanze[ottieni_indice(x, y)] = 0;
    coda_x[fine] = x;
    coda_y[fine] = y;
    fine++;

    while (inizio < fine) {
        int cx = coda_x[inizio];
        int cy = coda_y[inizio];
        inizio++;
        int d_corrente = distanze[ottieni_indice(cx, cy)];
        if (d_corrente >= raggio) {
            continue;
        }

        int vicini[6][2];
        ottieni_vicini(cx, cy, vicini);
        for (int i = 0; i < 6; i++) {
            int nx = vicini[i][0];
            int ny = vicini[i][1];

            if (e_valido(nx, ny) && distanze[ottieni_indice(nx, ny)] == INT_MAX) {
                distanze[ottieni_indice(nx, ny)] = d_corrente + 1;
                coda_x[fine] = nx;
                coda_y[fine] = ny;
                fine++;
            }
        }
    }

    for (int i = 0; i < Mappa.colonne; i++) {

        for (int j = 0; j < Mappa.righe; j++) {
            int d = distanze[ottieni_indice(i, j)];

            if (d != INT_MAX && d < raggio) {
                int indice = ottieni_indice(i, j);
                float incremento = (float)v * fmaxf(0.0f, (float)(raggio - d) / (float)raggio);
                int costo_calcolato = Mappa.griglia[indice].costo + (int)floorf(incremento);

                if (costo_calcolato >= 1) {
                    Mappa.griglia[indice].costo = costo_calcolato;
                } else {
                    Mappa.griglia[indice].costo = 0;
                } 
            }
        }
    }
    free(distanze);
    free(coda_x);
    free(coda_y);
    OK;
}


void toggle_air_route(int x1, int y1, int x2, int y2) {
    if (Mappa.griglia == NULL || !e_valido(x1, y1) || !e_valido(x2, y2) || (x1 == x2 && y1 == y2)) {
        KO;
        return;
    }

    int indice1 = ottieni_indice(x1, y1);
    Esagono* esagono1 = &Mappa.griglia[indice1];

    int rotta_esistente_idx = -1;
    for (int i = 0; i < esagono1->num_rotte_aeree; i++) {

        if (esagono1->rotte_aeree[i].dest_x == x2 && esagono1->rotte_aeree[i].dest_y == y2) {
            rotta_esistente_idx = i;
            break;
        }
    }

    if (rotta_esistente_idx != -1) {

        for (int i = rotta_esistente_idx; i < esagono1->num_rotte_aeree - 1; i++) {
            esagono1->rotte_aeree[i] = esagono1->rotte_aeree[i + 1];
        }
        esagono1->num_rotte_aeree--;

    } else {
        if (esagono1->num_rotte_aeree < MAX_ROTTE_AERE) {

            long long somma_costi = esagono1->costo;
            int numero_elementi = 1;

            for (int i = 0; i < esagono1->num_rotte_aeree; i++) {
                somma_costi += esagono1->rotte_aeree[i].costo;
                numero_elementi++;
            }

            int costo_calcolato = (int)floor((double)somma_costi / numero_elementi);
            if (costo_calcolato >= 1) {
            esagono1->rotte_aeree[esagono1->num_rotte_aeree++] = (RottaAerea){x2, y2, costo_calcolato};
            }

        } else {
            KO;
            return;
        }
    }
    OK;
}


void travel_cost(int xs, int ys, int xd, int yd) {
    if (Mappa.griglia == NULL || !e_valido(xs, ys) || !e_valido(xd, yd)) {
        printf("-1\n");
        return;
    }

    if (xs == xd && ys == yd) {
        printf("0\n");
        return;
    }
    
    int dimensione_mappa = Mappa.colonne * Mappa.righe;
    int* distanze = (int*)malloc(sizeof(int) * dimensione_mappa);
    if (!distanze) exit(1);
    for (int i = 0; i < dimensione_mappa; i++) {
        distanze[i] = INT_MAX;
    }

    CP cp;
    crea_cp(&cp, dimensione_mappa);

    int indice_partenza = ottieni_indice(xs, ys);
    distanze[indice_partenza] = ottieni_indice(xs, ys);
    distanze[indice_partenza] = 0;
    inserisci_cp(&cp, xs, ys, 0);

    while (!cp_vuota(&cp)) {
        NodoCP corrente = estrae_min_cp(&cp);
        int cx = corrente.x;
        int cy = corrente.y;
        int costo_fino_a_qui = corrente.costo;
        int indice_corrente = ottieni_indice(cx, cy);

        if (costo_fino_a_qui > distanze[indice_corrente]) {
            continue;
        }

        if (cx == xd && cy == yd) {
            printf("%d\n", costo_fino_a_qui);
            free(distanze);
            distruggi_cp(&cp);
            return;
        }

        if (Mappa.griglia[indice_corrente].costo == 0) {
            continue;
        }

        int costo_di_uscita_terra = Mappa.griglia[indice_corrente].costo;
        int vicini[6][2];
        ottieni_vicini(cx, cy, vicini);
        for (int i = 0; i < 6; i++) {
            int nx = vicini[i][0];
            int ny = vicini[i][1];
            if (e_valido(nx, ny)) {
                int indice_vicino = ottieni_indice(nx, ny);
                int nuovo_costo_totale = costo_fino_a_qui + costo_di_uscita_terra;
                if (nuovo_costo_totale < distanze[indice_vicino]) {
                    distanze[indice_vicino] = nuovo_costo_totale;
                    inserisci_cp(&cp, nx, ny, nuovo_costo_totale);
                }
            }
        }
        
        Esagono* esagono_corrente = &Mappa.griglia[indice_corrente];
        for (int i = 0; i < esagono_corrente->num_rotte_aeree; i++) {
            RottaAerea rotta = esagono_corrente->rotte_aeree[i];
            int indice_rotta = ottieni_indice(rotta.dest_x, rotta.dest_y);
            if (indice_rotta != -1) {
                int nuovo_costo_totale = costo_fino_a_qui + rotta.costo;
                if (nuovo_costo_totale < distanze[indice_rotta]) {
                    distanze[indice_rotta] = nuovo_costo_totale;
                    inserisci_cp(&cp, rotta.dest_x, rotta.dest_y, nuovo_costo_totale);
                }
            }
        }
    }

    printf("-1\n");
    free(distanze);
    distruggi_cp(&cp);
}


int main() {
    Mappa.griglia = NULL;
    char comando[30];

    while (scanf("%s", comando) == 1) {
        if (strcmp(comando, "init") == 0) {
            int c, r;
            if (scanf("%d %d", &c, &r) != 2) continue;
            init(c, r);

        } else if (strcmp(comando, "change_cost") == 0) {
            int x, y, v, raggio;
            if (scanf("%d %d %d %d", &x, &y, &v, &raggio) != 4) continue;
            change_cost(x, y, v, raggio);

        } else if (strcmp(comando, "toggle_air_route") == 0) {
            int x1, y1, x2, y2;
            if (scanf("%d %d %d %d", &x1, &y1, &x2, &y2) != 4) continue;
            toggle_air_route(x1, y1, x2, y2);

        } else if (strcmp(comando, "travel_cost") == 0) {
            int xs, ys, xd, yd;
            if (scanf("%d %d %d %d", &xs, &ys, &xd, &yd) != 4) continue;
            travel_cost(xs, ys, xd, yd);

        } else if (strcmp(comando, "quit") == 0) {
            pulisci_mappa();
            break;
        }
    }
    return 0;
}