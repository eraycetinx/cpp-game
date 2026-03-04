#include<iostream>
#include<ctime>
#include<cmath>
#include<string>
#include<limits>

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

const int ATTACK_PRICE = 15;
const int ARMOR_ABSORB_PRICE = 20;
const int ARMOR_HEALT_PRICE = 25;
const int POT_PRICE = 10;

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

    // --- Getter / Setter ---
    string getName() { return name; }
    float getBalance() { return balance; }
    int getPlayerHealt() { return healt; }
    TYPE getPlayerType() { return playerType; }
    COORDINATE getPlayerCoordinate() { return playerCoordinate; }
    INVENTORY getInventory() { return inventroy; }

    void setPlayerType(TYPE type) { playerType = type; }

    void setCoordinate() {
      playerCoordinate.X = rand() % 51;
      playerCoordinate.Y = rand() % 51;
    }

    // --- Satin alma fonksiyonlari ---
    bool buyAttack() {
      if (balance >= ATTACK_PRICE) {
        balance -= ATTACK_PRICE;
        inventroy.ATTACK += 10;
        return true;
      }
      return false;
    }

    bool buyArmorAbsorb() {
      if (balance >= ARMOR_ABSORB_PRICE) {
        balance -= ARMOR_ABSORB_PRICE;
        inventroy.ARMOR.ABSORB += 10;
        return true;
      }
      return false;
    }

    bool buyArmorHealt() {
      if (balance >= ARMOR_HEALT_PRICE) {
        balance -= ARMOR_HEALT_PRICE;
        inventroy.ARMOR.HEALT += 20;
        return true;
      }
      return false;
    }

    bool buyPot() {
      if (balance >= POT_PRICE) {
        balance -= POT_PRICE;
        inventroy.POT++;
        return true;
      }
      return false;
    }

    // --- Saldiri ---
    void attack(Player* player) {
      int absorbAttack = inventroy.ATTACK - ((inventroy.ATTACK * player->inventroy.ARMOR.ABSORB) / 100);
      if (absorbAttack < 0) absorbAttack = 0;

      player->healt -= absorbAttack;
      if (player->healt < 0) player->healt = 0;

      // Pot kullanimi
      if (player->healt <= 20 && player->inventroy.POT > 0) {
        player->healt = 100;
        player->inventroy.POT--;
      }
    }

    // --- Goruntuleme ---
    string typeToString() {
      switch(playerType) {
        case WARRIOR:  return "Warrior";
        case ARCHER:   return "Archer";
        case MAGE:     return "Mage";
        case CAVALRY:  return "Cavalry";
        default:       return "Secilmedi";
      }
    }

    void showStatus() {
      cout << "\n  +--------------------------+" << endl;
      cout << "  | Oyuncu: " << name << endl;
      cout << "  | Sinif : " << typeToString() << endl;
      cout << "  | Can   : " << healt << endl;
      cout << "  | Bakiye: " << balance << " gold" << endl;
      cout << "  | Konum : (" << playerCoordinate.X << ", " << playerCoordinate.Y << ")" << endl;
      cout << "  +--------------------------+" << endl;
    }

    void showInventory() {
      cout << "\n  [Envanter - " << name << "]" << endl;
      cout << "  Saldiri Gucu  : " << inventroy.ATTACK << endl;
      cout << "  Zirh Absorb   : " << inventroy.ARMOR.ABSORB << "%" << endl;
      cout << "  Zirh Can Bonus: " << inventroy.ARMOR.HEALT << endl;
      cout << "  Iksir Sayisi  : " << inventroy.POT << endl;
    }
};

class Tournament {
  private:
    Player* player1;
    Player* player2;
    int area;
    int round;

  public:
    Tournament(Player* player1, Player* player2):player1(player1),player2(player2) {
      area = TOURNAMENTY * TOURNAMENTX;
      round = 0;
    }

    void showRoundInfo() {
      round++;
      cout << "\n  --- Raunt " << round << " ---" << endl;
      cout << "  " << player1->getName() << " [HP: " << player1->getPlayerHealt() << "]"
           << "  vs  "
           << player2->getName() << " [HP: " << player2->getPlayerHealt() << "]" << endl;
      cout << "  " << player1->getName() << " Konum: ("
           << player1->getPlayerCoordinate().X << ", " << player1->getPlayerCoordinate().Y << ")" << endl;
      cout << "  " << player2->getName() << " Konum: ("
           << player2->getPlayerCoordinate().X << ", " << player2->getPlayerCoordinate().Y << ")" << endl;
    }

