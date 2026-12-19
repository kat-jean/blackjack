// implements dynamic memory management for the blackjack shoe, shuffling, hand total/Ace logic, and colored terminal printing.
#include <stdio.h>
#include <stdlib.h>
#include "cards.h"
#include "colors.h"

// purpose: randomly shuffles the active cards remaining in the shoe
// takes shoe as a parameter and returns nothing
void shuffle_shoe(Shoe *shoe) {
    for (int i = shoe->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = shoe->cards[i];
        shoe->cards[i] = shoe->cards[j];
        shoe->cards[j] = temp;
    }
}

// purpose: dynamically allocates memory for the active shoe and discard arrays 
// populates them with standard 52-card decks, and shuffles the shoe
// takes shoe and num_decks as parameters and returns nothing
void init_shoe(Shoe *shoe, int num_decks) {
    shoe->capacity = num_decks * 52;
    shoe->count = 0;
    shoe->discard_count = 0;

    shoe->cards = (Card *)malloc((size_t)shoe->capacity * sizeof(Card));
    shoe->discard = (Card *)malloc((size_t)shoe->capacity * sizeof(Card));

    if (!shoe->cards || !shoe->discard) {
        fprintf(stderr, RED "Error: Memory allocation failed for shoe.\n" RESET);
        free(shoe->cards);
        free(shoe->discard);
        exit(EXIT_FAILURE);
    }

    for (int d = 0; d < num_decks; d++) {
        for (int s = 0; s < 4; s++) {
            for (int r = 1; r <= 13; r++) {
                shoe->cards[shoe->count].rank = r;
                shoe->cards[shoe->count].suit = s;
                shoe->count++;
            }
        }
    }
    shuffle_shoe(shoe);
}

// purpose: frees all dynamically allocated memory inside the Shoe struct
// takes shoe as a parameter and returns nothing
void free_shoe(Shoe *shoe) {
    if (shoe->cards) {
        free(shoe->cards);
        shoe->cards = NULL;
    }
    if (shoe->discard) {
        free(shoe->discard);
        shoe->discard = NULL;
    }
    shoe->count = 0;
    shoe->discard_count = 0;
    shoe->capacity = 0;
}

// purpose: removes the top card from the active shoe by shifting remaining
// elements down, and stores the pulled card in the discard pile until the round ends
// takes shoe as a parameter and returns the drawn card struct
Card draw_card(Shoe *shoe) {
    if (shoe->count == 0) {
        return_discards(shoe);
    }

    Card pulled = *(shoe->cards);

    
    Card *end = shoe->cards + (shoe->count - 1);
    for (Card *p = shoe->cards; p < end; p++) {
        *p = *(p + 1);
    }
    shoe->count--;

    shoe->discard[shoe->discard_count++] = pulled;
    return pulled;
}

// purpose: moves all pulled cards from the discard pile back into the active shoe
// takes shoe as a parameter and returns nothing
void return_discards(Shoe *shoe) {
    Card *end = shoe->discard + shoe->discard_count;
    for (Card *p = shoe->discard; p < end; p++) {
        shoe->cards[shoe->count++] = *p;
    }
    shoe->discard_count = 0;
    shuffle_shoe(shoe);
}

// purpose: prints a single card with ANSI color formatting
// takes c (the card struct) and returns nothing
void print_card(Card c) {
    const char *ranks[] = {"", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    const char *suits[] = {"H", "D", "C", "S"};

    if (c.suit == 0 || c.suit == 1) {
        printf(RED "[%s%s]" RESET " ", ranks[c.rank], suits[c.suit]);
    } else {
        printf(BLUE "[%s%s]" RESET " ", ranks[c.rank], suits[c.suit]);
    }
}

// traverses a hand using pointer incrementation to compute the "best" Blackjack total
// (automatically downgrading Aces from 11 to 1 if the hand would bust)
// takes hand, count, and is_soft as parameters
// returns the total of the cards as an int
int calculate_hand(Card *hand, int count, bool *is_soft) {
    int total = 0;
    int aces = 0;

    Card *end = hand + count;
    for (Card *p = hand; p < end; p++) {
        if (p->rank == 1) {
            aces++;
            total += 11;
        } else if (p->rank >= 10) {
            total += 10;
        } else {
            total += p->rank;
        }
    }

    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }

    if (is_soft) {
        *is_soft = (aces > 0);
    }
    return total;
}

// purpose: displays all cards in a hand along with the total when all cards are visible
// takes label, hand, count, and hide_first, while returning nothing
void print_hand(const char *label, Card *hand, int count, bool hide_first) {
    printf("%s: ", label);
    for (int i = 0; i < count; i++) {
        if (i == 0 && hide_first) {
            printf("[??] ");
        } else {
            print_card(hand[i]);
        }
    }
    if (!hide_first) {
        printf("(Total: %d)", calculate_hand(hand, count, NULL));
    }
    printf("\n");
}
