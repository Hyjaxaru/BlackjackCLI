#ifndef CARD_DECK_H
#define CARD_DECK_H

#include <vector>

using namespace std;

class PlayingCardDeck {
public:
	PlayingCardDeck()
	{ 
		_initDeck();
		_shuffleDeck();
	}

	// the actual deck of cards
	vector<int> deck;

	// take a card from the top (or bottom) of the deck
	int draw();

private:
	// initialise the deck by filling it with all the needed cards
	void _initDeck();

	// shuffle the deck. thats all this does
	void _shuffleDeck();
};


#endif // !CARD_DECK_H

