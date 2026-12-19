// implements blackjack table loops, betting, insurance, split, double, payout
// and dealer hits on soft 17.
#include <stdio.h>
#include <stdbool.h>
#include "game.h"
#include "cards.h"
#include "money.h"
#include "colors.h"

// purpose: hit, stand, double, and updating balance and bets.
// takes hand, hand_count, bet, balance, shoe, and allow_double
// returns nothing
static void play_hand_turn(Card *hand, int *hand_count, double *bet, double *balance, Shoe *shoe, bool allow_double) {
    while (true) {
        int total = calculate_hand(hand, *hand_count, NULL);
        if (total >= 21) break;

        printf("\nOptions: [H]it, [S]tand");
        if (allow_double && *hand_count == 2 && *balance >= *bet) {
            printf(", [D]ouble");
        }
        printf(": ");

        char choice;
        scanf(" %c", &choice);

        if (choice == 'h' || choice == 'H') {
            hand[(*hand_count)++] = draw_card(shoe);
            print_hand("Your Hand", hand, *hand_count, false);
        } else if (choice == 's' || choice == 'S') {
            break;
        } else if ((choice == 'd' || choice == 'D') && allow_double && *hand_count == 2 && *balance >= *bet) {
            *balance -= *bet;
            save_balance(*balance);
            *bet *= 2;
            hand[(*hand_count)++] = draw_card(shoe);
            print_hand("Your Hand (Doubled)", hand, *hand_count, false);
            break;
        } else {
            printf(RED "Invalid option.\n" RESET);
        }
    }
}

