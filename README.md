# C Blackjack (COS 135 Final Project)

## Description
A terminal-based Blackjack game written in C with persistent balance tracking (`money.txt`), configurable multi-deck shoes (1–3 decks), insurance bets, splitting pairs, doubling down, natural 3:2 Blackjack payouts, and dealer Soft 17 rules.

When cards are dealt during a round, they are dynamically removed from the active shoe so they cannot be drawn again in that round, stored in a discard pile, returned to the shoe after the round finishes, and freed cleanly to prevent memory leaks.

## How to Run
Compile and link all source files using the included `Makefile`, then run the executable:

```bash
make
./blackjack
