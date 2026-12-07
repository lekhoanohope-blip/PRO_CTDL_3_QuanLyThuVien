#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#include "ConsoleUI.h"

#include <cstdio>
#include <cstdlib>
#include <iostream>

using namespace std;

namespace {

constexpr int KEY_ESCAPE = 27;
constexpr int KEY_BACKSPACE = 8;
constexpr int KEY_DELETE_ASCII = 127;
constexpr int KEY_ENTER_CR = 13;
constexpr int KEY_ENTER_LF = 10;
constexpr int KEY_END_OF_INPUT = -1;
constexpr int FIRST_PRINTABLE_CHARACTER = 32;
constexpr int LAST_PRINTABLE_CHARACTER = 126;

constexpr int TITLE_BOX_WIDTH = 50;
constexpr int BOX_BORDER_WIDTH = 2;
constexpr int HALF = 2;
constexpr int CELL_PADDING = 2;
constexpr int MIN_TRUNCATE_WIDTH = 3;
const string LEFT_MARGIN = "  ";
const string ELLIPSIS = "...";
constexpr char BOX_CHARACTER = '*';
constexpr char MASK_CHARACTER = '*';

#ifdef _WIN32
/// Ma tien to cua phim mui ten / F1-F12 khi doc bang _getch().
constexpr int KEY_EXTENDED_PREFIX = 0;
constexpr int KEY_EXTENDED_PREFIX_E0 = 224;
#endif

#ifndef _WIN32
/// Ma mau ANSI tuong ung khi chay tren Linux/macOS (phuc vu phat trien & kiem thu).
const char* toAnsiCode(ConsoleColor color) {
    switch (color) {
        case ConsoleColor::BLACK: return "\033[0;30m";
        case ConsoleColor::BLUE: return "\033[0;34m";
        case ConsoleColor::GREEN: return "\033[0;32m";
        case ConsoleColor::CYAN: return "\033[0;36m";
        case ConsoleColor::RED: return "\033[0;31m";
        case ConsoleColor::MAGENTA: return "\033[0;35m";
        case ConsoleColor::YELLOW: return "\033[0;33m";
        case ConsoleColor::LIGHT_GRAY: return "\033[0;37m";
        case ConsoleColor::GRAY: return "\033[0;90m";
        case ConsoleColor::LIGHT_BLUE: return "\033[0;94m";
        case ConsoleColor::LIGHT_GREEN: return "\033[0;92m";
        case ConsoleColor::LIGHT_CYAN: return "\033[0;96m";
        case ConsoleColor::LIGHT_RED: return "\033[0;91m";
        case ConsoleColor::LIGHT_MAGENTA: return "\033[0;95m";
        case ConsoleColor::LIGHT_YELLOW: return "\033[0;93m";
        case ConsoleColor::WHITE: return "\033[0;97m";
        case ConsoleColor::WHITE_ON_BLUE: return "\033[0;97;44m";
    }
    return "\033[0m";
}
#endif

}  // namespace

ConsoleUI::ConsoleUI() {
    resetColor();
}

ConsoleUI::~ConsoleUI() {
    resetColor();
}

void ConsoleUI::setColor(ConsoleColor color) const {
    cout.flush();
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(color));
#else
    cout << toAnsiCode(color);
#endif
}

void ConsoleUI::resetColor() const {
#ifdef _WIN32
    setColor(ConsoleColor::LIGHT_GRAY);
#else
    cout << "\033[0m";
    cout.flush();
#endif
}

void ConsoleUI::clearScreen() const {
    cout.flush();
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
    cout.flush();
#endif
}

void ConsoleUI::setWindowTitle(const string& title) const {
#ifdef _WIN32
    SetConsoleTitleA(title.c_str());
#else
    cout << "\033]0;" << title << "\007";
#endif
}

void ConsoleUI::printTitleBox(const string& title) const {
    const int innerWidth = TITLE_BOX_WIDTH - BOX_BORDER_WIDTH;
    const string shownTitle = fitText(title, innerWidth);
    const int freeSpace = innerWidth - static_cast<int>(shownTitle.size());
    const int leftSpace = freeSpace / HALF;
    const int rightSpace = freeSpace - leftSpace;

    setColor(ConsoleColor::LIGHT_CYAN);
    cout << '\n' << LEFT_MARGIN << string(TITLE_BOX_WIDTH, BOX_CHARACTER) << '\n';
    cout << LEFT_MARGIN << BOX_CHARACTER << string(leftSpace, ' ') << shownTitle
         << string(rightSpace, ' ') << BOX_CHARACTER << '\n';
    cout << LEFT_MARGIN << string(TITLE_BOX_WIDTH, BOX_CHARACTER) << '\n';
    resetColor();
    cout << '\n';
}

void ConsoleUI::printLine(const string& text, ConsoleColor color) const {
    setColor(color);
    cout << LEFT_MARGIN << text;
    resetColor();
    cout << '\n';
}

void ConsoleUI::printEmptyLine() const {
    cout << '\n';
}

void ConsoleUI::printSuccess(const string& message) const {
    printLine("[OK] " + message, ConsoleColor::LIGHT_GREEN);
}

void ConsoleUI::printError(const string& message) const {
    printLine("[LOI] " + message, ConsoleColor::LIGHT_RED);
}

void ConsoleUI::printWarning(const string& message) const {
    printLine("[!] " + message, ConsoleColor::YELLOW);
}

