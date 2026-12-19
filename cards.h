// declares the Card and Shoe data structures along with all
// functions for dynamic shoe allocation, shuffling, drawing,
// discarding, freeing memory, hand calculation, and card display.
#ifndef CARDS_H
#define CARDS_H

#include <stdbool.h>

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card *cards;
    int count;     
    int capacity;
    Card *discard; 
    int discard_count; 
} Shoe;

void init_shoe(Shoe *shoe, int num_decks);
void free_shoe(Shoe *shoe);
void shuffle_shoe(Shoe *shoe);
Card draw_card(Shoe *shoe);
void return_discards(Shoe *shoe);

void print_card(Card c);
int calculate_hand(Card *hand, int count, bool *is_soft);
void print_hand(const char *label, Card *hand, int count, bool hide_first);


#endif
