#include <stdio.h>
#include <malloc.h>

void read_vector(float** v, size_t* size) {
    printf("Read the size of the vector: ");
    scanf("%lu", size);
    *v = (float*)malloc(*size * sizeof(float));
    printf("Read the elements of the vector: ");
    for(int i = 0; i < *size; ++i)
        scanf("%f", (*v + i));
}

void print_vector(float* v, unsigned int size) {
    for(int i = 0; i < size; ++i)
        printf("%.03f ", v[i]);
    printf("\n");
}

void bubble_sort(float* v, size_t size) {
    int sorted;
    do {
        sorted = 1; // Presupunem prin absurd ca vectorul are toate elementele sortate
        for(int i = 0; i < size - 1; ++i)
            if(v[i] > v[i + 1]) {
                float aux = v[i];
                v[i] = v[i + 1];
                v[i + 1] = aux;
                sorted = 0;
                print_vector(v, size);
            }
    }while(!sorted); // Se sorteaza pana cand nu mai gasim perechi de numere consecutive in tablou in ordine descrescatoare
}

void insertion_sort(float* v, size_t size) {
    for (int i = 1; i < size; ++i) {
        int value = v[i], j = i - 1;
        // Gasim pozitia unde sa adaugam noua valoare selectata
        while (j >= 0 && v[j] > value) {
            v[j + 1] = v[j];
            --j;
        }
        v[j + 1] = value;
        print_vector(v, size);
    }
}

void quick_sort(float* v, size_t st, size_t dr, size_t size) {
    if(st < dr) {
        size_t mij = st + (dr - st) / 2; // folosim formula asta de calcul in loc de (st + dr) / 2 pentru a evita overflow-ul
        int aux = v[st];
        v[st] = v[mij];  
        v[mij] = aux;
        size_t i = st, j = dr, d = 0;
        while(i < j) {
            if(v[i] > v[j]) {
                aux = v[i];
                v[i] = v[j];
                v[j] = aux;
                d = 1 - d;
            }
            i += d;
            j -= 1 - d;
        }
        quick_sort(v, st, i - 1, size);
        quick_sort(v, i + 1, dr, size);
    }
}

void merge_sort(float* v, size_t st, size_t dr, size_t size, float* temp) {
    if (st >= dr)
        return;
    
    size_t mij = st + (dr - st) / 2;

    // Sortam jumatatea stanga si jumatatea dreapta
    merge_sort(v, st, mij, size, temp);         
    merge_sort(v, mij + 1, dr, size, temp);      
    
    // Efectuarea algoritmului clasic de interclasare
    size_t i = st, j = mij + 1, k = 0;
    while (i <= mij && j <= dr)
        if (v[i] < v[j])
            temp[k++] = v[i++];
        else
            temp[k++] = v[j++];

    while (i <= mij)
        temp[k++] = v[i++];
    
    while (j <= dr)
        temp[k++] = v[j++];
       
    // Adaugarea elementelor sortate in vectorul principal
    for (i = st, k = 0; i <= dr; ++i, ++k)
        v[i] = temp[k];
    print_vector(v, size);
}


void sort_by_max(float* v, size_t size) {
    for (size_t i = size - 1; i > 0; --i) {
        // Presupunem ca maximul este pe prima pozitie
        size_t p = 0; 

        // Verificam care este urmatorul maxim pana la maximele anterioare
        for(size_t j = 1; j <= i; ++j)
            if(v[j] > v[p])
                p = j;

        // Punem valoarea noua gasita inaintea maximului gasit anterior
        float aux = v[i];
        v[i] = v[p];
        v[p] = aux;
        print_vector(v, size);
    }
}