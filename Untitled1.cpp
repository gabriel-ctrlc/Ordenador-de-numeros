#include <stdio.h>
#include <stdlib.h>

int lerNumeros(const char *arquivo, int v[]) {
    FILE *fp = fopen(arquivo, "r");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo '%s' para leitura.\n", arquivo);
        return 0;
    }

    int i = 0;
    while (fscanf(fp, "%d", &v[i]) != EOF && i < 100) {
        i++;
    }

    fclose(fp);
    return i;
}


void salvarOrdenado(const char *arquivo, int v[], int n) {
    FILE *fp = fopen(arquivo, "w");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo '%s' para escrita.\n", arquivo);
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d ", v[i]);
    }

    fclose(fp);
    printf("Arquivo '%s' salvo com sucesso!\n", arquivo);
}

void bubbleSort(int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (v[j] > v[j + 1]) {
                int temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int v[], int n) {
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

void selectionSort(int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (v[j] < v[min])
                min = j;
        }
        int temp = v[i];
        v[i] = v[min];
        v[min] = temp;
    }
}

void merge(int v[], int inicio, int meio, int fim) {
    int n1 = meio - inicio + 1;
    int n2 = fim - meio;
    int L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = v[inicio + i];
    for (int j = 0; j < n2; j++)
        R[j] = v[meio + 1 + j];

    int i = 0, j = 0, k = inicio;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            v[k++] = L[i++];
        else
            v[k++] = R[j++];
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
}

void mergeSort(int v[], int inicio, int fim) {
    if (inicio < fim) {
        int meio = (inicio + fim) / 2;
        mergeSort(v, inicio, meio);
        mergeSort(v, meio + 1, fim);
        merge(v, inicio, meio, fim);
    }
}

int partition(int v[], int baixo, int alto) {
    int pivo = v[alto];
    int i = baixo - 1;
    for (int j = baixo; j < alto; j++) {
        if (v[j] <= pivo) {
            i++;
            int temp = v[i];
            v[i] = v[j];
            v[j] = temp;
        }
    }
    int temp = v[i + 1];
    v[i + 1] = v[alto];
    v[alto] = temp;
    return i + 1;
}

void quickSort(int v[], int baixo, int alto) {
    if (baixo < alto) {
        int pi = partition(v, baixo, alto);
        quickSort(v, baixo, pi - 1);
        quickSort(v, pi + 1, alto);
    }
}

int main() {
    const char *entrada = "dados.txt";
    const char *saida = "ordenado.txt";
    int v[100];
    int n, opcao, pos, novoValor;


    n = lerNumeros(entrada, v);

    if (n == 0) {
        printf("Nenhum número lido. Verifique o arquivo '%s'.\n", entrada);
        return 0;
    }

    printf("\nForam lidos %d números do arquivo '%s'.\n", n, entrada);

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Bubble Sort\n");
        printf("2 - Insertion Sort\n");
        printf("3 - Selection Sort\n");
        printf("4 - Merge Sort\n");
        printf("5 - Quick Sort\n");
        printf("6 - Alterar um valor e reordenar\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: bubbleSort(v, n); break;
            case 2: insertionSort(v, n); break;
            case 3: selectionSort(v, n); break;
            case 4: mergeSort(v, 0, n - 1); break;
            case 5: quickSort(v, 0, n - 1); break;
            case 6:
                printf("Digite a posição (0 a %d): ", n - 1);
                scanf("%d", &pos);
                printf("Novo valor: ");
                scanf("%d", &novoValor);
                v[pos] = novoValor;
                quickSort(v, 0, n - 1);
                break;
            case 0:
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }

        if (opcao >= 1 && opcao <= 6) {
            printf("\nNúmeros ordenados: ");
            for (int i = 0; i < n; i++) {
                printf("%d ", v[i]);
            }
            printf("\n");
            salvarOrdenado(saida, v, n);
        }

    } while (opcao != 0);

    return 0;
}

