#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H

#include <stdio.h>

#define DATA_FILE "data.txt"

#define OUT_FULL 1        
#define OUT_DEVIATIONS 2  
#define OUT_TOTALS 3     

typedef struct {
    double Q0;
    double dQ;
    int out;
} Settings;

int read_x(FILE* f, double* x);
int process_data(FILE* f, const Settings* s);
int run_file(const char* name, const Settings* s);

#endif
