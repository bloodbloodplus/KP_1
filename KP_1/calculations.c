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
ProcessState check_state(double q, double Q0, double dQ) {
    if (fabs(q - Q0) > dQ) {
        return STATE_DEVIATION;
    }
    else {
        return STATE_NORM;
    }
}
