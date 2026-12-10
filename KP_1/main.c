#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include "calculations.h"
#include "file_processing.h"

int read_number(double* v);
void change_settings(Settings* s);

int main() {
    Settings s = { Q0_DEFAULT, DQ_DEFAULT, OUT_FULL };
    char name[260];
    double choice;
    int c;

    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C"); 

    printf("Программа мониторинга расхода сырья в реакторе.\n");
    printf("Вычисляет показатель Q(X) и определяет состояние процесса.\n");

    while (1) {
        printf("\n1 - Обработать файл %s\n", DATA_FILE);
        printf("2 - Обработать другой файл\n");
        printf("3 - Ввести X с клавиатуры\n");
        printf("4 - Настройки и режим вывода\n");
        printf("0 - Выход\n");
        printf("[Норма: %.2f..%.2f, вывод: %s]\n", s.Q0 - s.dQ, s.Q0 + s.dQ,
            s.out == OUT_FULL ? "все" : s.out == OUT_DEVIATIONS ? "отклонения" : "итоги");
        printf("Выберите пункт: ");

        if (read_number(&choice) != 1) {
            if (feof(stdin)) {
                return 0;
            }
            printf("Ошибка, нужно число.\n");
            continue;
        }

        if (choice == 1) {
            run_file(DATA_FILE, &s);
        }
        else if (choice == 2) {
            printf("Имя файла: ");
            if (fgets(name, sizeof name, stdin) != NULL) {
                name[strcspn(name, "\r\n")] = '\0';
                run_file(name, &s);
            }
        }
        else if (choice == 3) {
            printf("Введите X через пробел или Enter, в конце - q\n");
            process_data(stdin, &s);
            while ((c = getchar()) != '\n' && c != EOF);
            clearerr(stdin);
        }
        else if (choice == 4) {
            change_settings(&s);
        }
        else if (choice == 0) {
            return 0;
        }
        else {
            printf("Нет такого пункта.\n");
        }
    }
}

int read_number(double* v) {
    int c;
    int r = scanf("%lf", v);
    while ((c = getchar()) != '\n' && c != EOF);
    return r;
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
    else if (choice >= 4 && choice <= 6) {
        s->out = (int)choice - 3;
    }
    else {
        printf("Нет такого пункта.\n");
        return;
    }
    printf("Готово.\n");
}
