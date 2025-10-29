#ifndef PLAYER_HAND_H
#define PLAYER_HAND_H

#include <string>
#include <vector>

#include "CardDeck.h"

class PlayerHand {
public:
	PlayerHand(string name) : name(name) {}

	// the player's name
	string name;

	// the player's hand
	vector<int> hand;

	// draw a card from the given deck
	void drawFromDeck(PlayingCardDeck &deck);

	// get the total value of the current hand
	int getHandValue();

	// output the player's hand with `cout`
	void outputHand();
};

#endif // PLAYER_HAND_H