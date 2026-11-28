#ifndef ARRAY_UTILS_H
#define ARRAY_UTILS_H

#define MAX_ARRAY_SIZE 100

// Ввод массива формата [1, -2, 30] из строки. Возвращает количество элементов или -1 при ошибке.
int inputArray(int arr[], int maxSize);

// Вывод массива в квадратных скобках с выровненной шириной элементов
void printArray(const int arr[], int size);

// Сортировки с параметром трассировки trace ('t' - выводить шаги, 'f' - не выводить)
void bubbleSort(int arr[], int size, char trace);
void insertionSort(int arr[], int size, char trace);
void quickSort(int arr[], int size, char trace);

#endif
