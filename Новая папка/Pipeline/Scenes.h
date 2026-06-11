#pragma once
#include "GameState.h"
#include "Combat.h"
#include <functional>

using namespace std;

struct Choice {
    string text;
    function<void(GameState&)> effect;
    string resultText;
};

struct RoomEvent {
    string description;
    vector<Choice> choices;
    bool hasCombat = false;
    Enemy combatEnemy;
};

class DungeonLevel {
public:
    string locationName;
    vector<RoomEvent> rooms;
    int currentRoom = 0;

    DungeonLevel(string name, int roomCount) : locationName(name) {
        rooms.resize(roomCount);
    }

    void SetRoom(int index, RoomEvent event) {
        if (index < rooms.size()) rooms[index] = event;
    }

    bool Run(GameState& game);
};

// Объявления функций создания уровней
DungeonLevel CreateSchoolLevel(GameState& game);
DungeonLevel CreateChurchLevel(GameState& game);
DungeonLevel CreateHospitalLevel(GameState& game);