#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


void gerarCrescente(int *v, int n);
void gerarDecrescente(int *v, int n);
void gerarAleatorio(int *v, int n);
void trocar(int *a, int *b);
void bubbleSort(int *v, int n);
void selectionSort(int *v, int n);
void merge(int *v, int l, int m, int r);
void mergeSort(int *v, int l, int r);
void quickSort(int *v, int inicio, int fim);
void rodarTeste(char *nomeAlgoritmo, int n, int cenario);


int main() {
    int tamanhos[] = {100, 1000, 10000, 100000};
    int n_tamanhos = 4;
    char *nomes[] = {"Bubble Sort", "Selection Sort", "Quick Sort", "Merge Sort"};
    int a, t, c;

    printf("%-15s | %-12s | %-12s | %-s\n", "Algoritmo", "Elementos", "Cenario", "Tempo");
    printf("--------------------------------------------------------------------------\n");

    for (a = 0; a < 4; a++) {
        for (t = 0; t < n_tamanhos; t++) {
            for (c = 1; c <= 3; c++) {
                rodarTeste(nomes[a], tamanhos[t], c);
            }
        }
        printf("--------------------------------------------------------------------------\n");
    }

    printf("\nTeste concluido! Copie os dados acima para sua planilha.\n");
    return 0;
}

void rodarTeste(char *nomeAlgoritmo, int n, int cenario) {
    int *v = (int *)malloc(n * sizeof(int));
    if (v == NULL) return;

    if (cenario == 1) gerarCrescente(v, n);
    else if (cenario == 2) gerarDecrescente(v, n);
    else gerarAleatorio(v, n);

    clock_t inicio = clock();
    
    if (strcmp(nomeAlgoritmo, "Bubble Sort") == 0) bubbleSort(v, n);
    else if (strcmp(nomeAlgoritmo, "Selection Sort") == 0) selectionSort(v, n);
    else if (strcmp(nomeAlgoritmo, "Merge Sort") == 0) mergeSort(v, 0, n - 1);
    else if (strcmp(nomeAlgoritmo, "Quick Sort") == 0) quickSort(v, 0, n - 1);

    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

    printf("%-15s | %-12d | %-12s | %.6f s\n", nomeAlgoritmo, n, 
           (cenario == 1 ? "Crescente" : (cenario == 2 ? "Decrescente" : "Aleatorio")), tempo);
    
    free(v);
}

void gerarCrescente(int *v, int n) {
    int i;
    for (i = 0; i < n; i++) v[i] = i;
}

void gerarDecrescente(int *v, int n) {
    int i;
    for (i = 0; i < n; i++) v[i] = n - i;
}

void gerarAleatorio(int *v, int n) {
    int i;
    for (i = 0; i < n; i++) v[i] = rand() % n;
}

void trocar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int *v, int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (v[j] > v[j + 1]) trocar(&v[j], &v[j + 1]);
        }
    }
}

void selectionSort(int *v, int n) {
    int i, j, min;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++) {
            if (v[j] < v[min]) min = j;
        }
        trocar(&v[i], &v[min]);
    }
}

void merge(int *v, int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));
    for (i = 0; i < n1; i++) L[i] = v[l + i];
    for (j = 0; j < n2; j++) R[j] = v[m + 1 + j];
    i = 0; j = 0; k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) v[k++] = L[i++];
        else v[k++] = R[j++];
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
    free(L); free(R);
}

void mergeSort(int *v, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(v, l, m);
        mergeSort(v, m + 1, r);
        merge(v, l, m, r);
    }
}

void quickSort(int *v, int inicio, int fim) {
    int i = inicio, j = fim;
    int pivo = v[(inicio + fim) / 2];
    while (i <= j) {
        while (v[i] < pivo) i++;
        while (v[j] > pivo) j--;
        if (i <= j) {
            trocar(&v[i], &v[j]);
            i++; j--;
        }
    }
    if (inicio < j) quickSort(v, inicio, j);
    if (i < fim) quickSort(v, i, fim);
}
