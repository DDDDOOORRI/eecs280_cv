// Project UID 1d9f47bfc76643019cfbf037641defe1
#include "Player.h"
#include "string"
#include <algorithm>
#include <assert.h>

using namespace std;

// Simple Player Class
class SimplePlayer: public Player{
public:
    SimplePlayer(const string &name_in): name(name_in) {};
    
    const std::string & get_name() const override {return name;};
    
    void add_card(const Card &c) override {
        assert(hand.size() < MAX_HAND_SIZE);
        hand.push_back(c);
    };
    
    size_t hand_size(){
        return hand.size();
    }
    
    bool make_trump(const Card &upcard, bool is_dealer,
                    int round, Suit &order_up_suit) const override{
        Suit trump_suit = upcard.get_suit();
        Suit same_color = Suit_next(upcard.get_suit());
        if (round == 1 && trump_card_num(trump_suit) > 1){
            order_up_suit = trump_suit;
            return true;
        }else if (round == 2 && trump_card_num(same_color) > 0){
            order_up_suit = same_color;
            return true;
        }
        else if (round == 2 && is_dealer) {
            order_up_suit = same_color;
            return true;
        }
        return false;
    };
    
    void add_and_discard(const Card &upcard) override{
        Suit trump_suit = upcard.get_suit();
        Card cur = hand[0];
        size_t position = 0;
        for (size_t i = 1; i < hand.size(); i++){
            if (Card_less(hand[i], cur, trump_suit)){
                cur = hand.at(i);
                position = i;
            }
        }
        if(Card_less(cur, upcard, trump_suit)){
            hand.erase(hand.begin() + position);
            hand.push_back(upcard);
        }
    };
    
    Card lead_card(Suit trump) override{
        Card cur;
        size_t pos = -1;
        for (size_t i = 0; i < hand.size(); ++i){
            if(!hand[i].is_trump(trump)){
                cur = hand[i];
                pos = i;
            }
        }
        
        if (pos == -1){
            cur = hand[0];
            pos = 0;
            for (size_t i = 0; i < hand.size(); i++){
                if (Card_less(cur, hand[i], trump)){
                    cur = hand[i];
                    pos = i;
                }
            }
        }else{
            for(size_t i = 0; i < hand.size(); i++){
                if (!hand[i].is_trump(trump) && Card_less(cur, hand[i], trump)){
                    cur = hand[i];
                    pos = i;
                }
            }
        }
        hand.erase(hand.begin() + pos);
        return cur;
    };
    
    Card play_card(const Card &led_card, Suit trump) override{
        Card cur;
        size_t pos = 0;
        std::vector<Card> led_suit;
        Card hand_card;
        for (size_t i = 0; i < hand.size(); i++){
            if (hand[i].get_suit() == led_card.get_suit()){
                hand_card = hand[i];
                led_suit.push_back(hand_card);
            }
        }
        
        if (led_suit.size() != 0){
            cur = led_suit[0];
            for(size_t i = 1; i < led_suit.size(); ++i){
                if(Card_less(cur, led_suit[i], trump)){
                    cur = led_suit[i];
                }
            }
            pos = find_card(cur);
            hand.erase(hand.begin() + pos);
            return cur;
        }
        
        cur = hand[0];
        for(size_t i = 1; i < hand.size(); i++){
            if(Card_less(hand[i], cur, led_card, trump)){
                cur = hand[i];
                pos = i;
            }
        }
        
        hand.erase(hand.begin() + pos);
        return cur;
    };
    
    ~SimplePlayer() {};
    
private:
    string name;
    std::vector<Card> hand;
    
    int trump_card_num (const Suit &trump_suit) const{
        int num = 0;
        for (size_t i = 0; i < 5; ++i) {
            Card card_now = hand.at(i);
            if (card_now.is_trump(trump_suit) && card_now.is_face_or_ace()){
                ++num;
            }
        }
        return num;
    };
    
    size_t find_card(const Card &c){
        for(size_t i = 0; i < hand.size(); ++i){
            if (hand[i].get_rank() == c.get_rank() && hand[i].get_suit() == c.get_suit()){
                return i;
            }
        }
        return -1;
    };
    
};

class HumanPlayer: public Player{
public:
    HumanPlayer(const string &name_in): name(name_in){
        assert(hand.size() < MAX_HAND_SIZE);
    };
    
    const std::string & get_name() const override{return name;};
    
    void add_card(const Card &c) override{
        assert(hand.size() < MAX_HAND_SIZE);
        hand.push_back(c);
        std::sort(hand.begin(), hand.end());
    };
    
    bool make_trump(const Card &upcard, bool is_dealer,
               int round, Suit &order_up_suit) const override {
        print_hand();
        string decision;
        cin >> decision;
        
        if (decision == "pass"){
            return false;
        }else{
            order_up_suit = string_to_suit(decision);
            return true;
        }
    }
    
    void add_and_discard(const Card &upcard) override{
        print_hand();
        cout << "Discard upcard: [-1]\n";
        cout << "Human player " << name << ", please select a card to discard:\n";
        int decision;
        cin >> decision;
        if (decision == -1){
            return;
        }else{
            hand.erase(hand.begin() + decision);
            hand.push_back(upcard);
            std::sort(hand.begin(), hand.end());
            return;
        }

    }
    
    Card lead_card(Suit trump) override{
        print_hand();
        cout << "Human player " << name << ", please select a card:\n";
        int decision;
        cin >> decision;
        Card select_card = hand[decision];
        hand.erase(hand.begin() + decision);
        std::sort(hand.begin(), hand.end());
        return select_card;
    }
    
    Card play_card(const Card &led_card, Suit trump) override{
        print_hand();
        cout << "Human player " << name << ", please select a card:\n";
        int decision;
        cin >> decision;
        Card select_card = hand[decision];
        hand.erase(hand.begin() + decision);
        std::sort(hand.begin(), hand.end());
        return select_card;
    }
    
    ~HumanPlayer(){};
    
private:
    string name;
    std::vector<Card> hand;
    
    
    void print_hand() const {
      for (size_t i=0; i < hand.size(); ++i)
        cout << "Human player " << name << "'s hand: "
             << "[" << i << "] " << hand[i] << "\n";
    };

};



Player * Player_factory(const string &name,
                        const string &strategy) {
  // We need to check the value of strategy and return
  // the corresponding player type.
  if (strategy == "Simple") {
    // The "new" keyword dynamically allocates an object.
    return new SimplePlayer(name);
  }
  // Repeat for each other type of Player
    if (strategy == "Human"){
       return new HumanPlayer(name);
    }
  // Invalid strategy if we get here
  assert(false);
  return nullptr;
}

std::ostream & operator<<(std::ostream &os, const Player &p) {
    os << p.get_name();
    return os;
}

