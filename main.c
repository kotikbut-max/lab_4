#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "array_utils.h"

// Безопасное чтение целого числа из строки
int readInt(const char *prompt, int *outValue) {
    char buffer[64];
    printf("%s", prompt);
    if (!fgets(buffer, sizeof(buffer), stdin)) {
        return 0;
    }
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }

    char *ptr = buffer;
    while (isspace((unsigned char)*ptr)) ptr++;
    if (*ptr == '\0') return 0;

    char *endptr;
    long val = strtol(ptr, &endptr, 10);
    if (ptr == endptr) return 0;

    while (isspace((unsigned char)*endptr)) endptr++;
    if (*endptr != '\0') return 0;

    if (val < -2147483648LL || val > 2147483647LL) return 0;

    *outValue = (int)val;
    return 1;
}

// Функция Аккермана с пошаговой трассировкой
unsigned long long ackermann(unsigned int m, unsigned int n, char trace, int depth) {
    if (trace == 't') {
        printf("%*sA(%u, %u)\n", depth * 2, "", m, n);
    }
    if (m == 0) {
        return n + 1;
    }
    if (n == 0) {
        return ackermann(m - 1, 1, trace, depth + 1);
    }
    unsigned long long inner = ackermann(m, n - 1, trace, depth + 1);
    return ackermann(m - 1, (unsigned int)inner, trace, depth + 1);
}

void runAckermann(char trace) {
    int m, n;
    printf("\n--- Функция Аккермана (режим вывода: '%c') ---\n", trace);

    if (!readInt("Введите неотрицательное целое число m: ", &m) || m < 0) {
        printf("Ошибка: m должно быть целым неотрицательным числом.\n");
        return;
    }
    if (!readInt("Введите неотрицательное целое число n: ", &n) || n < 0) {
        printf("Ошибка: n должно быть целым неотрицательным числом.\n");
        return;
    }

    // Защита от переполнения стека вызовов
    if (m > 4 || (m == 4 && n > 0) || (m == 3 && n > 10)) {
        printf("Ошибка: значения слишком велики и вызовут переполнение стека.\n");
        return;
    }

    unsigned long long result = ackermann((unsigned int)m, (unsigned int)n, trace, 0);
    printf("Результат A(%d, %d) = %llu\n", m, n, result);
}

void runSort(int sortType, char trace) {
    const char *names[] = {"", "Сортировка пузырьком", "Сортировка вставками", "Быстрая сортировка"};
    printf("\n--- %s (режим вывода: '%c') ---\n", names[sortType], trace);

    int arr[MAX_ARRAY_SIZE];
    int size = inputArray(arr, MAX_ARRAY_SIZE);
    if (size <= 0) {
        return;
    }

    printf("Исходный массив: ");
    printArray(arr, size);

    switch (sortType) {
        case 1: bubbleSort(arr, size, trace); break;
        case 2: insertionSort(arr, size, trace); break;
        case 3: quickSort(arr, size, trace); break;
    }

    printf("Отсортированный массив: ");
    printArray(arr, size);
}

int main() {
    int choice;

    while (1) {
        printf("\n====================================================\n");
        printf("Студент: Фамилия Имя\n");
        printf("Группа: Группа\n");
        printf("Лабораторная работа № 4\n");
        printf("====================================================\n");
        printf("1. Функция Аккермана (без вывода этапов - 'f')\n");
        printf("2. Функция Аккермана (с выводом этапов - 't')\n");
        printf("3. Сортировка пузырьком (без вывода этапов - 'f')\n");
        printf("4. Сортировка пузырьком (с выводом этапов - 't')\n");
        printf("5. Сортировка вставками (без вывода этапов - 'f')\n");
        printf("6. Сортировка вставками (с выводом этапов - 't')\n");
        printf("7. Быстрая сортировка (без вывода этапов - 'f')\n");
        printf("8. Быстрая сортировка (с выводом этапов - 't')\n");
        printf("0. Выход из программы\n");
        printf("----------------------------------------------------\n");

        if (!readInt("Выберите пункт меню: ", &choice)) {
            printf("Ошибка: введите целое число от 0 до 8.\n");
            continue;
        }

        switch (choice) {
            case 1: runAckermann('f'); break;
            case 2: runAckermann('t'); break;
            case 3: runSort(1, 'f'); break;
            case 4: runSort(1, 't'); break;
            case 5: runSort(2, 'f'); break;
            case 6: runSort(2, 't'); break;
            case 7: runSort(3, 'f'); break;
            case 8: runSort(3, 't'); break;
            case 0:
                printf("Завершение работы программы.\n");
                return 0;
            default:
                printf("Ошибка: пункта с таким номером нет в меню.\n");
        }
    }
}
