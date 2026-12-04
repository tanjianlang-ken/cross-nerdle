#include<bits/stdc++.h>
#include<windows.h>
#include <conio.h>
using namespace std;

struct GameMenu{
    GameScreen currentScreen;       // Current display screen (MAIN_MENU/START_MENU/GAME etc.)
    int menuSelection;              // Selection index for main menu
    int aboutSelection;             // Selection index for settings menu (adjustable items)
    int startMenuSelection;         // Selection index for start menu
    int curRow, curCol;             // Current cursor position in game grid (1-based)
    string fileName;                // Filename for importing custom puzzle
    GameEngine Game;                // Instance of GameEngine to handle game logic
    testing testSystem;             // Global testing instance
    // Constructor: Initialize menu state and log initialization
    GameMenu(){
        LOG << getTimestamp() << " - GameMenu: Constructor called, initializing menu state" << endl;
        currentScreen = MAIN_MENU;  // Default to main menu on startup
        menuSelection = 0;          // Default select first item in main menu
        startMenuSelection = 0;     // Default select first item in start menu
        curRow = 1, curCol = 1;     // Default cursor position at top-left of grid
        fileName="";                // Initialize empty filename for import
        LOG << getTimestamp() << " - GameMenu: Constructor completed, initial screen: MAIN_MENU" << endl;
    }

    // Render main menu: Display title, options (highlight selected), and control hint
    void renderMainMenu(int selection) {
        system("cls");  // Clear console for clean menu display
        
        // 1. Title (cyan color)
        setConsoleColor(11);
        cout << "==================================\n";
        cout << "           CROSS NERDLE        \n";
        cout << "==================================\n\n";
        
        // 2. Menu options (yellow for selected, white for others)
        setConsoleColor(selection == 0 ? 14 : 7);
        cout << "    START GAME\n\n";
        
        setConsoleColor(selection == 1 ? 14 : 7);
        cout << "    INTRODUCTION\n\n";
        
        setConsoleColor(selection == 2 ? 14 : 7);
        cout << "    SETTINGS\n\n";
        
        setConsoleColor(selection == 3 ? 14 : 7);
        cout << "    EXIT\n\n";
        
        // 3. Control hint (white color)
        setConsoleColor(7);
        cout << "Use UP/DOWN keys to navigate, ENTER to select";
    }
    // Handle input for main menu: Navigate options, switch screens on selection
    void handleMainMenuInput(){
        int key;
        while (!_kbhit()) Sleep(50);  // Wait for user input (reduce CPU usage)
        key = _getch();

        // Handle special keys (UP/DOWN for navigation)
        if (key == 0 || key == 224) { // Prefix for arrow keys/function keys
            key = _getch();
            if (key == 72 && menuSelection > 0) menuSelection--; // UP: decrease selection
            if (key == 80 && menuSelection < 3) menuSelection++; // DOWN: increase selection
        } 
        // Handle ENTER: Switch screen based on selected option
        else if (key == 13) { 
            GameScreen oldScreen = currentScreen;
            if (menuSelection == 0) { // Select "START GAME"
                currentScreen = START_MENU;
                startMenuSelection = 0; // Reset start menu selection to first item
                LOG << getTimestamp() << " - handleMainMenuInput: User pressed ENTER (select START GAME), screen changed from " << oldScreen << " to " << currentScreen << endl;
            } else if (menuSelection == 1) { // Select "INTRODUCTION"
                currentScreen = INTRODUCTION;
                LOG << getTimestamp() << " - handleMainMenuInput: User pressed ENTER (select INTRODUCTION), screen changed from " << oldScreen << " to " << currentScreen << endl;
            } else if (menuSelection == 2) { // Select "SETTINGS"
                currentScreen = SETTINGS;
                LOG << getTimestamp() << " - handleMainMenuInput: User pressed ENTER (select SETTINGS), screen changed from " << oldScreen << " to " << currentScreen << endl;
            } else if (menuSelection == 3) { // Select "EXIT"
                currentScreen = EXIT;
            }
        }        
    }