    void attackPlayer() {
      int hipotenus = TOURNAMENTY * TOURNAMENTY + TOURNAMENTX * TOURNAMENTX;
      int maxDistance = sqrt(hipotenus);

      int playersXDistance = abs(player1->getPlayerCoordinate().X - player2->getPlayerCoordinate().X);
      int playersYDistance = abs(player1->getPlayerCoordinate().Y - player2->getPlayerCoordinate().Y);

      int xDistancePow = pow(playersXDistance, 2);
      int yDistancePow = pow(playersYDistance, 2);
      int playersDistances = sqrt(xDistancePow + yDistancePow);

      while(playersDistances > maxDistance) {
        player1->setCoordinate();
        player2->setCoordinate();

        playersXDistance = abs(player1->getPlayerCoordinate().X - player2->getPlayerCoordinate().X);
        playersYDistance = abs(player1->getPlayerCoordinate().Y - player2->getPlayerCoordinate().Y);

        xDistancePow = pow(playersXDistance, 2);
        yDistancePow = pow(playersYDistance, 2);
        playersDistances = sqrt(xDistancePow + yDistancePow);
      }

      showRoundInfo();

      if (playersDistances >= MIN_ATTACKABLE_AREA && playersDistances <= MAX_ATTACKABLE_AREA) {
        cout << "  >> Oyuncular saldiri menziline girdi! Savas basliyor!" << endl;
        player1->attack(player2);
        player2->attack(player1);
      } else {
        cout << "  >> Oyuncular menzil disinda. Yeni konuma tasiniyorlar..." << endl;
        player1->setCoordinate();
        player2->setCoordinate();
      }
    }

    void startTournament() {
      cout << "\n========================================" << endl;
      cout << "       TURNUVA BASLADI!" << endl;
      cout << "  " << player1->getName() << " (" << player1->typeToString() << ")"
           << "  VS  "
           << player2->getName() << " (" << player2->typeToString() << ")" << endl;
      cout << "========================================" << endl;

      while(true) {
        attackPlayer();

        if (player1->getPlayerHealt() <= 0 || player2->getPlayerHealt() <= 0)
          break;
      }

      cout << "\n========================================" << endl;
      cout << "       TURNUVA SONA ERDI!" << endl;
      cout << "========================================" << endl;

      if (player1->getPlayerHealt() <= 0 && player2->getPlayerHealt() <= 0) {
        cout << "  Sonuc: BERABERE! Iki oyuncu da yenildi." << endl;
      } else if (player1->getPlayerHealt() <= 0) {
        cout << "  KAZANAN: " << player2->getName() << "!" << endl;
      } else {
        cout << "  KAZANAN: " << player1->getName() << "!" << endl;
      }

      cout << "\n  Son Durumlar:" << endl;
      cout << "  " << player1->getName() << " HP: " << player1->getPlayerHealt() << endl;
      cout << "  " << player2->getName() << " HP: " << player2->getPlayerHealt() << endl;
      cout << "========================================\n" << endl;
    }
};

