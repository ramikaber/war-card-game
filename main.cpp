#include <iostream>
#include <array>
#include <algorithm>
#include <random>
#include <string>
#include <vector>
#include <deque>
#include <ctime>

// A single playing card is made of a rank and a suit.
// rank is a string because it can be "A" or "10" etc.
// suit is a char like 'H' (hearts), 'D' (diamonds), 'C' (clubs), 'S' (spades)
struct Card {
    int value;          // used for comparison
    std::string rank;   // used for printing
    char suit;
};

int main() {

    
    // Step 1: Define the 13 ranks in one suit.
    // Using strings keeps all ranks the same type.

    const std::vector<std::string> ranks =   {
        "A", "K", "Q", "J", "10", "9", "8", "7", "6", "5", "4", "3", "2"
    };
    const std::vector<char> suits = {'H', 'D', 'C', 'S'};


    // Create the deck as a vector (dynamic array)
    std::vector<Card> deck;
    deck.reserve(52); // prevents repeated reallocation as we push cards

    // Build the 52 card deck by combining every suit with every rank
    for (char s: suits) {
        int value = 14;
        for (const auto& r : ranks) {
            deck.push_back(Card{value, r, s});
            value--;
        }
    }

    // Shuffle the deck once using a random engine
    std::mt19937 gen(static_cast<unsigned>(time(nullptr))); // random generator
    std::shuffle(deck.begin(), deck.end(), gen); // reorder the deck randomly

    // Create two players as deques (double ended queues)
    // deque is ideal for War becuase you draw from the front and add winnings to the back
    std::deque<Card> p1;
    std::deque<Card> p2;

    // Deal cards in queue order, alternating players
    // deck[0] -> p1, deck[1] -> p2, deck[2] -> p1, etc.
    for (int i = 0; i < 52; i++) {
        if (i % 2 == 0){
            p1.push_back(deck[i]); // add dealt card to the back to player 1
        } else {
            p2.push_back(deck[i]); // add dealt card to the back of player 2
        }
    }

    // Print player 1 cards
    std::cout << "\nPlayer 1 cards:\n";
    for (const auto& card : p1) {
        std::cout << card.rank << card.suit << " ";
    }
    std::cout << "\n\n";

    // Print player 2 cards
    std::cout << "Player 2 cards:\n";
    for (const auto& card : p2) {
        std::cout << card.rank << card.suit << " ";
    }
    std::cout << "\n\n";

    // show current hand sizes after dealing (should be 26 and 26)
    std::cout << "Player 1 card count: " << p1.size() << "\n";
    std::cout << "Player 2 card count: " << p2.size() << "\n";

    
    std::string cmd;

    // Helper: give entire pile to a winner
    auto givePile = [&](std::deque<Card>& winner, std::vector<Card>& pile) {
        for (const auto& card : pile) {
            winner.push_back(card);
        }
        pile.clear();
    };

    while (!p1.empty() && !p2.empty() && p1.size() < 52 && p2.size() <52) {
        std::cout << "Press Enter to play next round, or q then Enter to quit: \n";
        std::getline(std::cin, cmd);
        if (cmd == "q") break;

        // Draw top cards
        Card c1 = p1.front();
        Card c2 = p2.front();

        // Remove the played cards from the top of each player's deck
        p1.pop_front();
        p2.pop_front();

        std::cout << "======================================\n";
        std::cout << "P1 CARD: " << c1.rank << c1.suit << "\n";
        std::cout << "P2 CARD: " << c2.rank << c2.suit << "\n";
        std::cout << "======================================\n";
        

        std::vector<Card> pile;
        pile.push_back(c1);
        pile.push_back(c2);

        // normal win case
        if (c1.value > c2.value) {
            std::cout << c1.rank << c1.suit << " beats " << c2.rank << c2.suit << "\n";
            givePile(p1, pile);
            
        } else if (c1.value < c2.value ) {
            std::cout << c2.rank << c2.suit << " beats " << c1.rank << c1.suit << "\n";
            givePile(p2, pile);

        } else {
            std::cout << "WAR:" << "\n";
            
            while (true){

                if (p1.empty() || p2.empty()) break;

                // If someone cannot place 3 down + 1 battle card, they lose the war
                if (p1.size() < 4) {
                    std::cout << "Player 1 cannot continue war\n";
                    givePile(p2, pile);
                    // End game because p1 is efectively out of war ability
                    while (!p1.empty()) { p2.push_back(p1.front()); p1.pop_front();}
                    break;
                }
                if (p2.size() < 4) {
                    std::cout << "Player 2 cannot continue war\n";
                    givePile(p1, pile);
                    // End game because p1 is efectively out of war ability
                    while (!p2.empty()) { p2.push_back(p2.front()); p2.pop_front();}
                    break;
                }

                // Each player places 3 face down cards into pile
                for (int i = 0; i < 3; i++) {
                    pile.push_back(p1.front());
                    p1.pop_front();
                    pile.push_back(p2.front());
                    p2.pop_front();
                }

                // 4th card is face up battle card
                Card b1 = p1.front();
                Card b2 = p2.front();

                p1.pop_front();
                p2.pop_front();

                pile.push_back(b1);
                pile.push_back(b2);

                std::cout << "WAR BATTLE: " << b1.rank << b1.suit << " vs " << b2.rank << b2.suit << "\n";

                // Compare new battle cards
                if (b1.value > b2.value) {
                    std::cout << b1.rank << b1.suit << " wins the war battle\n";
                    givePile(p1, pile);
                    break;
                    
                    
                } 
                else if (b1.value < b2.value ) {
                    std::cout << b1.rank << b1.suit << " wins the war battle\n";
                    givePile(p1, pile);
                    break;

                }

                std::cout << "WAR CONTINUES\n";

                // If tie again, loop repeats automatically
            }
            
        }

        std::cout << "\nPlayer 1 card count: " << p1.size() << "\n";
        std::cout << "Player 2 card count: " << p2.size() << "\n";

            
    }

    if (p1.size() == 52) std::cout << "\nPlayer 1 wins the game\n";
    else if (p2.size() == 52) std::cout << "Player 2 wins the game\n";
    else if (p1.empty()) std::cout << "\nPlayer 2 wins the game\n";
    else if (p2.empty()) std::cout << "\nPlayer 1 wins the game\n";
    else std::cout << "\nGame ended early\n";


    return 0;
}


