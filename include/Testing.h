#include<bits/stdc++.h>
#include<windows.h>
#include <conio.h>
using namespace std;

struct testing{
    ExpressionManager test_ExpressionManager;
    PuzzleGenerator   test_PuzzleGenerator;
    GameEngine        test_GameEngine;
    
    // Test Expression Manager functionality
    void testExpressionManager(){
        setConsoleColor(11); // Cyan for headers
        cout << "\n====================================\n";
        cout << "Running Expression Manager Test\n";
        cout << "====================================\n";
        
        setConsoleColor(7); // White for execution
        test_ExpressionManager.regenerateExpressionFile();
        
        setConsoleColor(10); // Green for success
        cout << "Expression file regeneration completed successfully.\n";
        setConsoleColor(7); // Reset to default
    }
    
    // Test Puzzle Generator functionality
    void testPuzzleGenerator(){
        setConsoleColor(11); // Cyan for headers
        cout << "\n====================================\n";
        cout << "Running Puzzle Generator Test\n";
        cout << "====================================\n";
        
        setConsoleColor(7); // White for execution
        test_PuzzleGenerator.startPuzzleGeneration();
        
        setConsoleColor(14); // Yellow for section titles
        cout << "\nGenerated Puzzle Grid:\n";
        cout << "------------------------\n";
        
        setConsoleColor(7); // White for grid content
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                cout << test_PuzzleGenerator.getPuzzleCurrentChar(i, j) << " ";
            }
            cout << endl;
        }
        
        setConsoleColor(10); // Green for success
        cout << "------------------------\n";
        cout << "Puzzle generation test completed.\n";
        setConsoleColor(7); // Reset to default
    }
    
    // Test Game Engine functionality
    void testGameEngine(){
        setConsoleColor(11); // Cyan for headers
        cout << "\n====================================\n";
        cout << "Running Game Engine Test\n";
        cout << "====================================\n";
        
        setConsoleColor(14); // Yellow for prompts
        string filename = "";
        cout << "Enter game file name to load: ";
        
        setConsoleColor(7); // White for input and execution
        getline(cin, filename);
        // Validate file existence
        ifstream testFile(filename);
        if (!testFile.good()) { // File not found
            MessageBox(NULL, "File not found! Import failed.", "Error", MB_OK | MB_ICONERROR | MB_TOPMOST);
            return ;
        } else { // File exists
            testFile.close();
        }
        DWORD startTime = GetTickCount();
        test_GameEngine.initializeGame(filename);
        DWORD elapsedTimeMs = GetTickCount() - startTime;

        setConsoleColor(14); // Yellow for section titles
        cout << "\nSolved time: " << elapsedTimeMs << "ms\n";
        cout << "\n" << filename << ":\n";
        cout << "------------------------\n";
        
        setConsoleColor(7); // White for grid content
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                cout << test_GameEngine.getCellCurrentChar(i, j) << " ";
            }
            cout << endl;
        }

        setConsoleColor(14); // Yellow for section titles
        cout << "\nAnswer Grid:\n";
        cout << "------------------------\n";
        
        setConsoleColor(7); // White for grid content
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                cout << test_GameEngine.getCellAnswerChar(i, j) << " ";
            }
            cout << endl;
        }
        
        setConsoleColor(10); // Green for success
        cout << "------------------------\n";
        cout << "Game engine test completed.\n";
        setConsoleColor(7); // Reset to default
    }
    
    // System test with multiple iterations, tracking max time using arrays
    void system_test(int iterations){
        setConsoleColor(11); // Cyan for headers
        cout << "\n====================================\n";
        cout << "Running System Test\n";
        cout << "Total Iterations: " << iterations << "\n";
        cout << "====================================\n";
        
        // Timing and tracking variables
        DWORD totalTimeMs = 0;
        DWORD maxTimeMs = 0;
        int maxTimeIteration = 0;
        
        // Arrays to store slowest puzzle and answer (using max possible grid size)
        char slowestPuzzle[100][100];  // Assuming grid won't exceed 100x100
        char slowestAnswer[100][100];

        // Run test iterations
        for(int i = 1; i <= iterations; i++){
            test_PuzzleGenerator.startPuzzleGeneration();
            
            // Time the initialization
            DWORD startTime = GetTickCount();
            bool solvability = test_GameEngine.initializeGame("puzzle.txt");
            DWORD elapsedTimeMs = GetTickCount() - startTime;
            totalTimeMs += elapsedTimeMs;
            for(int row = 1; row <= CURRENT_GRID_ROWS; row++){
                for(int col = 1; col <= CURRENT_GRID_COLS; col++){
                    if(test_PuzzleGenerator.getPuzzleOriginalChar(row, col)!=test_GameEngine.getCellAnswerChar(row, col)){
                        solvability = false;
                    }
                }
            }
            // Track slowest iteration
            if(elapsedTimeMs > maxTimeMs){
                maxTimeMs = elapsedTimeMs;
                maxTimeIteration = i;
                
                // Save current puzzle and answer to arrays
                for(int row = 1; row <= CURRENT_GRID_ROWS; row++){
                    for(int col = 1; col <= CURRENT_GRID_COLS; col++){
                        slowestPuzzle[row][col] = test_PuzzleGenerator.getPuzzleCurrentChar(row, col);
                        slowestAnswer[row][col] = test_GameEngine.getCellAnswerChar(row, col);
                    }
                }
            }
            
            setConsoleColor(14); // Yellow for progress
            cout << "[" << setw(3) << i << "/" << setw(3) << iterations << "] "
                 << "Time: " << setw(4) << elapsedTimeMs << "ms" << endl;

            // Check for failure
            if(!solvability){
                setConsoleColor(12); // Red for errors
                cout << "\n====================================\n";
                cout << "TEST FAILED at iteration " << i << "\n";
                cout << "====================================\n";
                
                setConsoleColor(14); // Yellow for section titles
                cout << "\nGenerated Puzzle:\n";
                cout << "------------------------\n";
                
                setConsoleColor(7); // White for content
                for(int row = 1; row <= CURRENT_GRID_ROWS; row++){
                    for(int col = 1; col <= CURRENT_GRID_COLS; col++){
                        cout << test_PuzzleGenerator.getPuzzleCurrentChar(row, col) << " ";
                    }
                    cout << endl;
                }
                
                setConsoleColor(14); // Yellow for section titles
                cout << "\nAnswer Grid:\n";
                cout << "------------------------\n";
                
                setConsoleColor(7); // White for content
                for(int row = 1; row <= CURRENT_GRID_ROWS; row++){
                    for(int col = 1; col <= CURRENT_GRID_COLS; col++){
                        cout << test_GameEngine.getCellAnswerChar(row, col) << " ";
                    }
                    cout << endl;
                }
                
                setConsoleColor(7); // Reset to default
                return;
            }
        }
        
        // Display results
        setConsoleColor(10); // Green for success summary
        cout << "\n====================================\n";
        cout << "SYSTEM TEST COMPLETED SUCCESSFULLY\n";
        cout << "====================================\n";
        cout << "Total iterations:  " << iterations << "\n";
        cout << "Total time:        " << totalTimeMs << "ms\n";
        cout << "Average time:      " << (totalTimeMs / iterations) << "ms per iteration\n";
        cout << "Slowest iteration: " << maxTimeIteration 
             << " (" << maxTimeMs << "ms)\n";
        
        // Display slowest puzzle details
        setConsoleColor(14); // Yellow for section titles
        cout << "\n====================================\n";
        cout << "SLOWEST SOLUTION (" << maxTimeMs << "ms)\n";
        cout << "====================================\n";
        
        cout << "\nPuzzle Grid:\n";
        cout << "------------------------\n";
        
        setConsoleColor(7); // White for grid content
        for(int row = 1; row <= CURRENT_GRID_ROWS; row++){
            for(int col = 1; col <= CURRENT_GRID_COLS; col++){
                cout << slowestPuzzle[row][col] << " ";
            }
            cout << endl;
        }
        
        setConsoleColor(14); // Yellow for section titles
        cout << "\nAnswer Grid:\n";
        cout << "------------------------\n";
        
        setConsoleColor(7); // White for grid content
        for(int row = 1; row <= CURRENT_GRID_ROWS; row++){
            for(int col = 1; col <= CURRENT_GRID_COLS; col++){
                cout << slowestAnswer[row][col] << " ";
            }
            cout << endl;
        }
        
        setConsoleColor(10); // Green for final status
        cout << "\nStatus:            Accept\n";
        setConsoleColor(7); // Reset to default
    }
};
