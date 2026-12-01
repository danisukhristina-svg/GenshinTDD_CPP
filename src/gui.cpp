
#define UNICODE
#define _UNICODE

#include <windows.h>

#include "ApiClient.h"
#include "Character.h"
#include "Battle.h"
#include "PortraitCache.h"
#include <gdiplus.h>

#include <string>
#include <sstream>
#include <memory>
#include <vector>
#include <exception>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

HWND outputBox, inputBox, characterList;

Character player;
bool hasCharacter = false;

std::unique_ptr<Battle> battle;
ApiClient api;
PortraitCache portraitCache;

// Перетворення UTF-8 у wide string
std::wstring toWide(const std::string& text) {
    if (text.empty()) return L"";

    int size = MultiByteToWideChar(
        CP_UTF8, 0, text.c_str(), -1, nullptr, 0
    );

    std::wstring result(size, L'\0');

    MultiByteToWideChar(
        CP_UTF8, 0, text.c_str(), -1, &result[0], size
    );

    result.pop_back();
    return result;
}

// Перетворення wide string у UTF-8
std::string toUtf8(const std::wstring& text) {
    if (text.empty()) return "";

    int size = WideCharToMultiByte(
        CP_UTF8, 0, text.c_str(), -1, nullptr, 0, nullptr, nullptr
    );

    std::string result(size, '\0');

    WideCharToMultiByte(
        CP_UTF8, 0, text.c_str(), -1,
        &result[0], size, nullptr, nullptr
    );

    result.pop_back();
    return result;
}

// Виведення повідомлень у вікно
void print(const std::string& text) {
    int length = GetWindowTextLengthW(outputBox);

    SendMessageW(outputBox, EM_SETSEL, length, length);

    std::wstring line = toWide(text + "\r\n");

    SendMessageW(
        outputBox,
        EM_REPLACESEL,
        FALSE,
        (LPARAM)line.c_str()
    );
}

// Завантаження каталогу персонажів
void showCharacterCard(const Character& character);

void showCharacters() {
    SendMessageW(characterList, LB_RESETCONTENT, 0, 0);

    std::vector<std::string> names;

    try {
        names = api.getCharacterNames();
        print("Character catalog loaded from API.");
    }
    catch (...) {
        names = {
            "Amber",
            "Kaeya",
            "Lisa",
            "Barbara",
            "Xiangling",
            "Noelle",
            "Fischl",
            "Sucrose",
            "Bennett",
            "Xingqiu",
            "Chongyun",
            "Ningguang",
            "Beidou",
            "Razor",
            "Jean",
            "Diluc",
            "Mona",
            "Keqing",
            "Qiqi",
            "Venti",
            "Klee",
            "Zhongli",
            "Tartaglia",
            "Ganyu",
            "Xiao",
            "Hu Tao",
            "Eula",
            "Ayaka",
            "Yoimiya",
            "Raiden Shogun",
            "Kokomi",
            "Itto",
            "Yelan",
            "Nahida",
            "Alhaitham",
            "Furina",
            "Neuvillette"
        };

        print("API unavailable. Loaded local character catalog.");
    }

    for (const auto& name : names) {
        std::wstring wideName = toWide(name);

        SendMessageW(
            characterList,
            LB_ADDSTRING,
            0,
            (LPARAM)wideName.c_str()
        );
    }
}

// Обробка ігрових команд
void executeCommand(const std::string& command) {
    std::istringstream input(command);

    std::string action;
    input >> action;

    if (action == "create") {
        std::string name;
        std::getline(input >> std::ws, name);

        if (name.empty()) {
            print("Enter character name.");
            return;
        }

        player = Character(name);
        hasCharacter = true;
        battle.reset();

        print("Character created: " + name);
    }

    else if (action == "battle") {
        if (!hasCharacter) {
            print("Create a character first.");
            return;
        }

        std::string enemyName;
        std::getline(input >> std::ws, enemyName);

        if (enemyName.empty()) {
            enemyName = "Hilichurl";
        }

        battle = std::make_unique<Battle>(
            player,
            Character(enemyName)
        );

        print("Battle started!");
        print(battle->getStatus());
    }

    else if (action == "attack") {
        if (!battle) {
            print("Start a battle first.");
            return;
        }

        battle->attack();
        print(battle->getStatus());
    }

    else if (action == "status") {
        if (battle) {
            print(battle->getStatus());
        }
        else {
            print("No active battle.");
        }
    }

    else if (action == "history") {
        if (!battle) {
            print("No battle history.");
            return;
        }

        for (const auto& item : battle->getHistory()) {
            print(item);
        }
    }

    else if (action == "show") {
        if (hasCharacter) {
            print(player.toText());
        }
        else {
            print("No character created.");
        }
    }

    else if (action == "equip") {
        if (!hasCharacter) {
            print("Create a character first.");
            return;
        }

        std::string rest;
        std::getline(input >> std::ws, rest);

        auto separator = rest.find('|');

        if (separator == std::string::npos) {
            print("Format: equip Character | Weapon");
            return;
        }

        std::string weaponName = rest.substr(separator + 1);

        auto first = weaponName.find_first_not_of(" \t");

        if (first != std::string::npos) {
            weaponName = weaponName.substr(first);
        }

        Weapon weapon;

        try {
            weapon = api.getWeapon(weaponName);
        }
        catch (...) {
            weapon.name = weaponName;
            print("API unavailable. Using local weapon data.");
        }

        player.equip(weapon);

        print("Weapon equipped: " + weapon.name);
    }

    else if (action == "save") {
        if (!battle) {
            print("Start a battle before saving.");
            return;
        }

        try {
            battle->save("save.json");
            print("Game saved to save.json.");
        }
        catch (const std::exception& e) {
            print(e.what());
        }
    }

    else if (action == "load") {
        try {
            battle = std::make_unique<Battle>(
                Battle::load("save.json")
            );

            player = battle->getPlayerCharacter();
            hasCharacter = true;

            print("Game loaded successfully.");
            print(battle->getStatus());
        }
        catch (const std::exception& e) {
            print(std::string("Load error: ") + e.what());
        }
    }

    else if (action == "help") {
        print(
            "Commands: create, equip, battle, attack, "
            "status, history, show, save, load"
        );
    }

    else if (!action.empty()) {
        print("Unknown command.");
    }
}

