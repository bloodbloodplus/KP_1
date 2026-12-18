#ifndef CALCULATIONS_H
#define CALCULATIONS_H
#define X_MIN 10.0      
#define X_MAX 60.0
#define Q0_DEFAULT 50.0  
#define DQ_DEFAULT 11.0  
#define STAT_A 16       
#define STAT_B 33

typedef enum {
    STATE_DEVIATION,  
    STATE_NORM        
} ProcessState;
double calculate_q(double x);
ProcessState check_state(double q, double Q0, double dQ);

#endif
