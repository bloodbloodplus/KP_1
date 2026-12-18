#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H
#include <stdio.h>
#define DATA_FILE "data.txt"
#define MAX_PATH_LEN 260  

typedef enum {
    OUT_FULL = 1,       
    OUT_DEVIATIONS = 2, 
    OUT_TOTALS = 3       
} OutputMode;
typedef struct {
    double Q0;
    double dQ;
    OutputMode out;
} Settings;
int read_x(FILE* f, double* x);
int process_data(FILE* f, const Settings* s);
int run_file(const char* name, const Settings* s);
int read_number(double* v);
void change_settings(Settings* s);
#endif