// Обробка повідомлень вікна
LRESULT CALLBACK WindowProcedure(
    HWND window,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (message) {

    case WM_CREATE:

        CreateWindowW(
            L"STATIC",
            L"Genshin Impact - Game",
            WS_VISIBLE | WS_CHILD,
            20, 10, 400, 30,
            window, nullptr, nullptr, nullptr
        );

        outputBox = CreateWindowW(
            L"EDIT",
            L"Welcome to Genshin Impact!\r\n"
            L"Type help to see commands.\r\n",
            WS_VISIBLE | WS_CHILD | WS_BORDER |
            ES_MULTILINE | ES_AUTOVSCROLL |
            ES_READONLY | WS_VSCROLL,
            20, 45, 570, 300,
            window, nullptr, nullptr, nullptr
        );

        inputBox = CreateWindowW(
            L"EDIT",
            L"",
            WS_VISIBLE | WS_CHILD |
            WS_BORDER | ES_AUTOHSCROLL,
            20, 360, 400, 30,
            window, nullptr, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON",
            L"Execute",
            WS_VISIBLE | WS_CHILD,
            430, 360, 100, 30,
            window, (HMENU)1, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON",
            L"Save",
            WS_VISIBLE | WS_CHILD,
            20, 405, 100, 30,
            window, (HMENU)2, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON",
            L"Load",
            WS_VISIBLE | WS_CHILD,
            130, 405, 100, 30,
            window, (HMENU)3, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON",
            L"Characters",
            WS_VISIBLE | WS_CHILD,
            240, 405, 120, 30,
            window, (HMENU)4, nullptr, nullptr
        );

        CreateWindowW(
            L"STATIC",
            L"Character catalog (double-click to create):",
            WS_VISIBLE | WS_CHILD,
            620, 45, 300, 25,
            window, nullptr, nullptr, nullptr
        );

        characterList = CreateWindowW(
            L"LISTBOX",
            L"",
            WS_VISIBLE | WS_CHILD |
            WS_BORDER | LBS_NOTIFY | WS_VSCROLL,
            620, 75, 280, 360,
            window, (HMENU)5, nullptr, nullptr
        );

        return 0;

    case WM_COMMAND:

        if (LOWORD(wParam) == 1) {
            int length = GetWindowTextLengthW(inputBox);

            std::wstring text(length + 1, L'\0');

            GetWindowTextW(
                inputBox,
                &text[0],
                length + 1
            );

            text.resize(length);

            SetWindowTextW(inputBox, L"");

            print("> " + toUtf8(text));

            executeCommand(toUtf8(text));
        }

        else if (LOWORD(wParam) == 2) {
            executeCommand("save");
        }

        else if (LOWORD(wParam) == 3) {
            executeCommand("load");
        }

        else if (LOWORD(wParam) == 4) {
            showCharacters();
        }

        else if (
            LOWORD(wParam) == 5 &&
            HIWORD(wParam) == LBN_DBLCLK
        ) {
            int index = (int)SendMessageW(
                characterList,
                LB_GETCURSEL,
                0,
                0
            );

            if (index != LB_ERR) {
                wchar_t name[256]{};

                SendMessageW(
                    characterList,
                    LB_GETTEXT,
                    index,
                    (LPARAM)name
                );

                std::string characterName = toUtf8(name);

                player = Character(characterName);
                hasCharacter = true;
                battle.reset();

                try {
                    player = api.getCharacter(characterName);
                }
                catch (...) {
                    if (characterName == "Amber") {
                        player.vision = "Pyro";
                        player.weaponType = "Bow";
                        player.nation = "Mondstadt";
                        player.rarity = "4";
                        player.affiliation = "Knights of Favonius";
                        player.constellation = "Lepus";
                        player.birthday = "August 10";
                        player.description = "Outrider of the Knights of Favonius.";
                    }
                }

                showCharacterCard(player);
                print("Character selected: " + characterName);
            }
        }

        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(
        window, message, wParam, lParam
    );
}

// Точка входу графічного застосунку
int WINAPI wWinMain(
    HINSTANCE instance,
    HINSTANCE,
    PWSTR,
    int show
) {
    const wchar_t CLASS_NAME[] = L"GenshinGUIWindow";

    WNDCLASSW wc{};

    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    HWND window = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Genshin Impact - GUI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        950,
        510,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!window) {
        return 0;
    }

    ShowWindow(window, show);

    MSG message{};

    while (GetMessageW(&message, nullptr, 0, 0)) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return 0;
}



// Відображення інформаційної картки персонажа
void showCharacterCard(const Character& character) {
    print("========== CHARACTER CARD ==========");
    print("Name: " + character.name);
    print("Vision: " + character.vision);
    print("Weapon: " + character.weaponType);
    print("Nation: " + character.nation);
    print("Rarity: " + character.rarity);
    print("Affiliation: " + character.affiliation);
    print("Constellation: " + character.constellation);
    print("Birthday: " + character.birthday);
    print("Description: " + character.description);

    if (portraitCache.exists(character.name)) {
        print("Portrait: " + portraitCache.getPath(character.name));
    }
    else {
        print("Portrait is not cached yet.");
    }

    print("=====================================");
}




