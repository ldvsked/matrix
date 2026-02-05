#include"s21_matrix.h"
#include<stdio.h>
#include<stdlib.h>

int s21_create_matrix(int rows, int columns, matrix_t *result){
    int flag = 0;
    if (rows <= 0 || columns <= 0 || result == NULL){
        flag = 1;
    } 

    double** pointer_array = NULL;
    double* values_array = NULL;

    if (!flag) {
        pointer_array = malloc(rows * sizeof(double *));
        values_array = malloc(rows * columns * sizeof(double));

        if (pointer_array == NULL || values_array == NULL){
            flag = 1;
            free(pointer_array);
            free(values_array);
        }
    }

    for (int i = 0; !flag && i < rows; i++) {
        pointer_array[i] = values_array + i * columns;
    }

   if (!flag) {
        result -> matrix = pointer_array;
        result -> rows = rows;
        result -> columns = columns;
    } 

    return flag;
}

