#include<iostream>
#include<ctime>
#include<cmath>

using namespace std;

constexpr double TOURNAMENTX = 50;
constexpr double TOURNAMENTY = 50;

const int MIN_ATTACKABLE_AREA = 10;
const int MAX_ATTACKABLE_AREA = 15;

struct COORDINATE {
  int X=0;
  int Y=0;
};

enum TYPE {
  WARRIOR,
  ARCHER,
  MAGE,
  CAVALRY,
  NON,
};

struct ARMORTYPE {
  int ABSORB = 0;
  int HEALT = 0;
  int DAMAGE = 0;
};

struct INVENTORY {
  int ATTACK = 0;
  ARMORTYPE ARMOR;
  int POT = 0;
};

class Player {
  private:
    string name;
    float balance;
    int healt;
    COORDINATE playerCoordinate;  
    enum TYPE playerType; 
    INVENTORY inventroy;  
  
  public:
    Player(string name, TYPE playerType=NON) {
      this->name = name;
      this->playerType = playerType;
      balance = 100;
      healt = 100;
      playerCoordinate.X = 0;
      playerCoordinate.Y = 0;
    }

    void setCoordinate() {
      playerCoordinate.X = rand() % 51;
      playerCoordinate.Y = rand() % 51;
    }

    void attack(Player* player) {
      int absorbAttack =  inventroy.ATTACK - ((inventroy.ATTACK * inventroy.ARMOR.ABSORB) /100);

      // player attacks to other player
      player->healt -= absorbAttack;

      // Can player drink pot
      if (player->healt == 20 && player->inventroy.POT > 0) {
        player->healt = 100;
        player->inventroy.POT--;
      }
    }

    COORDINATE getPlayerCoordinate() {
      return playerCoordinate;
    }

    int getPlayerHealt() {
      return healt;
    }
};

class Tournament {
  private:
    Player* player1;
    Player* player2;
    int area;

  public:
    Tournament(Player* player1, Player* player2):player1(player1),player2(player2) {
      area = TOURNAMENTY * TOURNAMENTX;
    }
    

    void attackPlayer() {
      // her iki playerda saldiracak
      // sonrasinda can degerlerine gore turnuva devam edecek veya etmeyecek

      int hipotenus = TOURNAMENTY * TOURNAMENTY + TOURNAMENTX*TOURNAMENTX;
      int maxDistance = sqrt(hipotenus);

      int playersXDistance = abs(player1->getPlayerCoordinate().X - player2->getPlayerCoordinate().X);
      int playersYDistance = abs(player1->getPlayerCoordinate().Y - player2->getPlayerCoordinate().Y);

      int xDistancePow = pow(playersXDistance, 2);
      int yDistancePow = pow(playersYDistance, 2);

      int playersDistances = sqrt(xDistancePow+yDistancePow);

      // if player aren't in the area then set new coordinate them.
      while(playersDistances>maxDistance) {
        player1->setCoordinate();
        player2->setCoordinate();
   
        playersXDistance = abs(player1->getPlayerCoordinate().X - player2->getPlayerCoordinate().X);
        playersYDistance = abs(player1->getPlayerCoordinate().Y - player2->getPlayerCoordinate().Y);

        xDistancePow = pow(playersXDistance, 2);
        yDistancePow = pow(playersYDistance, 2);

         playersDistances = sqrt(xDistancePow+yDistancePow);
      }

      // if players are in the attackable area they can attack each other
      if (playersDistances>=MIN_ATTACKABLE_AREA && playersDistances<=MAX_ATTACKABLE_AREA) {
        player1->attack(player2);
        player2->attack(player1);
      } else {
        // if they are not in the an attackable area 
        // then set new coordinate for the players
        player1->setCoordinate();
        player2->setCoordinate();
      }
    }

    void startTournament(){
      while(true) {
        attackPlayer();
        // end of the tournament
        if (player1->getPlayerHealt() == 0 || player2->getPlayerHealt() == 0)
          break;
      }
    }
};


int main() {
  string name1, name2;
  cout<<"Player 1 name: ";
  cin>>name1;
  cout<<"Player 2 name: ";
  cin>>name2;
  cout<<name1<<name2;
  return 0;
}
