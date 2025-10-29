#include "PlayerHand.h"

#include "CardDeck.h"

#include <iostream>

using namespace std;

void PlayerHand::drawFromDeck(PlayingCardDeck &deck)
{
	hand.push_back(deck.draw());
}

int PlayerHand::getHandValue()
{
	int handValue = 0;
	for (int i = 0; i < hand.size(); i++)
	{
		handValue += hand[i];
	}
	return handValue;
}

void PlayerHand::outputHand()
{
	cout << name << " has " << getHandValue() << endl;
}
