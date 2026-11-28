#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "array_utils.h"

// Размер буфера для считывания строки с массивом
#define INPUT_BUF_SIZE 1024

// Вспомогательная функция (видна только внутри этого файла благодаря static).
// Вычисляет количество символов, которое занимает число на экране (включая знак '-').
static int getNumberWidth(int num) {
    // Если число <= 0, сразу резервируем 1 символ под знак '-' или под сам ноль '0'
    int width = (num <= 0) ? 1 : 0;
    int temp = num;
    
    // Делим на 10, пока не посчитаем все разряды числа
    while (temp != 0) {
        width++;
        temp /= 10;
    }
    return width;
}

// Форматированный вывод массива в одну строку
void printArray(const int arr[], int size) {
    if (size <= 0) {
        printf("[]\n");
        return;
    }

    // 1. Находим самую большую длину числа в массиве
    int max_width = 0;
    for (int i = 0; i < size; i++) {
        int w = getNumberWidth(arr[i]);
        if (w > max_width) {
            max_width = w;
        }
    }
    // По условию: ширина поля = максимальная длина числа + 1
    int field_width = max_width + 1;

    // 2. Выводим элементы в квадратных скобках через запятую
    printf("[");
    for (int i = 0; i < size; i++) {
        // Спецификатор %*d подставляет field_width в качестве ширины поля
        printf("%*d", field_width, arr[i]);
        if (i < size - 1) {
            printf(",");
        }
    }
    printf("]\n");
}

// Считывание и полная валидация массива из строки
int inputArray(int arr[], int maxSize) {
    char buffer[INPUT_BUF_SIZE];
    printf("Введите массив в формате [1, -2, 3] (макс. %d элементов): ", maxSize);

    // Считываем всю строку целиком
    if (!fgets(buffer, sizeof(buffer), stdin)) {
        printf("Ошибка чтения ввода.\n");
        return -1;
    }

    // Если в буфер не попал символ '\n', значит пользователь ввёл слишком длинную строку
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int c;
        // Очищаем остаток символов в потоке ввода до конца строки
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Ошибка: введённая строка слишком длинная.\n");
        return -1;
    }

    // Обрезаем символы переноса строки (\r и \n) в конце
    buffer[strcspn(buffer, "\r\n")] = '\0';
    
    // Пропускаем пробелы в начале строки
    char *start = buffer;
    while (isspace((unsigned char)*start)) start++;

    // Удаляем пробелы в конце строки
    size_t len = strlen(start);
    while (len > 0 && isspace((unsigned char)start[len - 1])) {
        start[--len] = '\0';
    }

    // Проверяем, что строка начинается с '[' и заканчивается на ']'
    if (len < 2 || *start != '[' || start[len - 1] != ']') {
        printf("Ошибка: массив должен начинаться с '[' и заканчиваться ']'.\n");
        return -1;
    }

    // Отрезаем закрывающую скобку ']' и сдвигаем указатель за открывающую '['
    start[len - 1] = '\0';
    start++;

    // Проверяем, не пусто ли внутри скобок (например, "[]" или "[   ]")
    char *checkEmpty = start;
    while (isspace((unsigned char)*checkEmpty)) checkEmpty++;
    if (*checkEmpty == '\0') {
        printf("Ошибка: массив не может быть пустым.\n");
        return -1;
    }

    int count = 0;     // Счётчик успешно считанных элементов
    char *ptr = start; // Указатель для прохода по строке

    // Разбираем числа, разделённые запятыми
    while (*ptr != '\0') {
        while (isspace((unsigned char)*ptr)) ptr++;

        // Отлавливаем двойные запятые (например, [1, , 2]) или запятую в самом начале
        if (*ptr == ',' || *ptr == '\0') {
            printf("Ошибка: некорректный формат элементов или лишняя запятая.\n");
            return -1;
        }

        // Преобразуем текст в число; endptr укажет на первый символ после числа
        char *endptr;
        long val = strtol(ptr, &endptr, 10);

        // Если указатель не сдвинулся, значит вместо числа встретились буквы/символы
        if (ptr == endptr) {
            printf("Ошибка: встречено нечисловое значение.\n");
            return -1;
        }
        // Проверяем, помещается ли число в стандартный 32-битный int
        if (val < -2147483648LL || val > 2147483647LL) {
            printf("Ошибка: число выходит за пределы типа int.\n");
            return -1;
        }

        // Проверяем, не превышен ли максимальный размер массива
        if (count >= maxSize) {
            printf("Ошибка: превышен максимальный размер массива (%d элементов).\n", maxSize);
            return -1;
        }

        // Сохраняем число в массив и сдвигаем указатель за него
        arr[count++] = (int)val;
        ptr = endptr;

        // Пропускаем пробелы после числа
        while (isspace((unsigned char)*ptr)) ptr++;

        // После числа должна идти либо запятая, либо конец строки
        if (*ptr == ',') {
            ptr++; // Перешагиваем через запятую
            while (isspace((unsigned char)*ptr)) ptr++;
            // Если после запятой сразу конец строки (например, [1, 2, ]) — это ошибка
            if (*ptr == '\0') {
                printf("Ошибка: лишняя запятая в конце массива.\n");
                return -1;
            }
        } else if (*ptr != '\0') {
            // Если после числа идёт не запятая и не конец строки (например, [1 2])
            printf("Ошибка: ожидалась запятая между элементами.\n");
            return -1;
        }
    }

    return count;
}