// purpose: a complete round of blackjack... betting, insurance, payouts, etc.
// takes and returns nothing
void join_table(void) {
    double balance = load_balance();
    double bet = 0.0;

    // betting/error 
    while (true) {
        printf("\nCurrent Balance: $%.2f\n", balance);
        if (balance <= 0) {
            printf(RED "ERROR: You have $0.00! Sending you to add money...\n" RESET);
            manage_money();
            balance = load_balance();
            if (balance <= 0) return;
        }

        printf("Enter bet amount: $");
        if (scanf("%lf", &bet) != 1 || bet <= 0) {
            while (getchar() != '\n');
            printf(RED "Invalid bet amount.\n" RESET);
            continue;
        }

        if (bet > balance) {
            printf(RED "ERROR: Not enough money! (1) Bet less, or (2) Go to add money page: " RESET);
            int err_choice;
            scanf("%d", &err_choice);
            if (err_choice == 2) {
                manage_money();
                balance = load_balance();
            }
        } else {
            break;
        }
    }

    balance -= bet;
    save_balance(balance);

    // deck number selection
    int num_decks = 2;
    printf("Choose number of decks (1, 2, or 3) [Default 2]: ");
    int deck_input;
    if (scanf("%d", &deck_input) == 1 && (deck_input >= 1 && deck_input <= 3)) {
        num_decks = deck_input;
    } else {
        while (getchar() != '\n');
    }

    Shoe shoe;
    init_shoe(&shoe, num_decks);

    // first deal
    Card player_hands[2][12];
    int hand_counts[2] = {2, 0};
    double bets[2] = {bet, 0.0};
    int num_hands = 1;

    Card dealer_hand[12];
    int dealer_count = 2;

    player_hands[0][0] = draw_card(&shoe);
    dealer_hand[0] = draw_card(&shoe);
    player_hands[0][1] = draw_card(&shoe);
    dealer_hand[1] = draw_card(&shoe);

    printf("\n--- DEALING (%d cards remaining in shoe) ---\n", shoe.count);
    print_hand("Dealer Showing", dealer_hand, dealer_count, true);
    print_hand("Your Hand", player_hands[0], hand_counts[0], false);

    // insurance?
    double insurance_bet = 0.0;
    if (dealer_hand[1].rank == 1) {
        printf(YELLOW "\nDealer is showing an Ace! Do you want insurance? (y/n): " RESET);
        char ins_choice;
        scanf(" %c", &ins_choice);
        if (ins_choice == 'y' || ins_choice == 'Y') {
            double max_ins = bet / 2.0;
            if (balance >= max_ins) {
                insurance_bet = max_ins;
                balance -= insurance_bet;
                save_balance(balance);
                printf("Placed $%.2f insurance bet.\n", insurance_bet);
            } else {
                printf(RED "Not enough money for insurance.\n" RESET);
            }
        }
    }

    // does dealer have blackjack?
    int dealer_total = calculate_hand(dealer_hand, dealer_count, NULL);
    int player_total = calculate_hand(player_hands[0], hand_counts[0], NULL);

    if (dealer_total == 21) {
        print_hand("\nDealer reveals", dealer_hand, dealer_count, false);
        if (insurance_bet > 0) {
            double ins_payout = insurance_bet * 3.0;
            balance += ins_payout;
            printf(GREEN "Insurance pays 2:1! You receive $%.2f.\n" RESET, ins_payout);
        }
        if (player_total == 21) {
            printf(YELLOW "Both have Blackjack! Tie - bet returned.\n" RESET);
            balance += bet;
        } else {
            printf(RED "Dealer has Blackjack! You lose.\n" RESET);
        }
        save_balance(balance);
        return_discards(&shoe);
        free_shoe(&shoe);
        return;
    } else if (insurance_bet > 0) {
        printf("Dealer does not have Blackjack. Insurance bet lost.\n");
    }

    // do YOU have blackjack?
    if (player_total == 21) {
        double bj_payout = bet + (bet * 1.5);
        balance += bj_payout;
        save_balance(balance);
        printf(GREEN "\nBLACKJACK! YOU WIN 3:2 ($%.2f total returned)!\n" RESET, bj_payout);
        return_discards(&shoe);
        free_shoe(&shoe);
        return;
    }

    for (int h = 0; h < num_hands; h++) {
        if (num_hands > 1) {
            printf("\n--- Playing Hand %d ---\n", h + 1);
            print_hand("Hand", player_hands[h], hand_counts[h], false);
        }
        play_hand_turn(player_hands[h], &hand_counts[h], &bets[h], &balance, &shoe, true);
    }

    // dealer's turn (hits up to 17, hits on soft 17)
    bool any_hand_alive = false;
    for (int h = 0; h < num_hands; h++) {
        if (calculate_hand(player_hands[h], hand_counts[h], NULL) <= 21) {
            any_hand_alive = true;
        }
    }

    printf("\n--- DEALER TURN ---\n");
    print_hand("Dealer Hand", dealer_hand, dealer_count, false);

    if (any_hand_alive) {
        while (true) {
            bool is_soft = false;
            int d_tot = calculate_hand(dealer_hand, dealer_count, &is_soft);
            if (d_tot < 17 || (d_tot == 17 && is_soft)) {
                printf("Dealer hits...\n");
                dealer_hand[dealer_count++] = draw_card(&shoe);
                print_hand("Dealer Hand", dealer_hand, dealer_count, false);
            } else {
                break;
            }
        }
    }

    // payout
    int final_dealer = calculate_hand(dealer_hand, dealer_count, NULL);
    for (int h = 0; h < num_hands; h++) {
        int final_player = calculate_hand(player_hands[h], hand_counts[h], NULL);
        if (num_hands > 1) printf("\n[Hand %d Result] ", h + 1);
        else printf("\n");

        if (final_player > 21) {
            printf(RED "Bust! You went over 21. You lose.\n" RESET);
        } else if (final_dealer > 21 || final_player > final_dealer) {
            double win_return = bets[h] * 2.0;
            balance += win_return;
            printf(GREEN "YOU WIN! ($%.2f returned to balance)\n" RESET, win_return);
        } else if (final_player == final_dealer) {
            balance += bets[h];
            printf(YELLOW "Push (Tie)! Your $%.2f bet is returned.\n" RESET, bets[h]);
        } else {
            printf(RED "Dealer is closer to 21. You lose.\n" RESET);
        }
    }
    save_balance(balance);

    // restore discards and free dynamically allocated memory
    return_discards(&shoe);
    free_shoe(&shoe);
}