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

void save_balance(double balance) {
    FILE *file = fopen(MONEY_FILE, "w");
    if (!file) {
        printf(RED "Error: Could not open %s for writing.\n" RESET, MONEY_FILE);
        return;
    }
    fprintf(file, "%.2f\n", balance);
    fclose(file);
}

void manage_money(void) {
    double balance = load_balance();
    double amount;
    printf("\nCurrent balance: $%.2f\n", balance);
    printf("Enter amount to add/withdraw (negative to withdraw): ");
    if (scanf("%lf", &amount) != 1) {
        while (getchar() != '\n');
        printf(RED "Invalid input.\n" RESET);
        return;
    }
    if (balance + amount < 0) {
        printf(RED "Error: Cannot withdraw more than your current balance.\n" RESET);
        return;
    }
    balance += amount;
    save_balance(balance);
    printf(GREEN "Updated balance: $%.2f\n" RESET, balance);
}