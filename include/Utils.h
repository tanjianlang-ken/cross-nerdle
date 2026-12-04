#include<bits/stdc++.h>
#include<windows.h>
#include <conio.h>
using namespace std;
// Enumeration: Game screen states (controls UI flow)
enum GameScreen {
    MAIN_MENU,     // Main menu (entry point)
    INTRODUCTION,  // Game introduction/instructions
    SETTINGS,      // Game settings (grid size, difficulty, etc.)
    START_MENU,    // Start game menu (quick start/import file)
    GAME,          // Main game interface
    TEST,          // Debug/test interface
    EXIT           // Exit game
};

// Enumeration: Cell states in the puzzle grid
enum CellState {
    CELL_EMPTY,    // Empty cell (cannot be filled)
    CELL_FIXED,    // Fixed cell (pre-filled, cannot be modified)
    CELL_TO_FILL   // Editable cell (needs user input)
};

// Enumeration: Generation type for puzzle cells (controls horizontal/vertical expression overlap)
enum GenType {
    GEN_TYPE_EMPTY,     // Cell not used for expression generation
    GEN_TYPE_VERTICAL,  // Cell used for vertical expressions only
    GEN_TYPE_HORIZONTAL,// Cell used for horizontal expressions only
    GEN_TYPE_BOTH       // Cell used for both vertical and horizontal expressions
};
// Gets the current system time with millisecond precision
// Returns a formatted string in "YYYY-MM-DD HH:MM:SS.XXX" format
string getTimestamp() {
    // Get current system time (in seconds since epoch)
    time_t now = time(0);
    struct tm tstruct;
    char time_buf[80];
    
    // Convert to local time and format to seconds 
    tstruct=*localtime(&now);  
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", &tstruct);
    
    // Get high-precision time (including milliseconds)
    FILETIME ft;  // Not used directly but maintained for potential expansion
    SYSTEMTIME st;  // Structure to hold system time with millisecond resolution
    
    // Retrieve current system time including milliseconds
    GetLocalTime(&st);  // Gets local time with direct millisecond component
    
    // Concatenate time string, adding 3-digit millisecond portion
    char result[84];
    snprintf(result, sizeof(result), "%s.%03d", time_buf, st.wMilliseconds);
    
    return string(result);
}

// Get token type of a single character (maps char to TOKEN_* constants)
int getCharTokenType(char c) {
    if ('0' <= c && c <= '9') return TOKEN_NUMBER;
    if (c == '*' || c == '/') return TOKEN_MULT_DIV;
    if (c == '+' || c == '-') return TOKEN_ADD_SUB;
    if (c == '=') return TOKEN_EQUAL;
    return TOKEN_OTHER;
}

// Map character to its corresponding operation code (returns -1 for invalid chars)
int charToCode(char c) {
    if ('0' <= c && c <= '9') return c - '0';
    if (c == '+') return OP_ADD;
    if (c == '-') return OP_MINUS;
    if (c == '*') return OP_MULTI;
    if (c == '/') return OP_DIVIDE;
    if (c == '=') return OP_EQUAL;
    return -1;
}

// Map operation code back to character (returns -1 for invalid codes)
char codeToChar(int num) {
    if (0 <= num && num <= 9) return num + '0';
    if (num == OP_ADD) return '+';
    if (num == OP_MINUS) return '-';
    if (num == OP_MULTI) return '*';
    if (num == OP_DIVIDE) return '/';
    if (num == OP_EQUAL) return '=';
    return -1;
}

// Filter valid expressions using a bitset mask (applies character constraints from 'str')
// 'str' may contain '#' (wildcard, meaning no constraint at that position)
bitset<BITSET_SIZE> filterExpressionByBit(string str, bitset<BITSET_SIZE> validMask) {
    int expressionLength = str.size();
    for (int i = 0; i < expressionLength; i++) {
        if (str[i] == '#') continue;  // Skip wildcard positions
        // Keep only expressions that match the current character at position i
        validMask &= expressionFilter[expressionLength][i][charToCode(str[i])];
    }
    return validMask;
}

// Set console text color (uses the color codes defined at the top)
void setConsoleColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Hide console cursor (improves UI experience during game interaction)
void hideConsoleCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

// Show console cursor (reverts cursor visibility when needed)
void showConsoleCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

// Set console cursor position (coordinates: (x,y) = (row, column))
void setConsoleCursorPosition(int x, int y) {
    COORD coord;
    coord.X = y;  // Console API uses (X=column, Y=row), so swap input
    coord.Y = x;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
