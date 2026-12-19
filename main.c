// entry point for blackjack game.
// seeds the RNG and runs the main menu
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "colors.h"
#include "money.h"
#include "game.h"

// purpose: initalizes the RNG and prompts the user to join table, view balance
// manage money, or exit. takes no parameters and returns 0 
int main(void) {
    srand((unsigned int)time(NULL));
    int choice = 0;

    while (true) {
        printf("\n=========================\n");
        printf("     C BLACKJACK MENU    \n");
        printf("=========================\n");
        printf("1. Join Table\n");
        printf("2. View Money\n");
        printf("3. Add or Withdraw Money\n");
        printf("4. Exit\n");
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf(RED "Invalid input. Please enter 1-4.\n" RESET);
            continue;
        }

        switch (choice) {
            case 1:
                join_table();
                break;
            case 2:
                printf("\nCurrent Money: " GREEN "$%.2f\n" RESET, load_balance());
                break;
            case 3:
                manage_money();
                break;
            case 4:
                printf("Thanks for playing!\n");
                return 0;
            default:
                printf(RED "Please choose a valid option.\n" RESET);
        }
    }
}