    // Render introduction screen: Display game rules, cell states, and controls
    void renderIntroduction() {
        system("cls");  // Clear console
        
        // 1. Title (cyan color)
        setConsoleColor(11);
        cout << "==================================\n";
        cout << "           INTRODUCTION           \n";
        cout << "==================================\n\n";
        
        // 2. Game objective & valid characters (white color)
        setConsoleColor(7);
        cout << "Welcome to the Cross Nerdle!\n\n";
        cout << "Your goal is to fill the grid with valid characters to form correct expressions. \n";
        cout << "Valid characters include:\n";
        cout << "- Digits: 0-9\n";
        cout << "- Operators: + (addition), - (subtraction), * (multiplication), / (division)\n";
        cout << "- Equal sign: =\n\n";
        
        // 3. Core game rules
        cout << "Important Rules:\n";
        cout << "1. Leading zeros are not allowed on the left side of the equal sign (e.g., '0+3=3' is invalid).\n";
        cout << "2. Only 3-character-long equations can use the form 'a=a' (e.g., '5=5' is valid).\n";
        cout << "3. For equations of other lengths, the equal sign cannot be placed in the middle.\n";
        cout << " (e.g., 'ab=ab' is invalid for 5-character-long equations)\n";
        cout << "4. Equations may contain fractions as results of division (e.g., '4/7+10/7=2' is valid).\n";
        cout << "5. In any scenario, there must be at least one cell that can be solved with certainty.\n";
        cout << "6. Each equation must contain exactly one equal sign (=).\n";
        cout << "7. Mathematical operations must follow standard order of operations (multiplication and division before addition and subtraction).\n\n";

        // 4. Cell state explanation (color-coded to match in-game display)
        cout << "Grid Cell States:\n";
        setConsoleColor(8);
        cout << " [ ] - Empty cell: Cannot be filled or modified\n";
        setConsoleColor(7);
        cout << "  _  - Fillable cell: Needs to be filled with a valid character\n";
        setConsoleColor(9);
        cout << "  X  - Fixed cell: Pre-filled, cannot be changed\n";
        setConsoleColor(10);
        cout << "  Y  - Filled cell\n\n";
        setConsoleColor(7);
        
        // 5. Control instructions
        cout << "Game Controls:\n";
        cout << "- WASD Keys: Move the cursor to navigate between cells\n";
        cout << "- 0-9, +, -, *, /, =: Enter the corresponding character to fill a selected cell\n";
        cout << "- C Key: Clear the character in the currently selected cell (resets to '_')\n";
        cout << "- K Key: Check if your filled solution is correct\n";
        cout << "- P Key: View the correct answer for all fillable cells\n";
        cout << "- ESC Key: Exit the introduction screen and return to the main menu\n\n";
        
        // 6. Return hint
        cout << "Press any key to return to the main menu...";
    }
    // Handle input for introduction screen: Return to main menu on any key
    void handleIntroductionInput(){
        int key;
        while (!_kbhit()) Sleep(50);  // Wait for user input
        _getch();  // Consume the input key
        GameScreen oldScreen = currentScreen;
        currentScreen = MAIN_MENU;
        LOG << getTimestamp() << " - handleIntroductionInput: User pressed key, screen changed from " << oldScreen << " to MAIN_MENU" << endl;
    }
    
