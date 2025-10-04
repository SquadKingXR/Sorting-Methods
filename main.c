#include <malloc.h>
#include <string.h>
#include "sortingMethods.c"

void menu(char* c) {
    printf("Select the sorting method:\n1) Bubble Sort\n2) Insertion sort\n3) Quick sort\n4) Merge sort\n5) By Max sort\n6) Exit\n");
    scanf(" %c", c);
}

int main(void) {
    char option;
    float* vector = NULL, *temp = NULL;
    size_t size = 0;
    while(1) {
        printf("\n");
        menu(&option);
        if(option >= '6' || option <= '0')
            break;
        read_vector(&vector, &size);
        printf("\nSorting steps...\n");
        switch(option) {
            case '1':
                bubble_sort(vector, size);
                break;
            
            case '2':
                insertion_sort(vector, size);
                break;

            case '3':
                quick_sort(vector, 0, size - 1, size);
                break;
            
            case '4':
                temp = (float*)malloc(size * sizeof(float));
                merge_sort(vector, 0, size - 1, size, temp);
                break;
            
            case '5':
                sort_by_max(vector, size);
                break;
        }
        free(vector);
    }
    return 0;
}