void ConsoleUI::printInfo(const string& message) const {
    printLine(message, ConsoleColor::LIGHT_CYAN);
}

void ConsoleUI::printHint(const string& message) const {
    printLine(message, ConsoleColor::GRAY);
}

void ConsoleUI::printMenuItem(const string& key, const string& text) const {
    cout << LEFT_MARGIN;
    setColor(ConsoleColor::LIGHT_YELLOW);
    cout << "[" << key << "] ";
    setColor(ConsoleColor::WHITE);
    cout << text;
    resetColor();
    cout << '\n';
}

string ConsoleUI::fitText(const string& text, int width) {
    if (width <= 0) {
        return "";
    }
    const size_t maxLength = static_cast<size_t>(width);
    if (text.size() <= maxLength) {
        return text;
    }
    if (width <= MIN_TRUNCATE_WIDTH) {
        return text.substr(0, maxLength);
    }
    return text.substr(0, maxLength - ELLIPSIS.size()) + ELLIPSIS;
}

void ConsoleUI::printTable(const vector<string>& headers, const vector<int>& widths,
                           const vector<vector<TableCell>>& rows) const {
    string border = "+";
    for (const int width : widths) {
        border += string(static_cast<size_t>(width + CELL_PADDING), '-') + "+";
    }

    // Duong ke tren
    setColor(ConsoleColor::GRAY);
    cout << LEFT_MARGIN << border << '\n';
    resetColor();

    // Dong tieu de cot: chu trang tren nen xanh duong
    cout << LEFT_MARGIN;
    setColor(ConsoleColor::WHITE_ON_BLUE);
    cout << "|";
    for (size_t column = 0; column < headers.size() && column < widths.size(); ++column) {
        const string cellText = fitText(headers[column], widths[column]);
        cout << ' ' << cellText
             << string(static_cast<size_t>(widths[column]) - cellText.size(), ' ') << " |";
    }
    resetColor();
    cout << '\n';

    setColor(ConsoleColor::GRAY);
    cout << LEFT_MARGIN << border << '\n';
    resetColor();

    // Cac dong du lieu: moi o co mau rieng
    for (const vector<TableCell>& row : rows) {
        cout << LEFT_MARGIN;
        for (size_t column = 0; column < widths.size(); ++column) {
            setColor(ConsoleColor::GRAY);
            cout << "| ";
            const TableCell cell =
                column < row.size() ? row[column] : TableCell{"", ConsoleColor::WHITE};
            const string cellText = fitText(cell.text, widths[column]);
            setColor(cell.color);
            cout << cellText << string(static_cast<size_t>(widths[column]) - cellText.size(), ' ')
                 << ' ';
        }
        setColor(ConsoleColor::GRAY);
        cout << "|";
        resetColor();
        cout << '\n';
    }

    setColor(ConsoleColor::GRAY);
    cout << LEFT_MARGIN << border << '\n';
    resetColor();
}

int ConsoleUI::readKey() const {
    cout.flush();
#ifdef _WIN32
    return _getch();
#else
    if (!isatty(STDIN_FILENO)) {
        const int character = getchar();
        return character == EOF ? KEY_END_OF_INPUT : character;
    }
    termios oldSettings;
    tcgetattr(STDIN_FILENO, &oldSettings);
    termios rawSettings = oldSettings;
    rawSettings.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
    tcsetattr(STDIN_FILENO, TCSANOW, &rawSettings);
    const int character = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    return character == EOF ? KEY_END_OF_INPUT : character;
#endif
}

bool ConsoleUI::readLine(const string& prompt, string& outText, bool isMasked) const {
    cout << LEFT_MARGIN;
    setColor(ConsoleColor::YELLOW);
    cout << prompt;
    setColor(ConsoleColor::WHITE);

    string text;
    while (true) {
        const int key = readKey();
        if (key == KEY_END_OF_INPUT || key == KEY_ESCAPE) {
            resetColor();
            cout << '\n';
            return false;
        }
#ifdef _WIN32
        if (key == KEY_EXTENDED_PREFIX || key == KEY_EXTENDED_PREFIX_E0) {
            readKey();  // bo qua ma thu 2 cua phim mui ten / F1-F12
            continue;
        }
#endif
        if (key == KEY_ENTER_CR || key == KEY_ENTER_LF) {
            break;
        }
        if (key == KEY_BACKSPACE || key == KEY_DELETE_ASCII) {
            if (!text.empty()) {
                text.erase(text.size() - 1);
                cout << "\b \b";
            }
            continue;
        }
        if (key >= FIRST_PRINTABLE_CHARACTER && key <= LAST_PRINTABLE_CHARACTER) {
            const char character = static_cast<char>(key);
            text += character;
            cout << (isMasked ? MASK_CHARACTER : character);
        }
    }

    resetColor();
    cout << '\n';
    outText = text;
    return true;
}

void ConsoleUI::waitForKey() const {
    cout << '\n';
    printHint("Nhan phim bat ky de tiep tuc...");
    const int key = readKey();
#ifdef _WIN32
    if (key == KEY_EXTENDED_PREFIX || key == KEY_EXTENDED_PREFIX_E0) {
        readKey();
    }
#else
    if (key != KEY_END_OF_INPUT && key != KEY_ENTER_LF && !isatty(STDIN_FILENO)) {
        // Khi doc tu file/pipe: bo phan con lai cua dong.
        int rest = getchar();
        while (rest != EOF && rest != KEY_ENTER_LF) {
            rest = getchar();
        }
    }
#endif
}
