#pragma once
#include "Utils.h"
#include <vector>
#include <string>
#include <algorithm>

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
            {"Heavy Attack", "Powerful strike", 5, 15, 25, 0, false, 0, false, "", 0},
            {"Focus", "Recover sanity", 4, 0, 0, 0, true, 15, false, "", 0},
            {"Dodge", "Try to avoid next attack", 4, 0, 0, 0, false, 0, true, "tempo", 2},
            {"Psychic Strike", "Damage sanity", 4, 8, 15, 10, false, 0, false, "", 0}
        };

        // Пересчёт здоровья и рассудка на основе характеристик
        maxHealth = 50 + endurance * 2;
        health = maxHealth;
        maxSanity = 40 + volition * 3;
        sanity = maxSanity;
        strength = 5 + ratio * 2;
    }

    void AddItem(string name, string desc, int type, int val = 0) {
        inventory.push_back({ name, desc, type, val });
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
        clues.push_back({ text, location, false });
        while (clues.size() > 3) {
            clues.erase(clues.begin());
        }
    }

    void Heal(int amount) {
        health = min(health + amount, maxHealth);
    }

    void RestoreSanity(int amount) {
        sanity = min(sanity + amount, maxSanity);
    }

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
        cout << "+=================================================================+\n";
        GotoXY(0, 1);
        cout << "|  HP: " << health << "/" << maxHealth << "  |  SAN: " << sanity << "/" << maxSanity;
        cout << "  |  Tempo: " << tempo << "  |  Ratio: " << ratio;
        cout << "  |  Nus: " << nus << "                                     |\n";
        GotoXY(0, 2);
        cout << "|  Endurance: " << endurance << "  |  Charm: " << charm;
        cout << "  |  Volition: " << volition << "  |  Composure: " << composure;
        cout << "  |  Money: " << money << "                    |\n";
        GotoXY(0, 3);
        cout << "|                                 [C] Inventory  [V] Merchant    |\n";
        GotoXY(0, 4);
        cout << "+=================================================================+\n";
    }

    void ShowClues() {
        SetColor(WHITE);
        GotoXY(62, 6);
        cout << "+====================+\n";
        GotoXY(62, 7);
        cout << "|    LATEST CLUES    |\n";
        for (int i = 0; i < 3; i++) {
            GotoXY(62, 8 + i);
            cout << "| ";
            if (i < clues.size()) {
                string clue = clues[clues.size() - 1 - i].text;
                if (clue.length() > 18) clue = clue.substr(0, 15) + "...";
                cout << clue;
                for (int j = clue.length(); j < 18; j++) cout << " ";
            }
            else {
                cout << "                  ";
            }
            cout << " |\n";
        }
        GotoXY(62, 11);
        cout << "+====================+\n";
    }

    void ShowInventory() {
        ClearScreen();
        SetColor(WHITE);
        cout << "\n\n========== INVENTORY ==========\n\n";
        if (inventory.empty()) {
            cout << "  Empty...\n";
        }
        else {
            for (int i = 0; i < inventory.size(); i++) {
                cout << "  " << i + 1 << ". " << inventory[i].name << " - " << inventory[i].description << "\n";
            }
        }
        cout << "\n\n  Press any key to exit...";
        _getch();
    }
};