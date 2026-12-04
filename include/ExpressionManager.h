#include<bits/stdc++.h>
#include<windows.h>
#include <conio.h>
using namespace std;

class ExpressionManager{
private:
    // Stores the integer result of a validated expression 
    int calculatedResult=0;
    // Stores the left part (before '=') of valid expressions 
    vector<string> validExpressionPrefixes;
    // Stores the right part (after '=') of valid expressions (matches validExpressionPrefixes one-to-one)
    vector<int> validExpressionResults;
    // Temporary buffer to build the expression string recursively
    string currentBuildingExpression;
    // Temporary buffer to store numeric values parsed from the expression
    double numbers[15];
    // Temporary buffer to store operators parsed from the expression 
    char operators[15];

    // ------------------------------ Private Function Implementations ------------------------------

    // Performs arithmetic operation based on the given operator
    // Parameters:
    //   x - First operand
    //   y - Second operand
    //   c - Operator (+, -, *, /)
    // Returns: Result of x [operator] y
    double calc(double x, double y, char c) {
        if (c == '+') return x + y;
        if (c == '-') return x - y;
        if (c == '*') return x * y;
        if (c == '/') return x / y;
        return 0; // Should not reach here with valid input
    }
    // Validates if the expression is mathematically correct
    // Parameters:
    //   equalPos - Position of '=' in the expression string
    //   expectedResultLen - Expected length of the result 
    // Returns: true if valid, false otherwise
    bool validateExpression(int equalPos, int expectedResultLen ) {
        // Tracks type of last parsed token (0 = operator, 1 = number)
        int lastTokenType = 0;
        // Counters for numbers and operators arrays
        int numCount = 0, operatorsCount = 0;

        // Parse the expression up to the '=' sign
        for (int i = 0; i <= equalPos - 1; i++) {
            // Handle numeric characters
            if (getCharTokenType(currentBuildingExpression[i]) == TOKEN_NUMBER) {
                // Continue building current number if last token was also a number
                if (lastTokenType == 1) {
                    numbers[numCount] = numbers[numCount] * 10 + (currentBuildingExpression[i] - '0');
                } 
                // Start new number if last token was an operator
                else {
                    numbers[++numCount] = currentBuildingExpression[i] - '0';
                }
                lastTokenType = 1;
            }
            // Handle operators
            else {
                // Handle multiplication and division (higher precedence)
                if (getCharTokenType(currentBuildingExpression[i]) == TOKEN_MULT_DIV) {
                    // Evaluate previous high-precedence operator if exists
                    if (getCharTokenType(operators[operatorsCount]) == TOKEN_MULT_DIV) {
                        numbers[numCount - 1] = calc(numbers[numCount - 1], numbers[numCount], operators[operatorsCount]);
                        numCount--;
                        operatorsCount--;
                    }
                    operators[++operatorsCount] = currentBuildingExpression[i];
                }
                // Handle addition and subtraction (lower precedence)
                else if (getCharTokenType(currentBuildingExpression[i]) == TOKEN_ADD_SUB) {
                    // Evaluate all remaining operators in stack
                    while (operatorsCount != 0) {
                        numbers[numCount - 1] = calc(numbers[numCount - 1], numbers[numCount], operators[operatorsCount]);
                        numCount--;
                        operatorsCount--;
                    }
                    operators[++operatorsCount] = currentBuildingExpression[i];
                }
                lastTokenType = 0;
            }
        }

        // Evaluate any remaining operators in the stack
        while (operatorsCount != 0) {
            numbers[numCount - 1] = calc(numbers[numCount - 1], numbers[numCount], operators[operatorsCount]);
            numCount--;
            operatorsCount--;
        }

        // Check if result is a valid integer
        int integerResult = (numbers[1] == static_cast<int>(numbers[1])) ? static_cast<int>(numbers[1]) : -1;
        if (integerResult == -1) {
            return false; // Reject non-integer results
        }

        // Validate result length matches expected length
        calculatedResult = integerResult;
        if ((integerResult == 0 && expectedResultLen == 1) || 
            (expectedResultLen == static_cast<int>(log10(integerResult) + 1))) {
            return true;
        }
        
        return false;
    }
    