    // Render settings menu: Display adjustable parameters (highlight selected), control hint
    void renderSettingsMenu(int selection) {
        system("cls");  // Clear console
        
        // 1. Title (cyan color)
        setConsoleColor(11);
        cout << "==================================\n";
        cout << "          GLOBAL SETTINGS        \n";
        cout << "==================================\n\n";
        
        // 2. Settings description (white color)
        setConsoleColor(7);
        cout << "Adjust global settings for puzzle generation:\n\n";
        
        // 3. Adjustable items (yellow for selected, white for others; red for warning)
        setConsoleColor(selection == 0 ? 14 : 7);
        cout << "    Rows (5-10): " << CURRENT_GRID_ROWS << "\n\n"; // Grid row count (5-10 range)

        setConsoleColor(selection == 1 ? 14 : 7);
        cout << "    Columns (5-10): " << CURRENT_GRID_COLS << "\n\n"; // Grid column count (5-10 range)

        setConsoleColor(selection == 2 ? 14 : 7);
        cout << "    Difficulty (non-empty cells): " << puzzleDifficulty << "\n\n"; // Min non-empty cells for difficulty

        setConsoleColor(selection == 3 ? 14 : 7);
        cout << "    Length-3 Probability: " << LENGTH_3_PROBABILITY << "\n\n"; // Probability of 3-character equations

        setConsoleColor(selection == 4 ? 14 : 7); 
        cout << "    REGENERATE equation.txt \n\n";
        
        setConsoleColor(selection == 5 ? 14 : 7);
        cout << "    TEST ENTRY (Debug Functions)\n\n";
        
        // 4. Control hint (white color)
        setConsoleColor(7);
        cout << "Use UP/DOWN to navigate, LEFT/RIGHT to adjust values, ENTER to select\n";
        cout << "Press ESC to return to main menu";
    }
    // Handle input for settings menu: Adjust values, execute actions, save on exit
    void handleSettingsInput(){
        int key;
        while (!_kbhit()) Sleep(50);  // Wait for user input
        key = _getch();
        
        // Handle special keys (UP/DOWN for navigation, LEFT/RIGHT for value adjustment)
        if (key == 0 || key == 224) { // Prefix for arrow keys
            key = _getch();
            // UP/DOWN: Navigate between settings items
            if (key == 72 && aboutSelection > 0) aboutSelection--; 
            if (key == 80 && aboutSelection < 5) aboutSelection++; 
            
            // LEFT: Decrease value (for numeric settings)
            if (key == 75) { 
                LOG << getTimestamp() << " - handleSettingsInput: User pressed LEFT, adjusting setting [" << aboutSelection << "]" << endl;
                switch(aboutSelection) {
                    case 0:  // Rows: Min 5
                        if (CURRENT_GRID_ROWS > 5) {
                            CURRENT_GRID_ROWS--;
                            int oldSize = CURRENT_GRID_ROWS;
                            int n = CURRENT_GRID_ROWS, m = CURRENT_GRID_COLS;
                            int oldDiff = puzzleDifficulty;
                            puzzleDifficulty = (n * m) / 2 ; // Sync difficulty with grid size
                            LOG << getTimestamp() << " - handleSettingsInput: Grid rows changed from "  << oldSize << " to " << CURRENT_GRID_ROWS << endl;
                            LOG << getTimestamp() << " - handleSettingsInput: Puzzle difficulty changed from " << oldDiff << " to " << puzzleDifficulty << endl;
                        }
                        break;
                    case 1:  // Columns: Min 5
                        if (CURRENT_GRID_COLS > 5) {
                            CURRENT_GRID_COLS--;
                            int oldSize = CURRENT_GRID_COLS;
                            int n = CURRENT_GRID_ROWS, m = CURRENT_GRID_COLS;
                            int oldDiff = puzzleDifficulty;
                            puzzleDifficulty = (n * m) / 2 ; // Sync difficulty with grid size
                            LOG << getTimestamp() << " - handleSettingsInput: Grid cols changed from "  << oldSize << " to " << CURRENT_GRID_COLS << endl;
                            LOG << getTimestamp() << " - handleSettingsInput: Puzzle difficulty changed from " << oldDiff << " to " << puzzleDifficulty << endl;
                        }
                        break;
                    case 2:  // Difficulty: Min 10
                        if (puzzleDifficulty > 10) {
                            int oldDiff = puzzleDifficulty;
                            puzzleDifficulty--;
                            LOG << getTimestamp() << " - handleSettingsInput: Puzzle difficulty changed from " << oldDiff << " to " << puzzleDifficulty << endl;
                        }
                        break;
                    case 3:  // Length-3 probability: Min 0.01
                        if (LENGTH_3_PROBABILITY > 0.01) {
                            double oldProb = LENGTH_3_PROBABILITY;
                            LENGTH_3_PROBABILITY -= 0.01;
                            LOG << getTimestamp() << " - handleSettingsInput: Length-3 probability changed from " << fixed << setprecision(2) << oldProb << " to " << LENGTH_3_PROBABILITY << endl;
                        }
                        break;
                }
            }
            // RIGHT: Increase value (for numeric settings)
            if (key == 77) { 
                LOG << getTimestamp() << " - handleSettingsInput: User pressed RIGHT, adjusting setting [" << aboutSelection << "]" << endl;
                switch(aboutSelection) {
                    case 0:  // Rows: Max 10
                        if (CURRENT_GRID_ROWS < 10) {
                            CURRENT_GRID_ROWS++;
                            int oldSize = CURRENT_GRID_ROWS;
                            int n = CURRENT_GRID_ROWS, m = CURRENT_GRID_COLS;
                            int oldDiff = puzzleDifficulty;
                            puzzleDifficulty = (n * m) / 2 ; // Sync difficulty with grid size
                            LOG << getTimestamp() << " - handleSettingsInput: Grid rows changed from "  << oldSize << " to " << CURRENT_GRID_ROWS << endl;
                            LOG << getTimestamp() << " - handleSettingsInput: Puzzle difficulty changed from " << oldDiff << " to " << puzzleDifficulty << endl;
                        }
                        break;
                    case 1:  // Columns: Max 10
                        if (CURRENT_GRID_COLS < 10) {
                            CURRENT_GRID_COLS++;
                            int oldSize = CURRENT_GRID_COLS;
                            int n = CURRENT_GRID_ROWS, m = CURRENT_GRID_COLS;
                            int oldDiff = puzzleDifficulty;
                            puzzleDifficulty = (n * m) / 2 ; // Sync difficulty with grid size
                            LOG << getTimestamp() << " - handleSettingsInput: Grid cols changed from "  << oldSize << " to " << CURRENT_GRID_COLS << endl;
                            LOG << getTimestamp() << " - handleSettingsInput: Puzzle difficulty changed from " << oldDiff << " to " << puzzleDifficulty << endl;
                        }
                        break;
                    case 2:  // Difficulty: Max (grid area/2 + min(rows,cols))
                        if (puzzleDifficulty < (CURRENT_GRID_ROWS * CURRENT_GRID_COLS) / 2 + min(CURRENT_GRID_ROWS , CURRENT_GRID_COLS)) {
                            int oldDiff = puzzleDifficulty;
                            puzzleDifficulty++;
                            LOG << getTimestamp() << " - handleSettingsInput: Puzzle difficulty changed from " << oldDiff << " to " << puzzleDifficulty << endl;
                        }
                        break;
                    case 3:  // Length-3 probability: Max 0.5
                        if (LENGTH_3_PROBABILITY < 0.50) {
                            double oldProb = LENGTH_3_PROBABILITY;
                            LENGTH_3_PROBABILITY += 0.01;
                            LOG << getTimestamp() << " - handleSettingsInput: Length-3 probability changed from " << fixed << setprecision(2) << oldProb << " to " << LENGTH_3_PROBABILITY << endl;
                        }
                        break;
                }
            }
        } 
        // Handle ENTER: Execute action for selected setting
        else if (key == 13) { 
            LOG << getTimestamp() << " - handleSettingsInput: User pressed ENTER, executing setting [" << aboutSelection << "]" << endl;
            switch(aboutSelection) {
                case 4:  // Regenerate equation.txt (core expression data file)
                    LOG << getTimestamp() << " - handleSettingsInput: Starting to regenerate equation.txt (may take time)" << endl;
                    expressionManager.regenerateExpressionFile();
                    LOG << getTimestamp() << " - handleSettingsInput: Regenerate equation.txt completed" << endl;
                    break;
                case 5:  // Enter test interface (debug mode)
                    GameScreen oldScreen = currentScreen;
                    currentScreen = TEST;
                    LOG << getTimestamp() << " - handleSettingsInput: Screen changed from " << oldScreen << " to TEST" << endl;
                    break;
            }
        } 
        // Handle ESC: Save settings and return to main menu
        else if (key == 27) { 
            expressionManager.writeSettingsToFile();  // Force save current settings to file
            LOG << getTimestamp() << " - Exit settings menu, settings saved" << endl;
            GameScreen oldScreen = currentScreen;
            currentScreen = MAIN_MENU;
            LOG << getTimestamp() << " - handleSettingsInput: User pressed ESC, screen changed from " << oldScreen << " to MAIN_MENU" << endl;
        }
    }

