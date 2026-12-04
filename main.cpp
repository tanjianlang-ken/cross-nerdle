#include<bits/stdc++.h>
#include<windows.h>
#include <conio.h>
#include "include/Globals.h"
#include "include/Utils.h"
#include "include/ExpressionManager.h"
#include "include/PuzzleGenerator.h"
#include "include/GameEngine.h"
#include "include/Testing.h"
#include "include/GameMenu.h"
using namespace std;

int main(){
    // Seed random number generator with current time
    rng.seed(time(nullptr));

    // Log program start and settings check
    LOG << getTimestamp() << " - Program start: Check setting.txt" << endl;

    // Read settings file (creates new if missing, loads if exists)
    expressionManager.readSettingsFromFile();

    // Load expression data from file
    expressionManager.loadExpressionsFromFile();

    // Hide console cursor for better visual presentation
    hideConsoleCursor();

    // Main game loop - runs until user selects exit
    while (gameMenu.currentScreen != EXIT) {
        // Handle current screen rendering and input based on state
        switch (gameMenu.currentScreen) {
            case MAIN_MENU:
                gameMenu.renderMainMenu(gameMenu.menuSelection);
                gameMenu.handleMainMenuInput();
                break;
            case INTRODUCTION:
                gameMenu.renderIntroduction();
                gameMenu.handleIntroductionInput();
                break;
            case SETTINGS:
                gameMenu.renderSettingsMenu(gameMenu.aboutSelection);
                gameMenu.handleSettingsInput();
                break;
            case START_MENU:
                gameMenu.renderStartMenu(gameMenu.startMenuSelection);
                gameMenu.handleStartMenuInput();
                break;
            case GAME:
                gameMenu.renderGameScreen(gameMenu.curRow, gameMenu.curCol, CURRENT_GRID_ROWS, CURRENT_GRID_COLS);
                gameMenu.handleGameScreenInput();
                break;
            case TEST:
                gameMenu.renderTestScreen();
                gameMenu.handleTestScreenInput();
                break;
            case EXIT:
                break;
        }
    }

    // Restore cursor visibility before exiting
    showConsoleCursor();

    // Display exit screen
    gameMenu.showExitScreen();
    
    // Close log file
    LOG.close();

    return 0;
}