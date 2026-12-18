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
    double x, qi, min = 0, max = 0;
    int i_min = 0, i_max = 0;
    int res, rec = 0, count = 0, norm = 0, errors = 0, header = 0;
    ProcessState state;

    while ((res = read_x(f, &x)) == 1 || res == -1) {
        rec++;
        if (res == -1 || !(x >= X_MIN && x <= X_MAX)) {
            printf("Запись %d: ошибка (не число или X вне %.0f..%.0f), пропущена\n", rec, X_MIN, X_MAX);
            errors++;
            continue;
        }
        qi = calculate_q(x);
        state = check_state(qi, s->Q0, s->dQ);
        count++;
        if (state == STATE_NORM) {
            norm++;
        }
        if (count >= STAT_A && count <= STAT_B) {
            if (count == STAT_A || qi < min) {
                min = qi;
                i_min = count;
            }
            if (count == STAT_A || qi > max) {
                max = qi;
                i_max = count;
            }
        }
        if (s->out == OUT_FULL || (s->out == OUT_DEVIATIONS && state == STATE_DEVIATION)) {
            if (!header) {
                printf("\n  №  |    X    |    Q    | Состояние\n");
                printf("-----+---------+---------+-----------\n");
                header = 1;
            }
            if (state == STATE_NORM) {
                printf("%4d | %7.2f | %7.2f | Норма\n", count, x, qi);
            }
            else {
                printf("%4d | %7.2f | %7.2f | Отклонение\n", count, x, qi);
            }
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
    if (res == 0) {
        printf("\nДостигнут конец данных (EOF).\n");
    }
    else {
        printf("\nВвод завершён.\n");
    }
    printf("Итого записей: %d. Норма: %d, Отклонение: %d, ошибок: %d\n",
        rec, norm, count - norm, errors);
    if (count >= STAT_B) {
        printf("Статистика Q[%d..%d]: min = %.2f (Q[%d]), max = %.2f (Q[%d])\n",
            STAT_A, STAT_B, min, i_min, max, i_max);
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
int read_number(double* v) {
    char line[128];
    if (fgets(line, sizeof line, stdin) == NULL) {
        return -1;
    }
    if (sscanf(line, "%lf", v) == 1) {
        return 1;
    }
    return 0;
}
void change_settings(Settings* s) {
    double choice, value;
    printf("\n1 - Изменить Q0 (%.2f)\n", s->Q0);
    printf("2 - Изменить dQ (%.2f)\n", s->dQ);
    printf("3 - Сбросить Q0 и dQ\n");
    printf("4 - Вывод: все измерения\n");
    printf("5 - Вывод: только отклонения\n");
    printf("6 - Вывод: только итоги\n");
    printf("Выберите пункт: ");
    if (read_number(&choice) != 1) {
        printf("Ошибка, нужно число.\n");
        return;
    }
    if (choice == 1 || choice == 2) {
        printf("Новое значение: ");
        if (read_number(&value) != 1 || value <= 0) {
            printf("Ошибка, нужно положительное число. Ничего не изменено.\n");
            return;
        }
        if (choice == 1) {
            s->Q0 = value;
        }
        else {
            s->dQ = value;
        }
    }
    else if (choice == 3) {
        s->Q0 = Q0_DEFAULT;
        s->dQ = DQ_DEFAULT;
    }
    else if (choice == 4) {
        s->out = OUT_FULL;
    }
    else if (choice == 5) {
        s->out = OUT_DEVIATIONS;
    }
    else if (choice == 6) {
        s->out = OUT_TOTALS;
    }
    else {
        printf("Нет такого пункта.\n");
        return;
    }
    printf("Готово.\n");
}