    // Render start menu: Display game mode options (quick start/import file/back)
    void renderStartMenu(int selection) {
        system("cls");  // Clear console
        
        // 1. Title (cyan color)
        setConsoleColor(11);
        cout << "==================================\n";
        cout << "           START GAME             \n";
        cout << "==================================\n\n";
        
        // 2. Mode description (white color)
        setConsoleColor(7);
        cout << "Choose game mode:\n\n";
        
        // 3. Mode options (yellow for selected, white for others)
        setConsoleColor(selection == 0 ? 14 : 7);
        cout << "    QUICK START\n\n";  // Generate puzzle with current settings
        
        setConsoleColor(selection == 1 ? 14 : 7);
        cout << "    IMPORT FILE\n\n";  // Load custom puzzle from file
        
        setConsoleColor(selection == 2 ? 14 : 7);
        cout << "    BACK\n\n";  // Return to main menu
        
        // 4. Control hint (white color)
        setConsoleColor(7);
        cout << "Use UP/DOWN keys to navigate, ENTER to select";
    }
    // Handle input for start menu: Switch mode or return to main menu
    void handleStartMenuInput(){
        int key;
        while (!_kbhit()) Sleep(50);  // Wait for user input
        key = _getch();

        // Handle special keys (UP/DOWN for navigation)
        if (key == 0 || key == 224) { // Prefix for arrow keys
            key = _getch();
            if (key == 72 && startMenuSelection > 0) startMenuSelection--; // UP: decrease selection
            if (key == 80 && startMenuSelection < 2) startMenuSelection++; // DOWN: increase selection
        } 
        // Handle ENTER: Execute selected mode
        else if (key == 13) { 
            GameScreen oldScreen = currentScreen;
            if (startMenuSelection == 0) { // Quick Start: Generate puzzle
                LOG << getTimestamp() << " - QUICK START: Loading settings from setting.txt first" << endl;
                expressionManager.readSettingsFromFile();  // Load latest settings to override globals
                LOG << getTimestamp() << " - handleStartMenuInput: User selected QUICK START, starting puzzle generation" << endl;
                system("cls"); // Clear console (for Windows systems) to show clean progress messages
                puzzleGenerator.startPuzzleGeneration();  // Generate puzzle (saves to puzzle.txt)
                LOG << getTimestamp() << " - handleStartMenuInput: Puzzle generation completed, initializing game engine" << endl;
                Game.initializeGame("puzzle.txt");  // Initialize game with generated puzzle (puzzle.txt)
                curRow = 1, curCol = 1; // Reset cursor to top-left
                currentScreen = GAME;   // Switch to game screen
                LOG << getTimestamp() << " - handleStartMenuInput: Game engine initialized, screen changed from " << oldScreen << " to GAME (cursor at (" << curRow << "," << curCol << "))" << endl;
            } else if (startMenuSelection == 1) { // Import File: Load custom puzzle
                LOG << getTimestamp() << " - handleStartMenuInput: User selected IMPORT FILE, prompting for filename" << endl;
                LOG << getTimestamp() << " - IMPORT FILE: Using file content directly, skip setting.txt" << endl;
                
                // Prompt user for filename (show cursor temporarily)
                system("cls");
                setConsoleColor(11);
                cout << "==================================\n";
                cout << "           IMPORT FILE            \n";
                cout << "==================================\n\n";
                setConsoleColor(7);
                cout << "Enter filename: ";
                showConsoleCursor();  // Show cursor for text input
                getline(cin, fileName); // Read user-input filename
                hideConsoleCursor();   // Hide cursor after input
                LOG << getTimestamp() << " - handleStartMenuInput: User entered filename: " << fileName << endl;

                // Validate file existence
                ifstream testFile(fileName);
                if (!testFile.good()) { // File not found
                    LOG << getTimestamp() << " - handleStartMenuInput: ERROR - File '" << fileName << "' not found, import failed" << endl;
                    MessageBox(NULL, "File not found! Import failed.", "Error", MB_OK | MB_ICONERROR | MB_TOPMOST);
                    currentScreen = START_MENU; // Stay in start menu
                    LOG << getTimestamp() << " - handleStartMenuInput: Screen remains at START_MENU due to file error" << endl;
                } else { // File exists: Initialize game
                    testFile.close();
                    LOG << getTimestamp() << " - handleStartMenuInput: File '" << fileName << "' found, initializing game engine" << endl;
                    Game.initializeGame(fileName); // Initialize with custom file
                    curRow = 1, curCol = 1; // Reset cursor
                    currentScreen = GAME;   // Switch to game screen
                    LOG << getTimestamp() << " - handleStartMenuInput: Game engine initialized, screen changed from " << oldScreen << " to GAME (cursor at (" << curRow << "," << curCol << "))" << endl;
                }
            } else if (startMenuSelection == 2) { // Back: Return to main menu
                currentScreen = MAIN_MENU;
                LOG << getTimestamp() << " - handleStartMenuInput: User selected BACK, screen changed from " << oldScreen << " to MAIN_MENU" << endl;
            }
        } 
        // Handle ESC: Return to main menu without selection
        else if (key == 27) { 
            GameScreen oldScreen = currentScreen;
            currentScreen = MAIN_MENU;
            LOG << getTimestamp() << " - handleStartMenuInput: User pressed ESC, screen changed from " << oldScreen << " to MAIN_MENU" << endl;
        }
    }

