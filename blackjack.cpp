#include <bits/stdc++.h>
#include <algorithm>
#include <random>
using namespace std;

enum Choice {
  Hit = 1,
  Stay
};

enum class Result {
    Win,
    Blackjack,
    DealerBust,
    Lose,
    Draw,
    DealerWin
};

vector<pair<string, int>> cards = {
    // Spades
    {"Ace of Spades", 11}, {"Spade 2", 2}, {"Spade 3", 3}, {"Spade 4", 4}, {"Spade 5", 5},
    {"Spade 6", 6}, {"Spade 7", 7}, {"Spade 8", 8}, {"Spade 9", 9}, {"Spade 10", 10},
    {"Jack of Spade", 10}, {"Queen of Spade", 10}, {"King of Spade", 10},

    // Hearts
    {"Ace of Hearts", 11}, {"Heart 2", 2}, {"Heart 3", 3}, {"Heart 4", 4}, {"Heart 5", 5},
    {"Heart 6", 6}, {"Heart 7", 7}, {"Heart 8", 8}, {"Heart 9", 9}, {"Heart 10", 10},
    {"Jack of Heart", 10}, {"Queen of Heart", 10}, {"King of Heart", 10},

    // Diamonds
    {"Ace of Diamonds", 11}, {"Diamond 2", 2}, {"Diamond 3", 3}, {"Diamond 4", 4}, {"Diamond 5", 5},
    {"Diamond 6", 6}, {"Diamond 7", 7}, {"Diamond 8", 8}, {"Diamond 9", 9}, {"Diamond 10", 10},
    {"Jack of Diamond", 10}, {"Queen of Diamond", 10}, {"King of Diamond", 10},

    // Clubs
    {"Ace of Clubs", 11}, {"Club 2", 2}, {"Club 3", 3}, {"Club 4", 4}, {"Club 5", 5},
    {"Club 6", 6}, {"Club 7", 7}, {"Club 8", 8}, {"Club 9", 9}, {"Club 10", 10},
    {"Jack of Club", 10}, {"Queen of Club", 10}, {"King of Club", 10}
};

class Deck {
  vector<pair<string, int>> ShuffledDeck;
  random_device rd;
  mt19937 gen;

  public:
    Deck() : gen(rd()) {
      ShuffledDeck = cards;
      shuffle(ShuffledDeck.begin(), ShuffledDeck.end(), gen);
    }

    pair<string, int> getCards() {
      auto itrCard = ShuffledDeck.begin();
      auto Card = *itrCard;
      ShuffledDeck.erase(itrCard, itrCard+1);
      return Card;
    }
};

class Dealer {
  bool first_draw = false;
  int dealer_sum = 0;
  vector<pair<string, int>> dealer_cards;
  Deck& deck;

  public:

  Dealer(Deck& deckref) : deck(deckref) {}

  void dealer_draws_openly(){
    dealer_cards.push_back(deck.getCards());
    cout << "Dealer draws out a card, it is " << dealer_cards.back().first << endl;
    dealer_sum += dealer_cards.back().second;
  }

  void dealer_draws_hiddenly(){
    if (!first_draw){
      dealer_cards.push_back(deck.getCards());
      cout << "Dealer draws out a card , its kept hidden" << endl;
      dealer_sum += dealer_cards.back().second;
      first_draw = true;
    }
  }

  void dealer_reveals(){
    cout << "Dealer reveals the card, it is " << dealer_cards.back().first << endl;
  }

  int getSum(){
    return dealer_sum;
  }


  void show_cards(){
    cout << "Dealer's cards : ";
    for(const auto& it: dealer_cards){
      cout << it.first << ' ';
    }
    cout << endl;
  }
};

class Player {
  int player_sum = 0;
  vector<pair<string, int>> player_cards;
  Deck& deck;

  public:

  Player(Deck& deckref) : deck(deckref) {}
  
  void player_draws(){
    player_cards.push_back(deck.getCards());
    cout << "Player draws out a card it is " << player_cards.back().first << endl;
    player_sum += player_cards.back().second;
  }

  int getSum(){
    return player_sum; 
  }

  void show_cards(){
    cout << "Player's cards : ";
    for(const auto& it: player_cards){
      cout << it.first << ' ';
    }
    cout << endl;
  }
};

Choice ask_choices(){
    int inp;
    while (true) {
        cout << "(1) Hit | (2) Stay : ";
        if (cin >> inp && (inp == 1 || inp == 2)) {
            return static_cast<Choice>(inp);
        } else {
            cout << "Invalid input!! Please enter 1 or 2." << endl;
            cin.clear(); // clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
        }
    }
}

void end_game(Result result, Dealer& dealer, Player& player) {
    switch (result) {
        case Result::Win:
            cout << "You Won the Game !!" << endl << endl;
            break;
        case Result::Blackjack:
            cout << "Blackjack ;) | You won the Game !!" << endl << endl;
            break;
        case Result::DealerBust:
            cout << "Dealer Busted :) | You won the Game !!" << endl << endl;
            break;
        case Result::Lose:
            cout << "You got busted T-T | Dealer wins the game!!" << endl << endl;
            break;
        case Result::Draw:
            cout << "The game ends in a draw >_< " << endl << endl;
            break;
        case Result::DealerWin:
            cout << "The dealer had better hand -_- | Dealer wins the game" << endl << endl;
    }

    cout << "============================= END GAME INFO =================================" << endl << endl;

    dealer.show_cards();
    cout << "Dealer's Sum : " << dealer.getSum() << endl;
    player.show_cards();
    cout << "Player's Sum : " << player.getSum() << endl;
    cout << "Game Over \n";
}



int main(){
  int game_over = 0;
  while(!game_over){

    Deck deck;
    Dealer dealer(deck);
    Player player(deck);

    dealer.dealer_draws_openly();
    dealer.dealer_draws_hiddenly();

    player.player_draws();
    player.player_draws();

    bool asking_choices = true;
    while(asking_choices) {
      Choice choice = ask_choices();
      switch (choice) {
        case Hit:
          player.player_draws();
          if (player.getSum() > 21){
            end_game(Result::Lose, dealer, player);
            return 0;
          } else if (player.getSum() == 21) {
            end_game(Result::Blackjack, dealer, player);
            return 0;
          }
          break;
        case Stay:
          asking_choices = false;
          break;
      }
    }

    dealer.dealer_reveals();
    while(dealer.getSum() < 17){
      cout << "Dealer's hand felt short of 17" << endl;
      dealer.dealer_draws_openly();
      if (dealer.getSum() > 21) {
        end_game(Result::DealerBust, dealer, player);
        return 0;
      }
    }

    if (dealer.getSum() > player.getSum() && dealer.getSum() <= 21) {
      end_game(Result::DealerWin, dealer, player);
      return 0;
    } else if (player.getSum() > dealer.getSum() && player.getSum() <= 21){
      end_game(Result::Win, dealer, player);
      return 0;
    } else if (player.getSum() == dealer.getSum()) {
      end_game(Result::Draw, dealer, player);
      return 0;
    }
  }
}
