#include <stdio.h>
#include "money.h"
#include "colors.h"

double load_balance(void) {
    FILE *file = fopen(MONEY_FILE, "r");
    if (!file) {
        return 0.0;
    }
    double balance = 0.0;
    if (fscanf(file, "%lf", &balance) != 1) {
        balance = 0.0;
    }
    fclose(file);
    return balance;
}