    // Recursively generates all possible expression candidates of specified length
    // Parameters:
    //   num - Target length of the expression
    //   now - Current position in the expression string being built
    //   equal - Whether the '=' sign has been added already
    void generateExpressionCandidates(int num, int now, bool equal) {
        // Validate and count expression when '=' is present
        if (equal) {
            if (validateExpression(now - 1, num - now)) {
                validEquationCount[num]++; // Increment valid equation counter
                validExpressionPrefixes.push_back(currentBuildingExpression.substr(0, now));
                validExpressionResults.push_back(calculatedResult);
            }
            equationTotalCount[num]++; // Increment total generated counter
            return;
        }

        // Handle case where only 2 characters remain (must add '=')
        if (num == now + 2 && !equal) {
            // Only add '=' if previous character is a number
            if (getCharTokenType(currentBuildingExpression[now - 1]) == TOKEN_NUMBER) {
                currentBuildingExpression[now] = '=';
                generateExpressionCandidates(num, now + 1, true);
                currentBuildingExpression[now] = ' '; // Backtrack
            }
            return; // No valid expressions possible if conditions not met
        }

        // Special case: generate 3-character expressions (e.g., "0=0")
        if (num == 3) {
            for (char i = '0'; i <= '9'; i++) {
                currentBuildingExpression[0] = i;
                currentBuildingExpression[1] = '=';
                generateExpressionCandidates(3, 2, true);
                currentBuildingExpression[0] = ' '; // Backtrack
                currentBuildingExpression[1] = ' '; // Backtrack
            }
            return;
        }

        // Skip 4-character expressions (no valid structure possible)
        if (num == 4) {
            return;
        }

        // Add '0' (only if previous character is a number and not first position)
        if (now != 0 && getCharTokenType(currentBuildingExpression[now - 1]) == TOKEN_NUMBER) {
            currentBuildingExpression[now] = '0';
            generateExpressionCandidates(num, now + 1, equal);
            currentBuildingExpression[now] = ' '; // Backtrack
        }

        // Add digits 1-9 (no leading zero issues)
        for (char i = '1'; i <= '9'; i++) {
            currentBuildingExpression[now] = i;
            generateExpressionCandidates(num, now + 1, equal);
            currentBuildingExpression[now] = ' '; // Backtrack
        }

        // Add operators and '=' (if valid position)
        if (!equal && now != 0 && getCharTokenType(currentBuildingExpression[now - 1]) == TOKEN_NUMBER) {
            // Add arithmetic operators
            currentBuildingExpression[now] = '+';
            generateExpressionCandidates(num, now + 1, equal);
            
            currentBuildingExpression[now] = '-';
            generateExpressionCandidates(num, now + 1, equal);
            
            currentBuildingExpression[now] = '*';
            generateExpressionCandidates(num, now + 1, equal);
            
            currentBuildingExpression[now] = '/';
            generateExpressionCandidates(num, now + 1, equal);
            
            currentBuildingExpression[now] = ' '; // Backtrack after operators

            // Add '=' if enough characters remain for result
            if ((num + 1) / 2 <= now) {
                currentBuildingExpression[now] = '=';
                generateExpressionCandidates(num, now + 1, true);
                currentBuildingExpression[now] = ' '; // Backtrack
            }
            // str index: 0 1 2 3 4 5 6 ...
            // For length=5: '=' can't be at index 2 (need at least 1 character for result), start at index 3
            // For length=6: '=' starts at index 3
            // For length=7: '=' starts at index 4
            // Formula: (num + 1)/2 <= now ensures enough result length
        }
    }

