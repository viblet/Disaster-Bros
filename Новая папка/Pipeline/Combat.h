#pragma once
#include "GameState.h"

struct Enemy {
    string name;
    string ascii;
    int color;
    int health;
    int damage;
    int sanityDamage;
    int rewardMoney;
    string rewardItem;
};

class CombatSystem {
public:
    static bool StartCombat(GameState& game, Enemy enemy) {
        ClearScreen();

        SetColor(enemy.color);
        cout << "\n\n" << enemy.ascii << "\n\n";

        SetColor(WHITE);
        cout << "===========================================\n";
        cout << "  ВРАГ: " << enemy.name << "  HP: " << enemy.health << "\n";
        cout << "===========================================\n\n";

        int enemyCurrentHp = enemy.health;

        while (game.health > 0 && enemyCurrentHp > 0) {
            SetColor(WHITE);
            cout << "  Ваше HP: " << game.health << "/" << game.maxHealth << "  |  HP врага: " << enemyCurrentHp << "\n\n";
            cout << "  [1] Атаковать  [2] Уклониться  [3] Использовать предмет\n";
            cout << "  > ";

            int choice;
            cin >> choice;

            if (choice == 1) {
                int damage = rand() % game.strength + 5;
                enemyCurrentHp -= damage;
                SetColor(WHITE);
                cout << "\n  [Вы нанесли " << damage << " урона!]\n";

                if (enemyCurrentHp > 0) {
                    int enemyDamage = rand() % enemy.damage + 5;
                    game.TakeDamage(enemyDamage);
                    cout << "  [" << enemy.name << " нанес " << enemyDamage << " урона!]\n";

                    if (rand() % 100 < 30) {
                        game.LoseSanity(enemy.sanityDamage);
                        cout << "  [Вы теряете " << enemy.sanityDamage << " рассудка!]\n";
                    }
                }
            }
            else if (choice == 2) {
                if (rand() % 100 < game.luck * 5) {
                    SetColor(WHITE);
                    cout << "\n  [Вы уклонились от атаки!]\n";
                }
                else {
                    int enemyDamage = rand() % enemy.damage + 5;
                    game.TakeDamage(enemyDamage);
                    SetColor(WHITE);
                    cout << "\n  [Уклонение не удалось! " << enemy.name << " нанес " << enemyDamage << " урона!]\n";
                }
            }
            else if (choice == 3) {
                if (!game.inventory.empty()) {
                    SetColor(WHITE);
                    cout << "\n  [Вы использовали лечебный предмет +20 HP]\n";
                    game.Heal(20);
                    game.inventory.erase(game.inventory.begin());
                }
                else {
                    SetColor(WHITE);
                    cout << "\n  [У вас нет предметов для использования!]\n";
                }
            }

            Sleep(1000);
            cout << "\n";
        }

        if (enemyCurrentHp <= 0) {
            SetColor(WHITE);
            cout << "\n===========================================\n";
            cout << "  ПОБЕДА!\n";
            cout << "  +" << enemy.rewardMoney << " денег";
            if (!enemy.rewardItem.empty()) cout << " и предмет: " << enemy.rewardItem;
            cout << "\n===========================================\n";

            game.money += enemy.rewardMoney;
            if (!enemy.rewardItem.empty()) {
                game.AddItem(enemy.rewardItem, "Найден у врага", 0);
            }

            Sleep(1500);
            return true;
        }
        else {
            SetColor(WHITE);
            cout << "\n===========================================\n";
            cout << "  ВЫ ПОВЕРЖЕНЫ... ИГРА ОКОНЧЕНА\n";
            cout << "===========================================\n";
            Sleep(2000);
            return false;
        }
    }
};