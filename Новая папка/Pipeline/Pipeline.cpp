#include "Scenes.h"
#include <map>
#include <functional>

struct Building {
    string name;
    int x1, y1, x2, y2;
    function<DungeonLevel(GameState&)> getLevel;
};

int main() {
    srand((unsigned int)time(NULL));

    // Настраиваем русскую консоль
    SetRussianConsole();
    HideCursor();

    GameState game;

    vector<Building> buildings = {
        {"SCHOOL", 8, 6, 18, 9, CreateSchoolLevel},
        {"CHURCH", 25, 6, 35, 9, CreateChurchLevel},
        {"HOSPITAL", 8, 11, 18, 14, CreateHospitalLevel},
        {"POLICE", 25, 11, 35, 14, nullptr},
        {"LIBRARY", 8, 16, 18, 19, nullptr},
        {"MORGUE", 25, 16, 35, 19, nullptr}
    };

    while (game.health > 0 && game.sanity > 0) {
        ClearScreen();

        SetColor(WHITE);
        cout << "\n+=================================================================+\n";
        cout << "|                         ARKHAM CITY                              |\n";
        cout << "+=================================================================+\n\n";

        cout << "   +--------+          +--------+\n";
        cout << "   | SCHOOL |          | CHURCH |\n";
        cout << "   +--------+          +--------+\n";
        cout << "       (1)                (2)\n\n";
        cout << "   +--------+          +--------+\n";
        cout << "   |HOSPITAL|          | POLICE |\n";
        cout << "   +--------+          +--------+\n";
        cout << "       (3)                (4)\n\n";
        cout << "   +--------+          +--------+\n";
        cout << "   | LIBRARY|          | MORGUE |\n";
        cout << "   +--------+          +--------+\n";
        cout << "       (5)                (6)\n\n";

        game.ShowStats();
        game.ShowClues();

        SetColor(WHITE);
        cout << "\n  Choose building (1-6) or press C/V:\n";
        cout << "  > ";

        char input = _getch();

        if (input == KEY_c || input == KEY_C) {
            game.ShowInventory();
            continue;
        }

        if (input == KEY_v || input == KEY_V) {
            ClearScreen();
            SetColor(WHITE);
            cout << "\n\n  Merchant will come later...\n";
            Sleep(1000);
            continue;
        }

        int buildingChoice = input - '0';

        if (buildingChoice >= 1 && buildingChoice <= 6) {
            if (buildings[buildingChoice - 1].getLevel) {
                DungeonLevel level = buildings[buildingChoice - 1].getLevel(game);
                if (!level.Run(game)) {
                    break;
                }
            }
            else {
                SetColor(WHITE);
                cout << "\n  This location is not open yet...\n";
                Sleep(1000);
            }
        }
    }

    ClearScreen();
    SetColor(WHITE);
    cout << "\n\n\n+=================================================================+\n";
    cout << "|                      GAME OVER                                    |\n";
    cout << "+=================================================================+\n\n";

    return 0;
}