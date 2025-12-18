#include <iostream>
#include <list>
#include <queue>
#include <vector>

using namespace std;

/**
 * @class Player
 * @brief Represents a player in the card game, managing their cards and winning
 * cards. Handles card storage, manipulation, and tracking of winning cards for
 * game scoring.
 */
class Player {
private:
    list<int> cards; ///< List of cards held by the player, maintaining order.
    vector<queue<list<int>::iterator>>
            cards_queue; ///< Vector of queues storing iterators to card
                         ///< positions in the list (0-9).
    vector<int> winningCards; ///< Vector storing the cards that contributed to
                              ///< the player's score.
    int score;

public:
    /**
     * @brief Constructs a Player object.
     */
    Player() : cards_queue(10), score(0) {}

    /**
     * @brief Checks if the player has no cards left.
     * @return bool True if the player's card list is empty, false otherwise.
     */
    bool isEmpty() { return cards.empty(); }

    /**
     * @brief Adds a card to the player's collection.
     * @param card The card value (1-9) to add.
     * Appends the card to the list and stores its iterator in the appropriate
     * queue for quick access.
     */
    void addCard(const int card) {
        cards.push_back(card);
        cards_queue[card].push(prev(cards.end()));
    }

    /**
     * @brief "Flips" a card (sets its value to 0) if it exists in the player's
     * collection.
     * @param digit The card value (1-9) to flip.
     * @return bool True if the card was flipped, false if it doesn’t exist or
     * is already flipped (0).
     */
    bool flipCard(const int digit) {
        if (cards_queue[digit].empty() || digit == 0) {
            return false; // No card to flip or already flipped—handles edge
                          // cases rigorously.
        }
        auto it = cards_queue[digit].front();
        *it = 0; // Mark the card as flipped (used in the game).
        cards_queue[digit].pop(); // Remove the iterator from the queue.
        return true;
    }

    /**
     * @brief Adds a card to the player's winning cards list.
     * @param card The card value (1-9) to add as a winning card.
     */
    void addWinningCard(const int card) {
        winningCards.push_back(card);
        score++;
    }

    /**
     * @brief Removes and returns the first card from the player's collection.
     * @return int The value of the first card (0 if flipped, or 1-9 otherwise).
     */
    int popCard() {
        const int card = cards.front();
        cards.pop_front();
        if (card !=
            0) { // Only remove from queue if the card isn’t already flipped.
            cards_queue[card].pop();
        }
        return card;
    }

    /**
     * @brief Gets a const reference to the player's list of cards.
     * @return const list<int>& The list of cards held by the player.
     */
    const list<int> &getCards() const { return cards; }

    /**
     * @brief Gets a const reference to the player's winning cards.
     * @return const vector<int>& The vector of winning cards for the player.
     */
    const vector<int> &getWinningCards() const { return winningCards; }

    /**
     * @brief Return Player's score.
     * @return int Player's score.
     */
    int getScore() const { return score; }

    /**
     * @brief Print winning cards.
     */
    void printWinningCards() const {
        if (winningCards.empty())
            cout << "-\n";
        else {
            for (int i = 0; i < winningCards.size(); i++) {
                cout << winningCards[i] << " ";
            }
            cout << "\n";
        }
    }
};

/**
 * @class CardGame
 * @brief Manages the card game between two players, Ahmed and Karim.
 * Handles game logic, input, and output for determining the winner based on
 * card duels.
 */
class CardGame {
private:
    Player *ahmed; ///< Pointer to the Player object for Ahmed.
    Player *karim; ///< Pointer to the Player object for Karim.

    /**
     * @brief Conducts a round of the game for a specific card between two
     * players.
     * @param card The card value (1-9) being played.
     * @param one Pointer to the player initiating the round.
     * @param two Pointer to the opponent player.
     * If the card exists in the opponent’s collection, it’s flipped, and the
     * initiating player scores.
     */
    void round(const int card, Player *one, Player *two) {
        if (card == 0) {
            return; // Skip if the card is already flipped—no action needed
                    // here.
        }
        const bool opponentHaveCard = two->flipCard(card);
        if (opponentHaveCard) {
            one->addWinningCard(card); // Player scores if opponent has the card
                                       // and it’s flipped.
        }
    }

public:
    /**
     * @brief Constructs a CardGame instance for Ahmed and Karim.
     * Initializes player objects dynamically.
     */
    CardGame() {
        ahmed = new Player();
        karim = new Player();
    }

    /**
     * @brief Destructs the CardGame, freeing dynamically allocated player
     * objects.
     */
    ~CardGame() {
        delete ahmed;
        delete karim;
    }

    /**
     * @brief Reads card inputs for both players until 0 is encountered.
     */
    void inputCards() {
        int card;

        while (cin >> card && card != 0) {
            ahmed->addCard(card);
        }

        while (cin >> card && card != 0) {
            karim->addCard(card);
        }
    }

    /**
     * @brief Plays the card game, determining winners based on card duels.
     * Continues while both players have cards, popping and comparing their
     * first cards, scoring wins based on the round logic. Outputs results per
     * the task requirements.
     */
    void play() {
        // Until both players have cards
        while (!ahmed->isEmpty() && !karim->isEmpty()) {
            // Pop card
            const int ahmedCard = ahmed->popCard();
            const int karimCard = karim->popCard();
            if (ahmedCard != karimCard) {
                // Proceed card of each player
                round(ahmedCard, ahmed, karim);
                round(karimCard, karim, ahmed);
            }
        }
        
        ahmed->printWinningCards(); // Print Ahmed's winning cards.
        karim->printWinningCards(); // Print Karim's winning cards.

        // Print total game result
        if (ahmed->getScore() > karim->getScore()) {
            cout << "Ahmed\n";
        }
        else if (karim->getScore() > ahmed->getScore()) {
            cout << "Karim\n";
        }
        else
            cout << "Tie\n";
    }
};

int main() {
    CardGame game{};
    game.inputCards();
    game.play();
    return 0;
}
