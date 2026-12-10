#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define N 70            
#define X_MIN 10.0       
#define X_MAX 60.0
#define Q0_DEFAULT 50.0  
#define DQ_DEFAULT 11.0  
#define STAT_A 16        
#define STAT_B 33

double calculate_q(double x);
int check_state(double q, double Q0, double dQ);
void find_min_max(const double q[], int a, int b, double* min, double* max, int* i_min, int* i_max);

#endif
