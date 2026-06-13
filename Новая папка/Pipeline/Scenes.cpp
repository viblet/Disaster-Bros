#include "Scenes.h"

bool DungeonLevel::Run(GameState& game) {
    currentRoom = 0;
    while (currentRoom < (int)rooms.size() && game.health > 0 && game.sanity > 0) {
        ClearScreen();

        SetColor(WHITE);
        cout << "\n+==========================================================+\n";
        cout << "|  " << locationName << " - Room " << (currentRoom + 1) << "/" << (int)rooms.size() << "                                                  |\n";
        cout << "+==========================================================+\n\n";

        cout << rooms[currentRoom].description << "\n\n";

        if (rooms[currentRoom].hasCombat) {
            if (!CombatSystem::StartCombat(game, rooms[currentRoom].combatEnemy)) {
                return false;
            }
            currentRoom++;
            continue;
        }

        for (int i = 0; i < (int)rooms[currentRoom].choices.size(); i++) {
            cout << "  [" << i + 1 << "] " << rooms[currentRoom].choices[i].text << "\n";
        }
        cout << "\n  > ";

        int choice;
        cin >> choice;

        if (choice >= 1 && choice <= (int)rooms[currentRoom].choices.size()) {
            ClearScreen();
            SetColor(WHITE);
            cout << "\n\n  " << rooms[currentRoom].choices[choice - 1].resultText << "\n\n";
            rooms[currentRoom].choices[choice - 1].effect(game);
            Sleep(1500);
        }

        currentRoom++;
    }

    if (game.health <= 0 || game.sanity <= 0) return false;

    ClearScreen();
    SetColor(WHITE);
    cout << "\n\n+==========================================================+\n";
    cout << "|                    LEVEL COMPLETE!                       |\n";
    cout << "+==========================================================+\n";
    cout << "\n  You received a clue!\n";

    game.AddClue("Something found in " + locationName, locationName);
    game.Heal(10);
    game.RestoreSanity(5);

    Sleep(2000);
    return true;
}

DungeonLevel CreateSchoolLevel(GameState& game) {
    DungeonLevel level("SCHOOL", 3);

    RoomEvent room1;
    room1.description = "You enter an empty classroom. Strange symbols on the board. An old desk stands in the corner, footsteps echo from the hallway.";
    room1.choices = {
        {"Search the desk", [](GameState& g) {
            g.AddItem("Old Diary", "Strange ritual notes", 0);
            g.AddClue("The diary says: 'They come from the school basement'", "School");
            g.RestoreSanity(5);
        }, "You find an old diary under the desk. It describes some rituals..."},

        {"Go to the hallway", [](GameState& g) {
            g.TakeDamage(5);
            g.AddClue("School hallway leads to abandoned wing", "School");
        }, "A shadow attacks you in the hallway! You take 5 damage but notice a sign to the abandoned wing..."}
    };
    level.SetRoom(0, room1);

    RoomEvent room2;
    room2.description = "Suddenly, a POSSESSED STUDENT emerges from the darkness!";
    room2.hasCombat = true;

    // Создаём способности для врага
    vector<Ability> enemyAbilities = {
        {"Claw Swipe", "Sharp claws attack", 3, 8, 15, 5, false, 0, false, "", 0},
        {"Insane Scream", "Damages sanity", 2, 0, 0, 10, false, 0, false, "", 0}
    };

    Enemy possessedStudent;
    possessedStudent.name = "Possessed Student";
    possessedStudent.ascii = "    ████████\n   ██░░░░░░██\n  ██░░████░░██\n  ██░░██░░░░██\n   ██░░██████\n    ████████\n      ██\n      ██";
    possessedStudent.color = GREEN;
    possessedStudent.health = 30;
    possessedStudent.maxHealth = 30;
    possessedStudent.tempo = 12;
    possessedStudent.damage = 8;
    possessedStudent.sanityDamage = 10;
    possessedStudent.rewardMoney = 50;
    possessedStudent.rewardItem = "Silver Key";
    possessedStudent.abilities = enemyAbilities;

    room2.combatEnemy = possessedStudent;
    level.SetRoom(1, room2);

    RoomEvent room3;
    room3.description = "You are in the principal's office. On the desk lie an open book and a strange amulet.";
    room3.choices = {
        {"Take the amulet", [](GameState& g) {
            g.AddItem("Protective Amulet", "Protects from dark forces", 2);
            g.luck += 2;
        }, "The amulet glows warmly. You feel protected (+2 luck)"},

        {"Read the book", [](GameState& g) {
            g.intelligence += 1;
            g.AddClue("The ritual must be performed at midnight", "School");
            g.RestoreSanity(10);
        }, "The book contains ancient knowledge. Your intelligence increases (+1)"}
    };
    level.SetRoom(2, room3);

    return level;
}