    // Generates all valid expressions of lengths 3 to 10 and writes to file
    void generateAllExpressions() {
        LOG << getTimestamp() << " - Starting generateAllExpressions" << endl;
        const string fileName = "equation.txt";

        system("cls");
        cout << "Generating expressions, please wait..." << endl;
        cout << "======================================" << endl;

        // Clear existing file content
        ofstream clearFile(fileName, std::ios::out | std::ios::trunc);
        clearFile.close();
        LOG << getTimestamp() << " - Cleared existing equation.txt" << endl;
        
        ofstream appendFile(fileName, std::ios::out | std::ios::app);
        
        // Generate expressions for each length from 3 to 10
        for (int i = 3; i <= 10; i++) {
            LOG << getTimestamp() << " - Generating expressions of length " << i << endl;
            
            currentBuildingExpression = "               "; // Initialize string buffer
            validExpressionPrefixes.clear();       // Clear temporary storage
            validExpressionResults.clear();            // Clear temporary storage
            generateExpressionCandidates(i, 0, false);
            
            // Write results for current length
            appendFile << i << endl; // Mark current length
            for (int j = 0; j < validExpressionResults.size(); j++) {
                appendFile << validExpressionPrefixes[j] << validExpressionResults[j] << "\n";
            }
            appendFile << -1 << endl; // Mark end of current length
            
            // Update console with progress
            cout << "Finished length " << i << ". Valid: " << validEquationCount[i] 
                << ", Total: " << equationTotalCount[i] << endl;

            LOG << getTimestamp() << " - Finished length " << i << ". Valid: " << validEquationCount[i] 
                << ", Total: " << equationTotalCount[i] << endl;
        }
        
        // Write statistical summary
        for (int i = 3; i <= 10; i++) {
            appendFile << i << " " << validEquationCount[i] << " " << equationTotalCount[i] << endl;
        }
        
        appendFile.close();
        LOG << getTimestamp() << " - Completed generateAllExpressions" << endl;
    }
    
public:
    // Load expressions from "equation.txt" into memory (equationList and expressionFilter)
    void loadExpressionsFromFile(){
        LOG << getTimestamp() << " - Starting loadExpressionsFromFile" << endl;
        ifstream inputFile("equation.txt");
        
        if (!inputFile.is_open()) {
            string error = "Cannot open equation.txt!";
            LOG << getTimestamp() << " - Error: " << error << endl;
            return ;
        }
        
        int now, num;
        string str = "";
        
        // Load expressions of length 3 to 10
        for(int i = 3; i <= 10; i++){
            inputFile >> now;
            num = 0;
            
            // Read until marker "-1" (end of current length expressions)
            while(inputFile >> str){
                if(str == "-1") break;
                equationList[i].push_back(str);  // Add expression to list
                // Update expressionFilter (filter by length, position, character code, index)
                for(int j = 0; j < i; j++){
                    expressionFilter[i][j][charToCode(str[j])][num] = 1;
                }
                
                num++;
            }
            
         }
        inputFile.close();
        if(equationList[10].size()<BITSET_SIZE-1){
            LOG << getTimestamp() << " - equation.txt is incomplete" << endl;
            int result = MessageBox(NULL, 
                "equation.txt is incomplete or corrupted.\nOtherwise the game will have unpredictable errors.\nGenerate new file now?", 
                "File Error", 
                MB_YESNO | MB_ICONWARNING);
            
            if(result == IDYES){
                generateAllExpressions();  // Regenerate complete file
                // Reload after regeneration
                inputFile.close();
                loadExpressionsFromFile();
                return;
            } else {
                LOG << getTimestamp() << " - User declined regeneration" << endl;
                return;
            }
        }
        LOG << getTimestamp() << " - Completed loadExpressionsFromFile" << endl;
        return ;
    }
    // Regenerate "equation.txt" (with backup of original file and user confirmation)
    void regenerateExpressionFile() {
        LOG << getTimestamp() << " - Start regenerating expression file" << endl;
        
        // Show user confirmation dialog (warn about time consumption)
        int result = MessageBox(NULL, 
            "This operation will regenerate equation.txt and may take a long time. Are you sure?", 
            "Warning", 
            MB_YESNO | MB_ICONWARNING | MB_TOPMOST);

        if (result == IDYES) {
            LOG << getTimestamp() << " - User confirmed regeneration" << endl;

            // Regenerate new expressions and load into memory
            generateAllExpressions();
            loadExpressionsFromFile();

            LOG << getTimestamp() << " - equation.txt regeneration completed" << endl;
            // Show success message to user
            MessageBox(NULL, 
                "equation.txt has been regenerated successfully.", 
                "Success", 
                MB_OK | MB_TOPMOST);
        } else {
            LOG << getTimestamp() << " - User cancelled expression file regeneration" << endl;
        }
    } 
    // 1. Write configuration parameters to "setting.txt" (call after adjusting settings)
    void writeSettingsToFile() {
        ofstream settingsFile("setting.txt");
        // Check if file opens successfully
        if (!settingsFile.is_open()) {
            LOG << getTimestamp() << " - ERROR: Failed to open setting.txt for writing" << endl;
            MessageBox(NULL, "Failed to save settings!", "Error", MB_OK | MB_ICONERROR);
            return;
        }
        // Write all configuration parameters (correspond to global variables one-to-one)
        settingsFile << CURRENT_GRID_ROWS << endl;       // Grid row count
        settingsFile << CURRENT_GRID_COLS << endl;       // Grid column count
        settingsFile << puzzleDifficulty << endl;        // Puzzle difficulty (non-empty cell count)
        settingsFile << LENGTH_3_PROBABILITY << endl;    // Probability of length-3 expressions
        settingsFile.close();
        // Log saved configuration details
        LOG << getTimestamp() << " - Settings saved to setting.txt: Rows=" << CURRENT_GRID_ROWS 
            << ", Cols=" << CURRENT_GRID_COLS << ", Difficulty=" << puzzleDifficulty 
            << ", Len3Prob=" << fixed << setprecision(2) << LENGTH_3_PROBABILITY << endl;
    }
    // 2. Read configuration parameters from "setting.txt" (call on program start/quick start)
    void readSettingsFromFile() {
        ifstream settingsFile("setting.txt");
        // If file does not exist, use global default settings and initialize the file
        if (!settingsFile.is_open()) {
            LOG << getTimestamp() << " - setting.txt not found, using global default settings" << endl;
            writeSettingsToFile();
            return;
        }
        // Read parameters in the same order as writing, overwrite global variables
        settingsFile >> CURRENT_GRID_ROWS;
        settingsFile >> CURRENT_GRID_COLS;
        settingsFile >> puzzleDifficulty;
        settingsFile >> LENGTH_3_PROBABILITY;
        settingsFile.close();
        // Make sure the setting satisfiy the requirement
        if (5 <= CURRENT_GRID_ROWS && CURRENT_GRID_ROWS <= 10);
        else {
            LOG << getTimestamp() << " - Grid rows changed from "  << CURRENT_GRID_ROWS << " to " << 10 << endl;
            CURRENT_GRID_ROWS = 10;
        }
        if (5 <= CURRENT_GRID_COLS && CURRENT_GRID_COLS <= 10);
        else {
            LOG << getTimestamp() << " - Grid cols changed from "  << CURRENT_GRID_COLS << " to " << 10 << endl;
            CURRENT_GRID_COLS = 10;
        }
        if (10 <= puzzleDifficulty && puzzleDifficulty <= CURRENT_GRID_ROWS * CURRENT_GRID_COLS / 2 + min ( CURRENT_GRID_ROWS  , CURRENT_GRID_COLS ) );
        else {
            LOG << getTimestamp() << " - Puzzle difficulty changed from " << puzzleDifficulty << " to " << CURRENT_GRID_ROWS*CURRENT_GRID_COLS/2 << endl;
            puzzleDifficulty = CURRENT_GRID_ROWS * CURRENT_GRID_COLS / 2 ;
        }
        if (0.0 <= LENGTH_3_PROBABILITY && LENGTH_3_PROBABILITY <= 0.5);
        else {
            LOG << getTimestamp() << " - Length-3 probability changed from " << fixed << setprecision(2) << LENGTH_3_PROBABILITY << " to " << 0.01 << endl;
            LENGTH_3_PROBABILITY = 0.01;
        }
        writeSettingsToFile();
        // Log loaded configuration details
        LOG << getTimestamp() << " - Settings loaded from setting.txt: Rows=" << CURRENT_GRID_ROWS 
            << ", Cols=" << CURRENT_GRID_COLS << ", Difficulty=" << puzzleDifficulty 
            << ", Len3Prob=" << fixed << setprecision(2) << LENGTH_3_PROBABILITY << endl;
    }

}expressionManager;