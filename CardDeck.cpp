#include "CardDeck.h"

#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

int PlayingCardDeck::draw()
{
	// grab the card at the bottom of the deck
	// since pop_back() does not return the item it pops
	int card = deck.back();
	deck.pop_back();
	return card;
}

void PlayingCardDeck::_initDeck()
{
	// fill the deck with one of every card
	for (int suit = 0; suit <= 3; suit++)
	{
		// face cards have a value of 10, but they are still unique
		// so we loop up to 13 to account for them
		for (int rank = 1; rank <= 13; rank++)
		{
			// account for the unique face card
			int card = min(rank, 10);

			// add to the deck
			deck.push_back(card);
		}
	}
}

void PlayingCardDeck::_shuffleDeck()
{
	srand(static_cast<unsigned int>(time(0)));
	random_shuffle(begin(deck), end(deck));
}
