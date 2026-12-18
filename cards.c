#include <stdio.h>
#include <stdlib.h>
#include "cards.h"
#include "colors.h"


void shuffle_shoe(Shoe *shoe) {
    for (int i = shoe->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = shoe->cards[i];
        shoe->cards[i] = shoe->cards[j];
        shoe->cards[j] = temp;
    }
}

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

void return_discards(Shoe *shoe) {
    Card *end = shoe->discard + shoe->discard_count;
    for (Card *p = shoe->discard; p < end; p++) {
        shoe->cards[shoe->count++] = *p;
    }
    shoe->discard_count = 0;
    shuffle_shoe(shoe);
}
