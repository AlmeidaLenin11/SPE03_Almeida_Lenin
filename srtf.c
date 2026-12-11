#include <stdio.h>

#define MAX_P 10
#define MAX_GANTT 200

int main(void) {
    int n;
    char proceso[MAX_P][16];
    int llegada[MAX_P], rafaga[MAX_P], restante[MAX_P];
    int fin[MAX_P], retorno[MAX_P], espera[MAX_P], respuesta[MAX_P];
    int primera_ejecucion[MAX_P];

    int gantt_proc[MAX_GANTT];
    int gantt_ini[MAX_GANTT];
    int gantt_fin[MAX_GANTT];
    int total_bloques = 0;

    printf("Ingrese el numero de procesos (1 a 10): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_P) {
        printf("Error: n debe estar entre 1 y 10.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Proceso %d (Nombre Llegada Rafaga): ", i + 1);
        if (scanf("%15s %d %d", proceso[i], &llegada[i], &rafaga[i]) != 3) {
            printf("Error en la lectura de datos.\n");
            return 1;
        }
        restante[i] = rafaga[i];
        primera_ejecucion[i] = 1;
        fin[i] = 0;
        retorno[i] = 0;
        espera[i] = 0;
        respuesta[i] = 0;
    }

    int tiempo = 0;
    int completados = 0;

    while (completados < n) {
        int p = -1;

        for (int i = 0; i < n; i++) {
            if (llegada[i] <= tiempo && restante[i] > 0) {
                if (p == -1) {
                    p = i;
                } else if (restante[i] < restante[p]) {
                    p = i;
                } else if (restante[i] == restante[p]) {
                    if (llegada[i] < llegada[p]) {
                        p = i;
                    } else if (llegada[i] == llegada[p] && i < p) {
                        p = i;
                    }
                }
            }
        }

        if (total_bloques > 0 &&
            gantt_proc[total_bloques - 1] == p &&
            gantt_fin[total_bloques - 1] == tiempo) {
            gantt_fin[total_bloques - 1] = tiempo + 1;
        } else if (total_bloques < MAX_GANTT) {
            gantt_proc[total_bloques] = p;
            gantt_ini[total_bloques] = tiempo;
            gantt_fin[total_bloques] = tiempo + 1;
            total_bloques++;
        }

        if (p == -1) {
            tiempo++;
            continue;
        }

        if (primera_ejecucion[p]) {
            respuesta[p] = tiempo - llegada[p];
            primera_ejecucion[p] = 0;
        }

        restante[p]--;
        tiempo++;

        if (restante[p] == 0) {
            fin[p] = tiempo;
            completados++;
        }
    }

    printf("\nDiagrama de Gantt:\n");
    for (int i = 0; i < total_bloques; i++) {
        if (gantt_proc[i] == -1) {
            printf("IDLE[%d-%d]", gantt_ini[i], gantt_fin[i]);
        } else {
            printf("%s[%d-%d]", proceso[gantt_proc[i]], gantt_ini[i], gantt_fin[i]);
        }
        if (i < total_bloques - 1) {
            printf(" ");
        }
    }
    printf("\n\n");

    double suma_tr = 0.0, suma_te = 0.0, suma_tresp = 0.0;

    printf("%-10s %-10s %-10s %-10s %-10s %-10s %-10s\n",
           "Proceso", "TL", "R", "TF", "TR", "TE", "TResp");

    for (int i = 0; i < n; i++) {
        retorno[i] = fin[i] - llegada[i];
        espera[i] = retorno[i] - rafaga[i];

        suma_tr += retorno[i];
        suma_te += espera[i];
        suma_tresp += respuesta[i];

        printf("%-10s %-10d %-10d %-10d %-10d %-10d %-10d\n",
               proceso[i], llegada[i], rafaga[i], fin[i],
               retorno[i], espera[i], respuesta[i]);
    }

    printf("\nPromedios:\n");
    printf("Retorno promedio:   %.2f\n", suma_tr / n);
    printf("Espera promedio:    %.2f\n", suma_te / n);
    printf("Respuesta promedio: %.2f\n", suma_tresp / n);

    return 0;
}
