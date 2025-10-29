#include <iostream>
#include <string>

#include "CardDeck.h"
#include "PlayerHand.h"

using namespace std;

// --- Helpers --- //

void drawInitialCards(PlayingCardDeck &deck, PlayerHand& playerHand, PlayerHand& dealerHand)
{
    // player
    playerHand.drawFromDeck(deck);
    playerHand.drawFromDeck(deck);

    // dealer
    dealerHand.drawFromDeck(deck);
    dealerHand.drawFromDeck(deck);
}

void winMessage(PlayerHand player)
{
    int handValue = player.getHandValue();
    bool isBlackjack = handValue == 21;
    cout << player.name << " wins" << ((isBlackjack) ? " with Blackjack" : "") << "!" << endl;
}

void drawMessage()
{
    cout << "It's a draw!" << endl;
}

bool isActionSelectionValid(char action)
{
    return (action == 's' || action == 'S' || action == 'h' || action == 'H');
}

bool checkForWin(PlayerHand current, PlayerHand other)
{
    int handValue = current.getHandValue();

    // check if the player is bust
    if (handValue > 21)
    {
        cout << current.name << " is bust with " << handValue << endl;
        winMessage(other);
        return true;
    }

    // check for blackjack
    if (handValue == 21)
    {
        winMessage(current);
        return true;
    }

    // nothing happened
    return false;
}

// --- Main --- //

int main()
{
    // create the deck
    PlayingCardDeck deck;

    // create the dealer, and player's hands
    PlayerHand player("Player");
    PlayerHand dealer("Dealer");

    // create state checks
    bool isPlayerTurn = true;

    // draw initial cards for both players
    drawInitialCards(deck, player, dealer);

    // check for blackjack initially
    bool playerHasBlackjack = player.getHandValue() == 21;
    bool dealerHasBlackjack = dealer.getHandValue() == 21;
    if (playerHasBlackjack && dealerHasBlackjack)
    {
        drawMessage();
        return 0;
    }
    else if (playerHasBlackjack)
    {
        winMessage(player);
        return 0;
    }
    else if (dealerHasBlackjack)
    {
        winMessage(dealer);
        return 0;
    }

    dealer.outputHand();

    // allow the player to choose their move
    while (isPlayerTurn)
    {
        player.outputHand();
        string playerChoice;
        while (!isActionSelectionValid(playerChoice[0]))
        {
            cout << "Would you like to hit or stand? (h/s): ";
            cin >> playerChoice;
        }

        // if the player chooses to hit, we hit
        if (playerChoice[0] == 'h' || playerChoice[0] == 'H')
        {
            
            player.drawFromDeck(deck);
            if (checkForWin(player, dealer))
                return 0      ;
            continue;
        }
        // if the player chooses to stand, we stand
        else if (playerChoice[0] == 's' || playerChoice[0] == 'S')
        {
            
            isPlayerTurn = false;
        }
    }

    // preform dealer turn
    while (!isPlayerTurn)
    {
        dealer.outputHand();

        if (dealer.getHandValue() < 17)
        {
            cout << "Dealer hits..." << endl;
            dealer.drawFromDeck(deck);
            if (checkForWin(dealer, player))
                return 0;
            continue;
        }
        else
        {
            cout << "Dealer stands with " << dealer.getHandValue() << endl;
            isPlayerTurn = true;
        }

        // check for a win
        // if someone has won, end the game
        if (checkForWin(dealer, player))
        {
            return 0;
        }
    }

    // check for definate wins
    if (checkForWin(player, dealer) || checkForWin(dealer, player))
    {
        return 0;
    }

    // if no definitive wins, the player with the most value wins
    if (player.getHandValue() > dealer.getHandValue())
    {
        winMessage(player);
    }
    else
    {
        winMessage(dealer);
    }

    return 0;
}