DungeonLevel CreateChurchLevel(GameState& game) {
    DungeonLevel level("CHURCH", 2);

    RoomEvent room1;
    room1.description = "Silence in the church is broken only by dripping water. Statues of saints seem to watch you.";
    room1.choices = {
        {"Pray", [](GameState& g) {
            g.RestoreSanity(15);
            g.Heal(5);
        }, "Prayer brings peace. +15 sanity, +5 health"},

        {"Search the altar", [](GameState& g) {
            g.AddItem("Holy Water", "Helps against evil", 1);
            g.AddClue("Holy water can open a secret door", "Church");
        }, "Behind the altar you find a vial of holy water!"}
    };
    level.SetRoom(0, room1);

    RoomEvent room2;
    room2.description = "Strange chanting comes from the church basement...";
    room2.hasCombat = true;

    vector<Ability> enemyAbilities = {
        {"Shadow Bolt", "Dark magic attack", 4, 12, 20, 8, false, 0, false, "", 0},
        {"Curse", "Damages sanity over time", 3, 0, 0, 15, false, 0, false, "", 0}
    };

    Enemy shadowPriest;
    shadowPriest.name = "Shadow Priest";
    shadowPriest.ascii = "     /\\___/\\\n    (  o o  )\n    (  =^=  )\n     (_____)\n    /     \\\n   //     \\\\\n  //       \\\\";
    shadowPriest.color = PURPLE;
    shadowPriest.health = 40;
    shadowPriest.maxHealth = 40;
    shadowPriest.tempo = 15;
    shadowPriest.damage = 10;
    shadowPriest.sanityDamage = 15;
    shadowPriest.rewardMoney = 75;
    shadowPriest.rewardItem = "Dark Grimoire";
    shadowPriest.abilities = enemyAbilities;

    room2.combatEnemy = shadowPriest;
    level.SetRoom(1, room2);

    return level;
}

DungeonLevel CreateHospitalLevel(GameState& game) {
    DungeonLevel level("HOSPITAL", 2);

    RoomEvent room1;
    room1.description = "Empty hospital corridors. Strange moans in the distance. The air smells of medicine and something rotten.";
    room1.choices = {
        {"Enter the ward", [](GameState& g) {
            g.AddItem("First Aid Kit", "Restores 30 HP", 1);
            g.Heal(10);
        }, "In the ward you find a first aid kit and use the bandages (+10 HP)"},

        {"Find the nurse", [](GameState& g) {
            g.AddClue("The nurse said: 'They are afraid of light'", "Hospital");
            g.RestoreSanity(5);
        }, "The nurse gives you useful advice and calms you (+5 sanity)"}
    };
    level.SetRoom(0, room1);

    RoomEvent room2;
    room2.description = "A deranged patient grabs your leg!";
    room2.hasCombat = true;

    vector<Ability> enemyAbilities = {
        {"Surgical Saw", "Brutal attack", 4, 10, 18, 5, false, 0, false, "", 0},
        {"Delirious Rant", "Confuses and damages sanity", 3, 0, 0, 12, false, 0, false, "", 0}
    };

    Enemy derangedPatient;
    derangedPatient.name = "Deranged Patient";
    derangedPatient.ascii = "    ░░░░░░░\n   ░███████░\n   ░█░░░░░█░\n   ░█░███░█░\n   ░░░████░\n    ░░░░░░\n      ██\n     ████";
    derangedPatient.color = RED;
    derangedPatient.health = 25;
    derangedPatient.maxHealth = 25;
    derangedPatient.tempo = 10;
    derangedPatient.damage = 7;
    derangedPatient.sanityDamage = 12;
    derangedPatient.rewardMoney = 40;
    derangedPatient.rewardItem = "Sedative";
    derangedPatient.abilities = enemyAbilities;

    room2.combatEnemy = derangedPatient;
    level.SetRoom(1, room2);

    return level;
}