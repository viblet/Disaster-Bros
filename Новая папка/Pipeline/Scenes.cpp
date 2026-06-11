#include "Scenes.h"

bool DungeonLevel::Run(GameState& game) {
    currentRoom = 0;
    while (currentRoom < rooms.size() && game.health > 0 && game.sanity > 0) {
        ClearScreen();

        SetColor(WHITE);
        cout << "\n============================================================\n";
        cout << "  " << locationName << " - Комната " << (currentRoom + 1) << "/" << rooms.size() << "\n";
        cout << "============================================================\n\n";

        cout << rooms[currentRoom].description << "\n\n";

        if (rooms[currentRoom].hasCombat) {
            if (!CombatSystem::StartCombat(game, rooms[currentRoom].combatEnemy)) {
                return false;
            }
            currentRoom++;
            continue;
        }

        for (int i = 0; i < rooms[currentRoom].choices.size(); i++) {
            cout << "  [" << i + 1 << "] " << rooms[currentRoom].choices[i].text << "\n";
        }
        cout << "\n  > ";

        int choice;
        cin >> choice;

        if (choice >= 1 && choice <= rooms[currentRoom].choices.size()) {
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
    cout << "\n\n============================================================\n";
    cout << "              УРОВЕНЬ ПРОЙДЕН!\n";
    cout << "============================================================\n";
    cout << "\n  Вы получили улику!\n";

    game.AddClue("Что-то найдено в " + locationName, locationName);
    game.Heal(10);
    game.RestoreSanity(5);

    Sleep(2000);
    return true;
}

DungeonLevel CreateSchoolLevel(GameState& game) {
    DungeonLevel level("ШКОЛА", 3);

    RoomEvent room1;
    room1.description = "Вы входите в пустой класс. На доске странные символы. В углу стоит старая парта, а из коридора слышны шаги.";
    room1.choices = {
        {"Осмотреть парту", [](GameState& g) {
            g.AddItem("Старый дневник", "Странные записи о ритуалах", 0);
            g.AddClue("В дневнике написано: 'Они приходят из подвала школы'", "Школа");
            g.RestoreSanity(5);
        }, "Вы находите старый дневник под партой. В нём описаны какие-то ритуалы..."},

        {"Выйти в коридор", [](GameState& g) {
            g.TakeDamage(5);
            g.AddClue("Коридор школы ведёт в заброшенное крыло", "Школа");
        }, "В коридоре на вас набрасывается тень! Вы получаете 5 урона, но замечаете указатель в заброшенное крыло..."}
    };
    level.SetRoom(0, room1);

    RoomEvent room2;
    room2.description = "Внезапно из темноты появляется ОДЕРЖИМЫЙ УЧЕНИК!";
    room2.hasCombat = true;
    room2.combatEnemy = { "Одержимый ученик",
                        "    ████████\n"
                        "   ██░░░░░░██\n"
                        "  ██░░████░░██\n"
                        "  ██░░██░░░░██\n"
                        "   ██░░██████\n"
                        "    ████████\n"
                        "      ██\n"
                        "      ██",
                        GREEN, 30, 8, 10, 50, "Серебряный ключ" };
    level.SetRoom(1, room2);

    RoomEvent room3;
    room3.description = "Вы в кабинете директора. На столе лежит раскрытая книга и странный амулет.";
    room3.choices = {
        {"Взять амулет", [](GameState& g) {
            g.AddItem("Защитный амулет", "Защищает от темных сил", 2);
            g.luck += 2;
        }, "Амулет светится теплом. Вы чувствуете защиту (+2 к удаче)"},

        {"Прочитать книгу", [](GameState& g) {
            g.intelligence += 1;
            g.AddClue("Ритуал нужно проводить в полночь", "Школа");
            g.RestoreSanity(10);
        }, "Книга содержит древние знания. Ваш интеллект повышается (+1)"}
    };
    level.SetRoom(2, room3);

    return level;
}

DungeonLevel CreateChurchLevel(GameState& game) {
    DungeonLevel level("ЦЕРКОВЬ", 2);

    RoomEvent room1;
    room1.description = "Тишина церкви нарушается лишь каплями воды. Статуи святых, кажется, следят за вами.";
    room1.choices = {
        {"Помолиться", [](GameState& g) {
            g.RestoreSanity(15);
            g.Heal(5);
        }, "Молитва приносит покой. +15 рассудка, +5 здоровья"},

        {"Обыскать алтарь", [](GameState& g) {
            g.AddItem("Святая вода", "Помогает против нечисти", 1);
            g.AddClue("Святая вода может открыть тайную дверь", "Церковь");
        }, "За алтарем вы находите флакон со святой водой!"}
    };
    level.SetRoom(0, room1);

    RoomEvent room2;
    room2.description = "Из подвала церкви доносится странное пение...";
    room2.hasCombat = true;
    room2.combatEnemy = { "Теневой жрец",
                        "     /\\___/\\\n"
                        "    (  o o  )\n"
                        "    (  =^=  )\n"
                        "     (_____)\n"
                        "    /     \\\n"
                        "   //     \\\\\n"
                        "  //       \\\\",
                        PURPLE, 40, 10, 15, 75, "Тёмный гримуар" };
    level.SetRoom(1, room2);

    return level;
}

DungeonLevel CreateHospitalLevel(GameState& game) {
    DungeonLevel level("БОЛЬНИЦА", 2);

    RoomEvent room1;
    room1.description = "Пустые коридоры больницы. Издалека слышны странные стоны. В воздухе пахнет лекарствами и чем-то гнилым.";
    room1.choices = {
        {"Зайти в палату", [](GameState& g) {
            g.AddItem("Аптечка", "Восстанавливает 30 HP", 1);
            g.Heal(10);
        }, "В палате вы находите аптечку и используете бинты (+10 HP)"},

        {"Пойти к медсестре", [](GameState& g) {
            g.AddClue("Медсестра сказала: 'Они боятся света'", "Больница");
            g.RestoreSanity(5);
        }, "Медсестра даёт вам полезный совет и успокаивает (+5 рассудка)"}
    };
    level.SetRoom(0, room1);

    RoomEvent room2;
    room2.description = "Вас хватает за ногу безумный пациент!";
    room2.hasCombat = true;
    room2.combatEnemy = { "Безумный пациент",
                        "    ░░░░░░░\n"
                        "   ░███████░\n"
                        "   ░█░░░░░█░\n"
                        "   ░█░███░█░\n"
                        "   ░░░████░\n"
                        "    ░░░░░░\n"
                        "      ██\n"
                        "     ████",
                        RED, 25, 7, 12, 40, "Успокоительное" };
    level.SetRoom(1, room2);

    return level;
}