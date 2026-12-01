#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#define N 70

double read_x(void);
double calculate_q(double x);
int check_state(double q);
void find_min_max(const double q[], int a, int b, double* min, double* max, int* i_min, int* i_max);
int main() {
    double q[N];
    double x;
    double min, max;
    int i_min, i_max;
    int status;
    int i;
    setlocale(LC_ALL, "Russian");
    printf("Программа мониторинга расхода сырья в реакторе.\n");
    printf("Вычисляет показатель Q(X) и определяет состояние процесса.\n");
    printf("Допустимый диапазон Q: [39.00; 61.00]\n\n");
    for (i = 0; i < N; i++) {
        printf("Измерение %d из %d\n", i + 1, N);
        x = read_x();
        q[i] = calculate_q(x);
        printf("Q(%.4lf) = %.4lf\n", x, q[i]);
        status = check_state(q[i]);
        if (status == 1) {
            printf("Состояние: Норма\n\n");
        }
        else {
            printf("Состояние: Отклонение\n\n");
        }
    }
    find_min_max(q, 15, 32, &min, &max, &i_min, &i_max);
    return 0;
}
double read_x(void) {
    double x;
    int c;
    printf("Введите X: ");
    while (scanf("%lf", &x) != 1) {
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Ошибка, нужно число. Введите X: ");
    }
    return x;
}
double calculate_q(double x) {
    if (x < 28) {
        return (x - 28) * (x - 28) / 3 + 10;
    }
    else if (x <= 45) {
        return 3 * (x - 36.5) + 50;
    }
    else {
        return 2 * sqrt(x - 45 + 1) + 60;
    }
}
int check_state(double q) {
    double Q0 = 50.00;
    double dQ = 11.0;
    if (fabs(q - Q0) > dQ) {
        return 0;
    }
    else {
        return 1;
    }
}
void find_min_max(const double q[], int a, int b, double* min, double* max, int* i_min, int* i_max) {
    *min = q[a];
    *max = q[a];
    *i_min = a;
    *i_max = a;
    (void)b;
}
