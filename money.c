// implements file functions to read and write the player's balance to money.txt and handle deposits/withdrawals
#include <stdio.h>
#include "money.h"
#include "colors.h"

// purpose: reads the player's saved balance from money.txt 
// defaults money to 0.0 if the file does not exist or cannot be opened
// takes nothing as a parameter and returns a double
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

// purpose: writes the updated balance to money.txt
// takes balance as a parameter and returns nothing
void save_balance(double balance) {
    FILE *file = fopen(MONEY_FILE, "w");
    if (!file) {
        printf(RED "Error: Could not open %s for writing.\n" RESET, MONEY_FILE);
        return;
    }
    fprintf(file, "%.2f\n", balance);
    fclose(file);
}

// purpose: displays the current balance, prompts the user for a deposit or withdrawal amount
// validates input, and saves the new balance
// takes in nothing as a parameter and returns nothing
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