    // Render the game screen with grid, coordinates, and control hints
    // Highlights the currently selected cell (curRow, curCol)
    void renderGameScreen(int curRow, int curCol, int rows , int cols ) {
        system("cls"); // Clear console (Windows only) for clean re-render

        // -------------------------- Draw Column Numbers --------------------------
        setConsoleColor(14); // Set color to yellow (column/row labels)
        cout << "   "; // Indent for row numbers (aligns column labels with grid)
        for (int j = 1; j <= cols; j++) {
            cout << setw(3) << j << " "; // Print column number (right-aligned, 3 characters)
        }
        cout << "\n";
        
        // -------------------------- Draw Top Border --------------------------
        cout << "   +"; // Indent + leftmost border corner
        for (int j = 1; j <= cols; j++) {
            cout << "---"; // Horizontal border segment
            if (j < cols ) cout << "+"; // Vertical divider between columns
        }
        cout << "+\n";
        
        // -------------------------- Draw Grid Content --------------------------
        for (int i = 1; i <= rows; i++) {
            // Print row number (yellow color)
            setConsoleColor(14);
            cout << setw(2) << i << " |"; // Right-aligned row number + left border of the row

            // Print each cell in the current row
            for (int j = 1; j <= cols; j++) {
                // Set color based on cell state and selection
                if (i == curRow && j == curCol) {
                    setConsoleColor(112); // White background (selected cell highlight)
                } else {
                    // Set color based on cell state
                    switch (Game.getCellState(i,j)) {
                        case CELL_EMPTY:
                            setConsoleColor(8); // Gray (empty cell)
                            break;
                        case CELL_TO_FILL:
                            setConsoleColor(7); // White (cell waiting for user input)
                            break;
                        case CELL_FIXED:
                            setConsoleColor(9); // Blue (pre-filled fixed cell)
                            break;
                        // case FILLED:
                        //     setConsoleColor(10); // Green (user-filled correct cell, commented out)
                        //     break;
                    }
                }
                
                // Print cell content (handles empty/to-fill/fixed states)
                if (Game.getCellState(i,j) == CELL_EMPTY) {
                    cout << "   "; // Empty cell: 3 spaces
                } else if (Game.getCellState(i,j) == CELL_TO_FILL && Game.getCellCurrentChar(i,j) == '#') {
                    cout << " _ "; // Unfilled to-fill cell: underscore (placeholder)
                } else {
                    cout << " " << Game.getCellCurrentChar(i,j) << " "; // Filled cell: character with spaces
                }
                
                // Draw vertical divider between columns (yellow color)
                setConsoleColor(14);
                if (j < cols ) cout << "|";
            }
            
            // Draw right border of the row + new line
            cout << "|\n";
            
            // -------------------------- Draw Middle Borders --------------------------
            if (i < rows ) { // Skip after last row
                cout << "   +"; // Indent + leftmost border corner
                for (int j = 1; j <= cols; j++) {
                    cout << "---"; // Horizontal border segment
                    if (j < cols ) cout << "+"; // Vertical divider between columns
                }
                cout << "+\n";
            }
        }
        
        // -------------------------- Draw Bottom Border --------------------------
        setConsoleColor(14);
        cout << "   +"; // Indent + leftmost border corner
        for (int j = 1; j <= cols; j++) {
            cout << "---"; // Horizontal border segment
            if (j < cols ) cout << "+"; // Vertical divider between columns
        }
        cout << "+\n";
        
        // -------------------------- Draw Control Hints --------------------------
        setConsoleColor(13); // Set color to magenta (game info)
        cout << "\nCurrent position: [" << curRow << ", " << curCol << "]"; // Show selected cell coordinates
        cout << "\n";
        setConsoleColor(7); // Reset to default color (white)
        // Print control instructions for the user
        cout << "Controls: WASD - Move | 0-9, +, -, *, /, = - Fill\n";
        cout << "C - Clear | K - Check | P - Answer | ESC - Back to menu\n";
    }
    // Handle input for game screen: Cursor movement, cell fill/clear, answer check, exit
    void handleGameScreenInput(){
        int key;
        while (!_kbhit()) Sleep(50);  // Wait for user input
        key = _getch();
        char inputChar = (char)key;

        // 1. Cursor movement (WASD)
        if (key == 'w' || key == 'W') { 
            curRow = (curRow > 1) ? curRow - 1 : curRow; // Move up (min row 1)
        } else if (key == 's' || key == 'S') { 
            curRow = (curRow < CURRENT_GRID_ROWS) ? curRow + 1 : curRow; // Move down (max row = grid rows)
        } else if (key == 'a' || key == 'A') { 
            curCol = (curCol > 1) ? curCol - 1 : curCol; // Move left (min column 1)
        } else if (key == 'd' || key == 'D') { 
            curCol = (curCol < CURRENT_GRID_COLS) ? curCol + 1 : curCol; // Move right (max column = grid cols)
        }
        // 2. Ignore arrow key prefix (avoid duplicate input)
        else if (key == 0 || key == 224) {
            _getch(); // Consume the second byte of arrow key input
        }
        // 3. Exit to start menu (ESC)
        else if (key == 27) {
            GameScreen oldScreen = currentScreen;
            currentScreen = START_MENU;
            LOG << getTimestamp() << " - handleGameScreenInput: User pressed ESC, screen changed from " << oldScreen << " to START_MENU (exited game)" << endl;
        }
        // 4. Fill cell with valid character (0-9, +-*/=)
        else if (
            (key >= '0' && key <= '9') || 
            key == '+' || key == '-' || 
            key == '*' || key == '/' || 
            key == '='
        ){
            char oldChar = Game.getCellCurrentChar(curRow, curCol);
            // Only fill cells marked as "to-fill" (CELL_TO_FILL)
            if (Game.getCellState(curRow, curCol) == CELL_TO_FILL) {
                Game.fillCell(curRow, curCol, inputChar);
                LOG << getTimestamp() << " - handleGameScreenInput: User filled cell (" << curRow << "," << curCol << ") with '" << inputChar << "' (old value: '" << oldChar << "')" << endl;
            } else {
                LOG << getTimestamp() << " - handleGameScreenInput: Failed to fill cell (" << curRow << "," << curCol << ") - cell is not in CELL_TO_FILL state" << endl;
            }
        }
        // 5. Clear cell (reset to '#', C key)
        else if (key == 'c' || key == 'C') {
            char oldChar = Game.getCellCurrentChar(curRow, curCol);
            // Only clear cells that are not already '#'
            if (oldChar != '#') {
                Game.clearCell(curRow, curCol);
                LOG << getTimestamp() << " - handleGameScreenInput: User cleared cell (" << curRow << "," << curCol << ") (old value: '" << oldChar << "'), reset to '#'" << endl;
            } else {
                LOG << getTimestamp() << " - handleGameScreenInput: Failed to clear cell (" << curRow << "," << curCol << ") - cell is already '#'" << endl;
            }
        }
        // 6. Show answer (P key: highlight correct/incorrect cells)
        else if(key == 'p' || key == 'P'){
            LOG << getTimestamp() << " - handleGameScreenInput: User pressed P, starting to reveal answer (highlighting correct/incorrect cells)" << endl;
            bool allCorrect = true;
            // Traverse all cells to highlight answers
            for (int i = 1; i <= CURRENT_GRID_ROWS; i++) {
                for (int j = 1; j <= CURRENT_GRID_COLS; j++) {
                    if (Game.getCellState(i, j) == CELL_TO_FILL) { // Only check fillable cells
                        bool isCorrect = (Game.getCellCurrentChar(i, j) == Game.getCellAnswerChar(i, j));
                        if (!isCorrect) allCorrect = false;

                        // Move cursor to cell position and set color (red=incorrect, green=correct)
                        setConsoleCursorPosition(i * 2, j * 4);
                        setConsoleColor(isCorrect ? 2 : 12);
                        cout << " " << Game.getCellAnswerChar(i, j) << " ";
                        setConsoleColor(7); // Reset to default color
                    }
                }
            }
            // Wait for any key to exit answer view
            while (!_kbhit()) Sleep(50);
            _getch();
        }
        // 7. Check solution (K key: verify all filled cells)
        else if (key == 'k' || key == 'K') {
            LOG << getTimestamp() << " - handleGameScreenInput: User pressed K, starting to check solution" << endl;
            bool allCorrect = true;
            // Traverse all cells to check correctness
            for (int i = 1; i <= CURRENT_GRID_ROWS; i++) {
                for (int j = 1; j <= CURRENT_GRID_COLS; j++) {
                    if (Game.getCellState(i, j) == CELL_TO_FILL) { // Only check fillable cells
                        char current = Game.getCellCurrentChar(i, j);
                        char answer = Game.getCellAnswerChar(i, j);
                        bool isCorrect = (current == answer);
                        if (!isCorrect) allCorrect = false;

                        // Move cursor to cell position and set color (red=incorrect, green=correct)
                        setConsoleCursorPosition(i * 2, j * 4);
                        setConsoleColor(isCorrect ? 2 : 12);
                        cout << " " << (current == '#' ? '_' : current) << " ";
                        setConsoleColor(7); // Reset to default color
                    }
                }
            }

            // All cells correct: Show victory message and return to main menu
            if (allCorrect) {
                LOG << getTimestamp() << " - handleGameScreenInput: Check completed - ALL ANSWERS CORRECT! Showing victory message" << endl;
                MessageBox(NULL, "You are win!", "Congratulations", MB_OK);
                
                // Prompt to return to main menu
                setConsoleCursorPosition(CURRENT_GRID_ROWS * 2 + 3, 0);
                setConsoleColor(14);
                cout << "Press any key to return to main menu...";
                setConsoleColor(7);
                
                // Wait for key press
                while (!_kbhit()) Sleep(50);
                _getch();
                
                // Switch to main menu
                GameScreen oldScreen = currentScreen;
                currentScreen = MAIN_MENU;
                LOG << getTimestamp() << " - handleGameScreenInput: User pressed key, screen changed from " << oldScreen << " to MAIN_MENU (victory exit)" << endl;
                return; // Exit early to avoid further input handling
            }

            // Wait for any key to exit check view
            while (!_kbhit()) Sleep(50);
            _getch();
        }
    }

