#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include "calculations.h"
#include "file_processing.h"

int main() {
    Settings s = { Q0_DEFAULT, DQ_DEFAULT, OUT_FULL };
    char name[MAX_PATH_LEN];
    double choice;
    int r, c;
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
        r = read_number(&choice);
        if (r == -1) {
            return 0;
        }
        if (r != 1) {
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
