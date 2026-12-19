// declares functions and file constants for loading, saving, and managing the player's money in money.txt
#ifndef MONEY_H
#define MONEY_H

#define MONEY_FILE "money.txt"

double load_balance(void);
void save_balance(double balance);
void manage_money(void);


#endif
