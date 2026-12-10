#include <math.h>
#include "calculations.h"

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

int check_state(double q, double Q0, double dQ) {
    if (fabs(q - Q0) > dQ) {
        return 0;
    }
    else {
        return 1;
    }
}

void find_min_max(const double q[], int a, int b, double* min, double* max, int* i_min, int* i_max) {
    int i;
    *min = q[a];
    *max = q[a];
    *i_min = a;
    *i_max = a;
    for (i = a + 1; i <= b; i++) {
        if (q[i] < *min) {
            *min = q[i];
            *i_min = i;
        }
        if (q[i] > *max) {
            *max = q[i];
            *i_max = i;
        }
    }
}
