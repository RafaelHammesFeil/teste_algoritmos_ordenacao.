#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// --- 1. SHELL SORT ---
void shellSort(int vetor[], int n) {
    for (int gap = n/2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = vetor[i];
            int j;
            for (j = i; j >= gap && vetor[j - gap] > temp; j -= gap) {
                vetor[j] = vetor[j - gap];
            }
            vetor[j] = temp;
        }
    }
}

// --- 2. QUICK SORT ---
int particiona(int v[], int inicio, int fim) {
    int pivo = v[fim];
    int i = inicio - 1;
    for (int j = inicio; j < fim; j++) {
        if (v[j] <= pivo) {
            i++;
            int temp = v[i]; v[i] = v[j]; v[j] = temp;
        }
    }
    int temp = v[i+1]; v[i+1] = v[fim]; v[fim] = temp;
    return i + 1;
}

void quickSort(int v[], int inicio, int fim) {
    if (inicio < fim) {
        int p = particiona(v, inicio, fim);
        quickSort(v, inicio, p - 1);
        quickSort(v, p + 1, fim);
    }
}

// --- 3. MERGE SORT ---
void merge(int v[], int inicio, int meio, int fim) {
    int n1 = meio - inicio + 1;
    int n2 = fim - meio;
    // Alocação dinâmica 
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = v[inicio + i];
    for (int i = 0; i < n2; i++) R[i] = v[meio + 1 + i];

    int i = 0, j = 0, k = inicio;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) v[k++] = L[i++];
        else v[k++] = R[j++];
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
    
    free(L);
    free(R);
}

void mergeSort(int v[], int inicio, int fim) {
    if (inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;
        mergeSort(v, inicio, meio);
        mergeSort(v, meio + 1, fim);
        merge(v, inicio, meio, fim);
    }
}

// --- 4. HEAP SORT ---
void heapify(int v[], int n, int i) {
    int maior = i;
    int esq = 2*i + 1;
    int dir = 2*i + 2;
    if (esq < n && v[esq] > v[maior]) maior = esq;
    if (dir < n && v[dir] > v[maior]) maior = dir;
    if (maior != i) {
        int temp = v[i]; v[i] = v[maior]; v[maior] = temp;
        heapify(v, n, maior);
    }
}

void heapSort(int v[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(v, n, i);
    for (int i = n - 1; i > 0; i--) {
        int temp = v[0]; v[0] = v[i]; v[i] = temp;
        heapify(v, i, 0);
    }
}

// --- FUNÇÕES AUXILIARES ---
void preencherVetorAleatorio(int v[], int n) {
    for(int i=0; i<n; i++) v[i] = rand() % 100000; // Números entre 0 e 99999
}

void copiarVetor(int origem[], int destino[], int n) {
    for(int i=0; i<n; i++) destino[i] = origem[i];
}

int main() {
    //TAMANHO DO TESTE
    int N = 200000; 
    
    printf("Iniciando benchmark com vetor de %d elementos...\n", N);
    
    // Alocação dinâmica
    int *vetorOriginal = (int*)malloc(N * sizeof(int));
    int *vetorTeste = (int*)malloc(N * sizeof(int));
    
    srand(time(NULL)); 
    preencherVetorAleatorio(vetorOriginal, N);
    
    clock_t inicio, fim;
    double tempo_gasto;

    // --- TESTE SHELL SORT ---
    copiarVetor(vetorOriginal, vetorTeste, N);
    inicio = clock();
    shellSort(vetorTeste, N);
    fim = clock();
    tempo_gasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    printf("Shell Sort: %f segundos\n", tempo_gasto);

    // --- TESTE QUICK SORT ---
    copiarVetor(vetorOriginal, vetorTeste, N);
    inicio = clock();
    quickSort(vetorTeste, 0, N-1);
    fim = clock();
    tempo_gasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    printf("Quick Sort: %f segundos\n", tempo_gasto);

    // --- TESTE MERGE SORT ---
    copiarVetor(vetorOriginal, vetorTeste, N);
    inicio = clock();
    mergeSort(vetorTeste, 0, N-1);
    fim = clock();
    tempo_gasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    printf("Merge Sort: %f segundos\n", tempo_gasto);

    // --- TESTE HEAP SORT ---
    copiarVetor(vetorOriginal, vetorTeste, N);
    inicio = clock();
    heapSort(vetorTeste, N);
    fim = clock();
    tempo_gasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    printf("Heap Sort:  %f segundos\n", tempo_gasto);

    // Liberar memória
    free(vetorOriginal);
    free(vetorTeste);
    
    return 0;
}