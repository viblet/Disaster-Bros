#pragma once
#include "GameState.h"
#include <vector>
#include <algorithm>

using namespace std;

// Структура Enemy - использует Ability из GameState.h
struct Enemy {
    string name;
    string ascii;
    int color;
    int health;
    int maxHealth;
    int tempo;
    int damage;
    int sanityDamage;
    int rewardMoney;
    string rewardItem;
    vector<Ability> abilities;
};

class CombatSystem {
private:
    static void DisplayBattleUI(GameState& game, Enemy& enemy, int playerTimeLeft, string lastAction, bool playerTurn) {
        ClearScreen();

        // Рисуем врага
        SetColor(enemy.color);
        cout << "\n" << enemy.ascii << "\n\n";

        SetColor(WHITE);
        cout << "+==============================================================================+\n";
        cout << "|  " << enemy.name << " - HP: " << max(0, enemy.health) << "/" << enemy.maxHealth;
        cout << "  |  Enemy Tempo: " << enemy.tempo << "                                      |\n";
        cout << "+==============================================================================+\n\n";

        // Статус игрока
        cout << "  " << game.name << " - HP: " << game.health << "/" << game.maxHealth
            << "  |  Sanity: " << game.sanity << "/" << game.maxSanity
            << "  |  Your Tempo: " << game.tempo << "\n";

        // Временные ячейки игрока
        cout << "\n  Your time cells: [";
        for (int i = 0; i < 10; i++) {
            if (i < playerTimeLeft) {
                if (playerTurn) SetColor(GREEN);
                else SetColor(WHITE);
                cout << "#";
            }
            else {
                SetColor(WHITE);
                cout << ".";
            }
        }
        SetColor(WHITE);
        cout << "] " << playerTimeLeft << "/10\n\n";

        // Лог последнего действия
        if (!lastAction.empty()) {
            SetColor(YELLOW);
            cout << "  > " << lastAction << "\n\n";
            SetColor(WHITE);
        }

        if (playerTurn) {
            // Способности игрока
            cout << "+==============================================================================+\n";
            cout << "|  YOUR ABILITIES: (Current turn - you have " << playerTimeLeft << " time cells)                     |\n";
            cout << "+==============================================================================+\n";
            for (int i = 0; i < game.abilities.size(); i++) {
                cout << "  [" << i + 1 << "] " << game.abilities[i].name;
                for (int j = game.abilities[i].name.length(); j < 15; j++) cout << " ";
                cout << "(" << game.abilities[i].timeCost << " cells) - " << game.abilities[i].description << "\n";
            }
            cout << "\n  [0] End your turn (pass to enemy)\n";
            cout << "\n  > ";
        }
        else {
            cout << "\n  Enemy is thinking...\n";
            cout << "  Press any key to continue...";
        }
    }