// 1. Сортировка пузырьком
void bubbleSort(int arr[], int size, char trace) {
    int step = 1;
    for (int i = 0; i < size - 1; i++) {
        int swapped = 0; // Флаг: были ли перестановки на текущем проходе
        
        // На каждом проходе самый большой элемент «всплывает» в конец
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        
        // Вывод промежуточного состояния при включённой трассировке
        if (trace == 't') {
            printf("Шаг %d: ", step++);
            printArray(arr, size);
        }
        
        // Если за весь проход не было ни одного обмена, массив уже отсортирован
        if (!swapped) break;
    }
}

// 2. Сортировка вставками
void insertionSort(int arr[], int size, char trace) {
    // Считаем, что первый элемент (индекс 0) уже отсортирован, начинаем с 1-го
    for (int i = 1; i < size; i++) {
        int key = arr[i]; // Запоминаем текущий элемент для вставки
        int j = i - 1;
        
        // Сдвигаем элементы отсортированной части вправо, пока они больше key
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        // Вставляем элемент на освободившееся место
        arr[j + 1] = key;

        if (trace == 't') {
            printf("Шаг %d: ", i);
            printArray(arr, size);
        }
    }
}

// Вспомогательная рекурсивная функция для быстрой сортировки
static void quickSortRecursive(int arr[], int low, int high, int totalSize, char trace, int *step) {
    if (low < high) {
        // Выбираем опорный элемент из середины текущего участка
        int pivot = arr[(low + high) / 2];
        int i = low;
        int j = high;

        // Разделяем массив: слева от опорного — меньшие элементы, справа — большие
        while (i <= j) {
            while (arr[i] < pivot) i++;
            while (arr[j] > pivot) j--;
            if (i <= j) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                i++;
                j--;
            }
        }

        // Выводим состояние всего массива после очередного разделения
        if (trace == 't') {
            printf("Шаг %d (опорный %d): ", (*step)++, pivot);
            printArray(arr, totalSize);
        }

        // Рекурсивно сортируем левую и правую части
        if (low < j) quickSortRecursive(arr, low, j, totalSize, trace, step);
        if (i < high) quickSortRecursive(arr, i, high, totalSize, trace, step);
    }
}

// 3. Обёртка для вызова быстрой сортировки с единым интерфейсом
void quickSort(int arr[], int size, char trace) {
    int step = 1; // Счётчик шагов для вывода при trace == 't'
    quickSortRecursive(arr, 0, size - 1, size, trace, &step);
}
