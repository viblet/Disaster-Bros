#pragma once
#include <algorithm>
#include <string>
#include <vector>

#include "Utils.h"

using namespace std;

// Определяем Ability ТОЛЬКО ЗДЕСЬ
struct Ability {
  string name;
  string description;
  int timeCost;
  int minDamage;
  int maxDamage;
  int sanityDamage;
  bool isHeal;
  int healAmount;
  bool isBuff;
  string buffStat;
  int buffAmount;
};

struct Clue {
  string text;
  string location;
  bool used;
};

struct Item {
  string name;
  string description;
  int type;
  int value;
};

class GameState {
 public:
  string name = "Investigator";

  // 7 характеристик героя
  int endurance = 50;
  int tempo = 10;
  int ratio = 10;
  int nus = 5;
  int charm = 5;
  int volition = 10;
  int composure = 10;

  // Производные характеристики
  int health = 100;
  int maxHealth = 100;
  int sanity = 100;
  int maxSanity = 100;
  int strength = 10;
  int intelligence = 10;
  int perception = 10;
  int luck = 10;
  int money = 100;

  vector<Item> inventory;
  vector<Clue> clues;
  vector<Ability> abilities;
  map<string, bool> locationsVisited;
  int currentLevelRoom = 0;
  int maxRooms = 5;
  string currentLocation = "";

  GameState() {
    // Инициализация способностей игрока
    abilities = {
        {"Light Attack", "Quick jab", 3, 5, 12, 0, false, 0, false, "", 0},
        {"Heavy Attack", "Powerful strike", 5, 15, 25, 0, false, 0, false, "",
         0},
        {"Focus", "Recover sanity", 4, 0, 0, 0, true, 15, false, "", 0},
        {"Dodge", "Try to avoid next attack", 4, 0, 0, 0, false, 0, true,
         "tempo", 2},
        {"Psychic Strike", "Damage sanity", 4, 8, 15, 10, false, 0, false, "",
         0}};

    // Пересчёт здоровья и рассудка на основе характеристик
    maxHealth = 50 + endurance * 2;
    health = maxHealth;
    maxSanity = 40 + volition * 3;
    sanity = maxSanity;
    strength = 5 + ratio * 2;
  }

  void AddItem(string name, string desc, int type, int val = 0) {
    inventory.push_back({name, desc, type, val});
  }

  void RemoveItem(string name) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
      if (it->name == name) {
        inventory.erase(it);
        break;
      }
    }
  }

  void AddClue(string text, string location) {
    clues.push_back({text, location, false});
    while (clues.size() > 5) {  // храним до 5
      clues.erase(clues.begin());
    }
  }

  void Heal(int amount) { health = min(health + amount, maxHealth); }

  void RestoreSanity(int amount) { sanity = min(sanity + amount, maxSanity); }

  void TakeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0;
  }

  void LoseSanity(int amount) {
    sanity -= amount;
    if (sanity < 0) sanity = 0;
  }

  void ShowStats() {
    SetColor(WHITE);
    GotoXY(0, 0);
    cout << "+================================================================="
            "+\n";
    GotoXY(0, 1);
    cout << "|  HP: " << health << "/" << maxHealth << "  |  SAN: " << sanity
         << "/" << maxSanity;
    cout << "  |  Tempo: " << tempo << "  |  Ratio: " << ratio;
    cout << "  |  Nus: " << nus << "                                     |\n";
    GotoXY(0, 2);
    cout << "|  Endurance: " << endurance << "  |  Charm: " << charm;
    cout << "  |  Volition: " << volition << "  |  Composure: " << composure;
    cout << "  |  Money: " << money << "                    |\n";
    GotoXY(0, 3);
    cout << "|                                 [C] Inventory  [V] Merchant    "
            "|\n";
    GotoXY(0, 4);
    cout << "+================================================================="
            "+\n";
  }

  void ShowClues() {
    SetColor(WHITE);

    int maxShow = min((int)clues.size(), 5);

    // Минимальная ширина под заголовок "LATEST CLUES" = 12
    int maxLen = 12;
    for (int i = 0; i < maxShow; i++) {
      string clue = clues[clues.size() - 1 - i].text;
      if ((int)clue.length() > maxLen) maxLen = (int)clue.length();
    }
    if (maxLen > 50) maxLen = 50;

    // border — ровно maxLen символов '='
    string border(maxLen, '=');

    string title = "LATEST CLUES";
    int titlePad = (maxLen - (int)title.length()) / 2;
    string titleLeft(titlePad, ' ');
    string titleRight(maxLen - (int)title.length() - titlePad, ' ');

    int col = 62;
    int row = 6;

    GotoXY(col, row++);
    cout << "+=" << border << "=+";

    GotoXY(col, row++);
    cout << "|  " << titleLeft << title << titleRight << "  |";

    int displayCount = (maxShow == 0) ? 3 : maxShow;
    for (int i = 0; i < displayCount; i++) {
      GotoXY(col, row++);
      cout << "|  ";
      if (i < (int)clues.size()) {
        string clue = clues[clues.size() - 1 - i].text;
        if ((int)clue.length() > maxLen)
          clue = clue.substr(0, maxLen - 3) + "...";
        cout << clue;
        for (int j = (int)clue.length(); j < maxLen; j++) cout << " ";
      } else {
        for (int j = 0; j < maxLen; j++) cout << " ";
      }
      cout << "  |";
    }

    GotoXY(col, row);
    cout << "+=" << border << "=+";
  }

  void ShowInventory() {
    ClearScreen();
    SetColor(WHITE);
    cout << "\n\n========== INVENTORY ==========\n\n";
    if (inventory.empty()) {
      cout << "  Empty...\n";
    } else {
      for (int i = 0; i < inventory.size(); i++) {
        cout << "  " << i + 1 << ". " << inventory[i].name << " - "
             << inventory[i].description << "\n";
      }
    }
    cout << "\n\n  Press any key to exit...";
    _getch();
  }
};