void clearInput() {
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMainMenu() {
  cout << "\n============================================" << endl;
  cout << "          ARENA TURNUVA SISTEMI" << endl;
  cout << "============================================" << endl;
  cout << "  1. Oyunculari Olustur" << endl;
  cout << "  2. Sinif Sec (Warrior/Archer/Mage/Cavalry)" << endl;
  cout << "  3. Dukkan (Ekipman Satin Al)" << endl;
  cout << "  4. Oyuncu Durumlarini Goruntule" << endl;
  cout << "  5. Envanterleri Goruntule" << endl;
  cout << "  6. Turnuvayi Baslat!" << endl;
  cout << "  0. Cikis" << endl;
  cout << "============================================" << endl;
  cout << "  Seciminiz: ";
}

TYPE selectType() {
  cout << "\n  Sinif Secimi:" << endl;
  cout << "  1. Warrior (Savascı)" << endl;
  cout << "  2. Archer  (Okcu)" << endl;
  cout << "  3. Mage    (Buyucu)" << endl;
  cout << "  4. Cavalry (Suvari)" << endl;
  cout << "  Seciminiz: ";

  int choice;
  cin >> choice;
  clearInput();

  switch(choice) {
    case 1: return WARRIOR;
    case 2: return ARCHER;
    case 3: return MAGE;
    case 4: return CAVALRY;
    default:
      cout << "  Gecersiz secim, sinif atanmadi." << endl;
      return NON;
  }
}

void showShopMenu(Player* player) {
  int choice;
  do {
    cout << "\n  +-----------------------------------+" << endl;
    cout << "  |     DUKKAN - " << player->getName() << endl;
    cout << "  |     Bakiye: " << player->getBalance() << " gold" << endl;
    cout << "  +-----------------------------------+" << endl;
    cout << "  | 1. Saldiri Gucu (+10)   [" << ATTACK_PRICE << " gold]" << endl;
    cout << "  | 2. Zirh Absorb  (+10%)  [" << ARMOR_ABSORB_PRICE << " gold]" << endl;
    cout << "  | 3. Zirh Can     (+20)   [" << ARMOR_HEALT_PRICE << " gold]" << endl;
    cout << "  | 4. Iksir        (+1)    [" << POT_PRICE << " gold]" << endl;
    cout << "  | 0. Dukkandan Cik" << endl;
    cout << "  +-----------------------------------+" << endl;
    cout << "  Seciminiz: ";
    cin >> choice;
    clearInput();

    switch(choice) {
      case 1:
        if (player->buyAttack())
          cout << "  >> Saldiri gucu artirildi! Kalan bakiye: " << player->getBalance() << endl;
        else
          cout << "  >> Yetersiz bakiye!" << endl;
        break;
      case 2:
        if (player->buyArmorAbsorb())
          cout << "  >> Zirh absorb artirildi! Kalan bakiye: " << player->getBalance() << endl;
        else
          cout << "  >> Yetersiz bakiye!" << endl;
        break;
      case 3:
        if (player->buyArmorHealt())
          cout << "  >> Zirh cani artirildi! Kalan bakiye: " << player->getBalance() << endl;
        else
          cout << "  >> Yetersiz bakiye!" << endl;
        break;
      case 4:
        if (player->buyPot())
          cout << "  >> Iksir satin alindi! Kalan bakiye: " << player->getBalance() << endl;
        else
          cout << "  >> Yetersiz bakiye!" << endl;
        break;
      case 0:
        cout << "  Dukkandan cikiliyor..." << endl;
        break;
      default:
        cout << "  Gecersiz secim!" << endl;
    }
  } while(choice != 0);
}

int main() {
  srand(time(0));

  Player* player1 = nullptr;
  Player* player2 = nullptr;
  bool playersCreated = false;
  int choice;

  cout << "\n  ************************************" << endl;
  cout << "  *    ARENA TURNUVA OYUNUNA         *" << endl;
  cout << "  *        HOS GELDINIZ!             *" << endl;
  cout << "  ************************************" << endl;

  do {
    showMainMenu();
    cin >> choice;
    clearInput();

    switch(choice) {

      // --- 1. Oyunculari Olustur ---
      case 1: {
        if (playersCreated) {
          cout << "  Oyuncular zaten olusturuldu!" << endl;
          break;
        }
        string name1, name2;
        cout << "\n  1. Oyuncu ismi: ";
        getline(cin, name1);
        cout << "  2. Oyuncu ismi: ";
        getline(cin, name2);

        player1 = new Player(name1);
        player2 = new Player(name2);
        player1->setCoordinate();
        player2->setCoordinate();
        playersCreated = true;

        cout << "\n  >> Oyuncular olusturuldu!" << endl;
        cout << "  >> " << name1 << " ve " << name2 << " arenaya hazir." << endl;
        break;
      }

      // --- 2. Sinif Sec ---
      case 2: {
        if (!playersCreated) {
          cout << "  Once oyunculari olusturun! (Secim 1)" << endl;
          break;
        }
        cout << "\n  --- " << player1->getName() << " icin sinif secimi ---" << endl;
        player1->setPlayerType(selectType());
        cout << "  >> " << player1->getName() << " sinifi: " << player1->typeToString() << endl;

        cout << "\n  --- " << player2->getName() << " icin sinif secimi ---" << endl;
        player2->setPlayerType(selectType());
        cout << "  >> " << player2->getName() << " sinifi: " << player2->typeToString() << endl;
        break;
      }

      // --- 3. Dukkan ---
      case 3: {
        if (!playersCreated) {
          cout << "  Once oyunculari olusturun! (Secim 1)" << endl;
          break;
        }
        int shopChoice;
        cout << "\n  Hangi oyuncu alisveris yapacak?" << endl;
        cout << "  1. " << player1->getName() << endl;
        cout << "  2. " << player2->getName() << endl;
        cout << "  Seciminiz: ";
        cin >> shopChoice;
        clearInput();

        if (shopChoice == 1) showShopMenu(player1);
        else if (shopChoice == 2) showShopMenu(player2);
        else cout << "  Gecersiz secim!" << endl;
        break;
      }

      // --- 4. Durum Goruntule ---
      case 4: {
        if (!playersCreated) {
          cout << "  Once oyunculari olusturun! (Secim 1)" << endl;
          break;
        }
        player1->showStatus();
        player2->showStatus();
        break;
      }

      // --- 5. Envanter Goruntule ---
      case 5: {
        if (!playersCreated) {
          cout << "  Once oyunculari olusturun! (Secim 1)" << endl;
          break;
        }
        player1->showInventory();
        player2->showInventory();
        break;
      }

      // --- 6. Turnuva Baslat ---
      case 6: {
        if (!playersCreated) {
          cout << "  Once oyunculari olusturun! (Secim 1)" << endl;
          break;
        }
        if (player1->getPlayerType() == NON || player2->getPlayerType() == NON) {
          cout << "  Her iki oyuncu icin de sinif secimi yapilmalidir! (Secim 2)" << endl;
          break;
        }
        if (player1->getInventory().ATTACK == 0 || player2->getInventory().ATTACK == 0) {
          cout << "  Uyari: Oyunculardan birinin saldiri gucu 0! Dukkandan ekipman alin. (Secim 3)" << endl;
          break;
        }

        Tournament tournament(player1, player2);
        tournament.startTournament();
        break;
      }

      // --- 0. Cikis ---
      case 0:
        cout << "\n  Oyundan cikiliyor... Iyi gunler!" << endl;
        break;

      default:
        cout << "  Gecersiz secim! Tekrar deneyin." << endl;
    }

  } while(choice != 0);

  // Bellek temizligi
  if (player1) delete player1;
  if (player2) delete player2;

  return 0;
}