    static void EnemyTurn(GameState& game, Enemy& enemy, string& lastAction) {
        // Враг делает одно действие за ход
        Ability chosenAbility = enemy.abilities[rand() % enemy.abilities.size()];

        // Наносим урон игроку
        int damage = rand() % (chosenAbility.maxDamage - chosenAbility.minDamage + 1) + chosenAbility.minDamage;
        game.TakeDamage(damage);

        // Урон по рассудку
        if (chosenAbility.sanityDamage > 0) {
            game.LoseSanity(chosenAbility.sanityDamage);
            lastAction = enemy.name + " used " + chosenAbility.name + "! You take " + to_string(damage) + " damage and lose " + to_string(chosenAbility.sanityDamage) + " sanity!";
        }
        else {
            lastAction = enemy.name + " used " + chosenAbility.name + "! You take " + to_string(damage) + " damage!";
        }
    }

public:
    static bool StartCombat(GameState& game, Enemy enemy) {
        string lastAction = "Combat started!";

        // Копируем здоровье врага
        enemy.maxHealth = enemy.health;
        int enemyCurrentHp = enemy.health;

        // Определяем кто ходит первым
        bool playerTurn = (game.tempo >= enemy.tempo);
        int playerTimeLeft = 10;

        while (game.health > 0 && enemyCurrentHp > 0 && game.sanity > 0) {
            DisplayBattleUI(game, enemy, playerTimeLeft, lastAction, playerTurn);

            if (playerTurn) {
                // ХОД ИГРОКА - он может делать несколько действий подряд
                int choice;
                cin >> choice;

                if (choice == 0) {
                    // Завершить ход
                    playerTurn = false;
                    lastAction = "You ended your turn. Enemy's turn!";
                    Sleep(1000);
                    continue;
                }

                if (choice >= 1 && choice <= game.abilities.size()) {
                    Ability& selected = game.abilities[choice - 1];

                    if (selected.timeCost <= playerTimeLeft) {
                        // Тратим время
                        playerTimeLeft -= selected.timeCost;

                        // Эффект способности
                        if (selected.isHeal) {
                            game.Heal(selected.healAmount);
                            lastAction = "You used " + selected.name + "! Restored " + to_string(selected.healAmount) + " HP!";
                        }
                        else if (selected.isBuff) {
                            if (selected.buffStat == "tempo") {
                                game.tempo += selected.buffAmount;
                                lastAction = "You used " + selected.name + "! Tempo increased by " + to_string(selected.buffAmount) + "!";
                            }
                            else if (selected.buffStat == "strength") {
                                game.strength += selected.buffAmount;
                                lastAction = "You used " + selected.name + "! Strength increased by " + to_string(selected.buffAmount) + "!";
                            }
                        }
                        else {
                            // Атака
                            int damage = rand() % (selected.maxDamage - selected.minDamage + 1) + selected.minDamage;
                            enemyCurrentHp -= damage;
                            enemy.health = enemyCurrentHp;

                            if (selected.sanityDamage > 0) {
                                game.LoseSanity(selected.sanityDamage);
                                lastAction = "You used " + selected.name + "! Dealt " + to_string(damage) + " damage, but lost " + to_string(selected.sanityDamage) + " sanity!";
                            }
                            else {
                                lastAction = "You used " + selected.name + "! Dealt " + to_string(damage) + " damage!";
                            }
                        }

                        // Проверка не умер ли враг
                        if (enemyCurrentHp <= 0) break;

                        // Не выходим из хода игрока, даём возможность сделать ещё действие
                        // Просто обновляем интерфейс
                        DisplayBattleUI(game, enemy, playerTimeLeft, lastAction, playerTurn);
                    }
                    else {
                        lastAction = "Not enough time cells! You need " + to_string(selected.timeCost) + " cells, but have " + to_string(playerTimeLeft) + "!";
                        Sleep(1000);
                    }
                }
            }
            else {
                // ХОД ВРАГА - враг делает одно действие и передаёт ход
                cout << "\n";
                Sleep(1000);
                EnemyTurn(game, enemy, lastAction);
                Sleep(1000);

                // После хода врага - ход переходит к игроку и восстанавливаются ячейки
                playerTurn = true;
                playerTimeLeft = 10;
            }
        }

        // Результат боя
        ClearScreen();

        if (enemyCurrentHp <= 0) {
            SetColor(WHITE);
            cout << "\n\n+==============================================================================+\n";
            cout << "|                              VICTORY!                                         |\n";
            cout << "+==============================================================================+\n";
            cout << "\n  You earned " << enemy.rewardMoney << " money";
            if (!enemy.rewardItem.empty()) cout << " and found: " << enemy.rewardItem;
            cout << "!\n\n";

            game.money += enemy.rewardMoney;
            if (!enemy.rewardItem.empty()) {
                game.AddItem(enemy.rewardItem, "Found on enemy", 0);
            }

            // Небольшое восстановление после боя
            game.RestoreSanity(10);

            Sleep(2000);
            return true;
        }
        else {
            SetColor(WHITE);
            cout << "\n\n+==============================================================================+\n";
            cout << "|                              DEFEAT...                                        |\n";
            cout << "+==============================================================================+\n";
            cout << "\n  You have been defeated...\n\n";
            Sleep(2000);
            return false;
        }
    }
};