    // Render test screen (debug interface)
    void renderTestScreen() {
        system("cls");  // Clear console
        
        // 1. Title (cyan color)
        setConsoleColor(11);
        cout << "==================================\n";
        cout << "           TEST INTERFACE         \n";
        cout << "==================================\n\n";
        
        // 2. Test options (yellow color for labels, white for options)
        setConsoleColor(14);
        cout << "Choose a component to test:\n";
        
        setConsoleColor(7);
        cout << "1. Test Expression Manager\n";
        cout << "2. Test Puzzle Generator\n";
        cout << "3. Test Game Engine\n";
        cout << "4. System Test (custom iterations)\n";
        cout << "5. Return to settings\n\n";
        
        setConsoleColor(14);
        cout << "Enter your choice: ";
        setConsoleColor(7);  // Reset to white for user input
    }

    // Handle input for test screen: Manage test options and return to settings
    void handleTestScreenInput() {
        LOG << getTimestamp() << " - handleTestScreenInput: Entered, waiting for user key" << endl;
        
        int key;
        while (true) {
            // Wait for user input
            while (!_kbhit()) Sleep(50);
            key = _getch();
            
            // Handle numeric choices
            if (key >= '1' && key <= '5') {
                setConsoleColor(7); // Reset color
                
                switch (key) {
                    case '1':
                        LOG << getTimestamp() << " - Testing Expression Manager" << endl;
                        setConsoleColor(14);
                        cout << "\n=== Testing Expression Manager ===" << endl << endl;
                        setConsoleColor(7);
                        
                        testSystem.testExpressionManager();
                        
                        break;
                        
                    case '2':
                        LOG << getTimestamp() << " - Testing Puzzle Generator" << endl;
                        setConsoleColor(14);
                        cout << "\n=== Generating Puzzle ===" << endl << endl;
                        setConsoleColor(7);
                        
                        testSystem.testPuzzleGenerator();

                        break;
                        
                    case '3':
                        LOG << getTimestamp() << " - Testing Game Engine" << endl;
                        setConsoleColor(14);
                        cout << "\n=== Game Engine Test ===" << endl << endl;
                        setConsoleColor(7);
                        
                        cout << "Enter filename for Game Engine test: ";
                        testSystem.testGameEngine();

                        break;
                        
                    case '4':  // System test with custom iterations
                        LOG << getTimestamp() << " - Starting System Test setup" << endl;
                        setConsoleColor(14);
                        cout << "\n=== System Test Configuration ===" << endl << endl;
                        setConsoleColor(7);
                        
                        // Get iteration count from user
                        int iterations;
                        cout << "Enter number of iterations: ";
                        cin >> iterations;
                        cin.ignore();  // Clear input buffer
                        
                        LOG << getTimestamp() << " - Running System Test (" << iterations << " iterations)" << endl;
                        setConsoleColor(14);
                        cout << "\n=== Starting System Test ===" << endl;
                        cout << "Iterations: " << iterations << endl << endl;
                        setConsoleColor(7);
                        
                        testSystem.system_test(iterations);

                        break;
                        
                    case '5':
                        // Switch back to settings menu
                        GameScreen oldScreen = currentScreen;
                        currentScreen = SETTINGS;
                        LOG << getTimestamp() << " - handleTestScreenInput: User pressed key, screen changed from " 
                            << oldScreen << " to SETTINGS (settings menu)" << endl;
                        return; // Exit handler
                }
                
                // Pause after test completion
                setConsoleColor(14);
                cout << "\nPress any key to continue...";
                setConsoleColor(7);
                while (!_kbhit()) Sleep(50);
                _getch();
                
                // Redraw test screen for next selection
                renderTestScreen();
            }
        }
    }
    

    // Display exit screen (thank you message when program closes)
    void showExitScreen(){
        LOG << getTimestamp() << " - showExitScreen: Entered, rendering exit screen" << endl;
        system("cls");  // Clear console screen
        
        // 1. Title (cyan color)
        setConsoleColor(11);
        cout << "==============================================\n";
        cout << "          THANK YOU FOR PLAYING                \n";
        cout << "               CROSS NERDLE                   \n";
        cout << "==============================================\n\n";
        
        // 2. Project information (white color)
        setConsoleColor(7);
        // 3. Developer information
        cout << "SCHOOL: ###\n";
        cout << "CLASS: ###\n";
        cout << "STUDENT NUMBER: ###\n";
        cout << "NAME: TAN JIANLANG\n";
        cout << "TEACHER: ###\n\n";
        
        // 4. Closing prompt
        setConsoleColor(14);  // Yellow color
        cout << "Press any key to exit...\n";
        setConsoleColor(7);   // Restore default color
        _getch();  // Wait for user input
    }

}gameMenu; // Global instance of GameMenu (ready for use)
