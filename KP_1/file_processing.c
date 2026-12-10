#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "calculations.h"
#include "file_processing.h"

int read_x(FILE* f, double* x) {
    char word[64];
    char* end;
    if (fscanf(f, "%63s", word) != 1) {
        return 0;
    }
    if (strcmp(word, "q") == 0) {
        return 2;
    }
    *x = strtod(word, &end);
    if (end == word || *end != '\0') {
        return -1;
    }
    return 1;
}

int process_data(FILE* f, const Settings* s) {
    double q[N];
    double x, qi, min, max;
    int i_min, i_max, res, state;
    int rec = 0, count = 0, norm = 0, errors = 0, header = 0;

    while ((res = read_x(f, &x)) == 1 || res == -1) {
        rec++;
        if (res == -1 || !(x >= X_MIN && x <= X_MAX)) {
            printf("Запись %d: ошибка (не число или X вне %.0f..%.0f), пропущена\n", rec, X_MIN, X_MAX);
            errors++;
            continue;
        }
        qi = calculate_q(x);
        state = check_state(qi, s->Q0, s->dQ);
        if (count < N) {
            q[count] = qi;
        }
        count++;
        norm += state;

        if (s->out == OUT_FULL || (s->out == OUT_DEVIATIONS && state == 0)) {
            if (!header) {
                printf("\n  №  |    X    |    Q    | Состояние\n");
                printf("-----+---------+---------+-----------\n");
                header = 1;
            }
            printf("%4d | %7.2f | %7.2f | %s\n", count, x, qi, state ? "Норма" : "Отклонение");
        }
    }

    if (ferror(f)) {
        printf("Ошибка чтения данных.\n");
        return -1;
    }
    if (rec == 0) {
        printf("Нет данных: ни одной записи (пустой файл или пустой ввод).\n");
        return -1;
    }
    printf(res == 0 ? "\nДостигнут конец данных (EOF).\n" : "\nВвод завершён.\n");
    if (count > N) {
        printf("Измерений больше %d: для статистики сохранены первые %d.\n", N, N);
    }
    printf("Итого записей: %d. Норма: %d, Отклонение: %d, ошибок: %d\n",
        rec, norm, count - norm, errors);
    if (count >= STAT_B) {
        find_min_max(q, STAT_A - 1, STAT_B - 1, &min, &max, &i_min, &i_max);
        printf("Статистика Q[%d..%d]: min = %.2f (Q[%d]), max = %.2f (Q[%d])\n",
            STAT_A, STAT_B, min, i_min + 1, max, i_max + 1);
    }
    return 0;
}

int run_file(const char* name, const Settings* s) {
    int result;
    FILE* f = fopen(name, "r");
    if (f == NULL) {
        printf("Не удалось открыть файл \"%s\"\n", name);
        return -1;
    }
    printf("\nЧтение файла %s\n", name);
    result = process_data(f, s);
    fclose(f);
    return result;
}
