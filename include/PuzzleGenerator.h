#include<bits/stdc++.h>
#include<windows.h>
#include <conio.h>
using namespace std;

class PuzzleGenerator{
private:

    // Structure to store grid coordinates with a random value (for priority queue sorting)
    struct RandomGrid{
        int x;             // Row coordinate of the grid cell
        int y;             // Column coordinate of the grid cell
        int randomValue;   // Random value used to determine hollowing order in priority queue
    };

    // Friend function to overload < operator for RandomGrid (used by priority queue)
    // Sorts RandomGrid elements in descending order of randomValue (max-heap behavior)
    friend bool operator<(RandomGrid x, RandomGrid y){
        return x.randomValue < y.randomValue;
    }

    // Compare function for generation types (GEN_TYPE) to check compatibility
    // Rules: 
    // 1. Same types are compatible
    // 2. GEN_TYPE_BOTH is compatible with any non-empty type
    bool cmp(GenType x, GenType y){
        if(x == y) return true;
        if(x == GEN_TYPE_BOTH && y != GEN_TYPE_EMPTY) return true;
        if(y == GEN_TYPE_BOTH && x != GEN_TYPE_EMPTY) return true;
        return false;
    }

    // 2D array to store the final puzzle grid 
    char puzzleGrid[15][15];
    // 2D array to store the answer puzzle grid 
    char answerGrid[15][15];
    // Priority queue to manage grid cells by randomValue (controls hollowing order)
    priority_queue<RandomGrid> randomGridPriorityQueue;

    // Generate a random valid expression length based on remaining space and preset probabilities
    // Parameters:
    //   remain - Remaining available cells in the current direction (horizontal/vertical)
    // Returns: Randomly selected expression length (0 for empty cell, 3/5+/... for valid lengths)
    int getRandomExpressionLength(int remain) {
        // Calculate the number of optional lengths
        int cnt = 1; // Length 0 (empty cell) is always an option
        if(remain >= 3) cnt++; // Length 3 becomes an option if remaining space >=3
        if(remain >= 5) cnt += (remain - 5 + 1); // Lengths 5~remain become options if remaining space >=5
        
        // Generate a random probability value (0.0 ~ 1.0)
        double r = uniform_real(rng);
        
        // 1. Check if length 3 is selected (if remaining space >=3, based on LENGTH_3_PROBABILITY)
        if(remain >= 3 && r <  LENGTH_3_PROBABILITY) {
            return 3;
        }
        
        // 2. Select a length from 5 to remain (if available)
        // Adjust probability to ensure total probability sums to 1.0
        double remaining_prob = 1.0  - LENGTH_3_PROBABILITY;
        int other_options = remain >= 5 ? (remain - 5 + 1) : 0; // Number of options from 5 to remain
        
        if(other_options > 0) {
            // Probability for each option in 5~remain
            double prob_per_option = remaining_prob / other_options;
            
            // Normalize the random value to select among 5~remain
            double adjusted_r = (r  - LENGTH_3_PROBABILITY) / remaining_prob;
            int selected = 5 + static_cast<int>(adjusted_r * other_options);
            return min(selected, remain); // Ensure selected length does not exceed remaining space
        }
        
        // Default to empty cell if no other options are available
        return 0;
    }

    // Get a random valid expression of specified length that matches the valid mask
    // Parameters:
    //   expressionLength - Length of the target expression
    //   validExpressionMask - Bitset where 1 indicates a valid expression index in equationList
    // Returns: Random valid expression string (empty string if no valid expressions)
    string getRandomValidExpression(int expressionLength, bitset<BITSET_SIZE> validExpressionMask){
        // Count the number of valid expressions (set bits in the mask)
        int cnt = validExpressionMask.count();
        if(cnt == 0) return ""; // Return empty if no valid expressions
        
        // Calculate the maximum index for random selection (avoid out-of-bounds)
        int max_target = min(cnt, (int)equationList[expressionLength].size()) - 1;
        // Set parameter range for uniform integer distribution (0 ~ max_target)
        uniform_int.param(uniform_int_distribution<int>::param_type(0, max_target));
        int target = uniform_int(rng); // Randomly select a valid expression index
        
        // Traverse the bitset to find the target valid expression
        for(int i = validExpressionMask._Find_first(); i < validExpressionMask.size(); i = validExpressionMask._Find_next(i)){
            // Return current expression when target count reaches 0
            if(!target) return equationList[expressionLength][i];
            target--;
        }
        
        // Return empty string if no expression is found (fallback)
        return "";
    }

    // Core function to generate the initial puzzle grid (filled with valid expressions)
    // Returns: Number of non-empty cells in the initial grid
    int generatePuzzleGrid(){
        LOG << getTimestamp() << " - Enter generatePuzzleGrid(): Start generating puzzle matrix" << endl;
        // Temporary grid to store intermediate generation results (initialized with '#')
        char tempGrid[15][15];
        // 2D array to track generation type of each cell (HORIZONTAL/VERTICAL/BOTH/EMPTY)
        GenType cellGenType[15][15];

        // Initialize tempGrid and cellGenType:
        // - tempGrid filled with '#' (unfilled placeholder)
        // - cellGenType set to GEN_TYPE_EMPTY (no generation type assigned)
        for(int i = 0; i <= CURRENT_GRID_ROWS + 1; i++){
            for(int j = 0; j <= CURRENT_GRID_COLS + 1; j++){
                tempGrid[i][j] = '#';
                cellGenType[i][j] = GEN_TYPE_EMPTY;
            }
        }

        // Flag to check if grid was updated in the current iteration (controls loop)
        bool isGridUpdating = true;
        // Iterate until no more valid updates can be made to the grid
        while(isGridUpdating){
            isGridUpdating = false; // Reset flag at start of iteration

            // Traverse each cell in the grid (1-based index for valid cells)
            for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
                for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                    // ------------------------------ Horizontal Expression Generation ------------------------------
                    // 50% chance to attempt horizontal generation (random 0 or 1)
                    uniform_int.param(uniform_int_distribution<int>::param_type(0, 1));
                    if(uniform_int(rng) == 0){
                        bool isHorizontalValid = true; // Flag for horizontal generation validity
                        // Get random expression length for horizontal direction
                        int expressionLength = getRandomExpressionLength(CURRENT_GRID_COLS - j + 1);
                        if(expressionLength == 0) isHorizontalValid = false; // Skip if length 0 (empty)

                        string str = ""; // String to store existing characters in the target horizontal range

                        // Check boundary validity:
                        // - Left neighbor (j-1) must be empty (no overlapping with left expressions)
                        // - Right boundary (j+expressionLength) must be empty (no overlapping with right expressions)
                        if(cellGenType[i][j-1] != GEN_TYPE_EMPTY || cellGenType[i][j+expressionLength] != GEN_TYPE_EMPTY)
                            isHorizontalValid = false;

                        // Check vertical compatibility:
                        // - No conflicting vertical generation types (HORIZONTAL) in top/bottom neighbors
                        // - No unfilled ('#') cells with vertical neighbors (avoids broken vertical expressions)
                        for(int k = 0; k < expressionLength; k++){
                            if(cmp(cellGenType[i+1][j+k], GEN_TYPE_HORIZONTAL) || cmp(cellGenType[i-1][j+k], GEN_TYPE_HORIZONTAL)){
                                isHorizontalValid = false;
                                break;
                            }
                            if(tempGrid[i][j+k] == '#' && (cmp(cellGenType[i-1][j+k], GEN_TYPE_VERTICAL) || cmp(cellGenType[i+1][j+k], GEN_TYPE_VERTICAL))){
                                isHorizontalValid = false;
                                break;
                            }
                            str += tempGrid[i][j+k]; // Collect existing characters for mask filtering
                        }

                        // If horizontal generation is valid, proceed to fill the grid
                        if(isHorizontalValid){
                            // Initialize mask to all 1s (all expressions are valid initially)
                            bitset<BITSET_SIZE> validExpressionMask;
                            validExpressionMask.reset();
                            validExpressionMask.flip();
                            
                            // Filter mask to retain only expressions matching the existing characters (str)
                            validExpressionMask = filterExpressionByBit(str, validExpressionMask);

                            // Update grid only if:
                            // 1. Grid hasn't been updated yet in this iteration, OR
                            // 2. The mask has fewer valid expressions than total (ensures progress)
                            // 3. There is at least one valid expression (mask is not empty)
                            if((!isGridUpdating || validExpressionMask.count() != equationList[expressionLength].size()) && validExpressionMask.any()){
                                isGridUpdating = true; // Mark grid as updated
                                // Get a random valid expression matching the mask
                                string selectedExpression = getRandomValidExpression(expressionLength, validExpressionMask);
                                
                                // Fill the horizontal range with the selected expression and update generation types
                                for(int k = 0; k < expressionLength; k++){
                                    tempGrid[i][j+k] = selectedExpression[k];
                                    // Update generation type: BOTH if already VERTICAL, else HORIZONTAL
                                    if(cellGenType[i][j+k] == GEN_TYPE_VERTICAL || cellGenType[i][j+k] == GEN_TYPE_BOTH)
                                        cellGenType[i][j+k] = GEN_TYPE_BOTH;
                                    else
                                        cellGenType[i][j+k] = GEN_TYPE_HORIZONTAL;
                                }
                            }
                        }
                    }

                    // ------------------------------ Vertical Expression Generation ------------------------------
                    // 50% chance to attempt vertical generation (random 0 or 1)
                    uniform_int.param(uniform_int_distribution<int>::param_type(0, 1));
                    if(uniform_int(rng) == 0){
                        bool isVerticalValid = true; // Flag for vertical generation validity
                        // Get random expression length for vertical direction
                        int expressionLength = getRandomExpressionLength(CURRENT_GRID_ROWS - i + 1);
                        if(expressionLength == 0) isVerticalValid = false; // Skip if length 0 (empty)

                        string str = ""; // String to store existing characters in the target vertical range

                        // Check boundary validity:
                        // - Top neighbor (i-1) must be empty (no overlapping with top expressions)
                        // - Bottom boundary (i+expressionLength) must be empty (no overlapping with bottom expressions)
                        if(cellGenType[i-1][j] != GEN_TYPE_EMPTY || cellGenType[i+expressionLength][j] != GEN_TYPE_EMPTY)
                            isVerticalValid = false;

                        // Check horizontal compatibility:
                        // - No conflicting horizontal generation types (VERTICAL) in left/right neighbors
                        // - No unfilled ('#') cells with horizontal neighbors (avoids broken horizontal expressions)
                        for(int k = 0; k < expressionLength; k++){
                            if(cmp(cellGenType[i+k][j-1], GEN_TYPE_VERTICAL) || cmp(cellGenType[i+k][j+1], GEN_TYPE_VERTICAL)){
                                isVerticalValid = false;
                                break;
                            }
                            if(tempGrid[i+k][j] == '#' && (cmp(cellGenType[i+k][j-1], GEN_TYPE_HORIZONTAL) || cmp(cellGenType[i+k][j+1], GEN_TYPE_HORIZONTAL))){
                                isVerticalValid = false;
                                break;
                            }
                            str += tempGrid[i+k][j]; // Collect existing characters for mask filtering
                        }

                        // If vertical generation is valid, proceed to fill the grid
                        if(isVerticalValid){
                            // Initialize mask to all 1s (all expressions are valid initially)
                            bitset<BITSET_SIZE> validExpressionMask;
                            validExpressionMask.reset();
                            validExpressionMask.flip();
                            
                            // Filter mask to retain only expressions matching the existing characters (str)
                            validExpressionMask = filterExpressionByBit(str, validExpressionMask);

                            // Update grid only if:
                            // 1. Grid hasn't been updated yet in this iteration, OR
                            // 2. The mask has fewer valid expressions than total (ensures progress)
                            // 3. There is at least one valid expression (mask is not empty)
                            if((!isGridUpdating || validExpressionMask.count() != equationList[expressionLength].size()) && validExpressionMask.any()){
                                isGridUpdating = true; // Mark grid as updated
                                // Get a random valid expression matching the mask
                                string selectedExpression = getRandomValidExpression(expressionLength, validExpressionMask);
                                
                                // Fill the vertical range with the selected expression and update generation types
                                for(int k = 0; k < expressionLength; k++){
                                    tempGrid[i+k][j] = selectedExpression[k];
                                    // Update generation type: BOTH if already HORIZONTAL, else VERTICAL
                                    if(cellGenType[i+k][j] == GEN_TYPE_HORIZONTAL || cellGenType[i+k][j] == GEN_TYPE_BOTH)
                                        cellGenType[i+k][j] = GEN_TYPE_BOTH;
                                    else
                                        cellGenType[i+k][j] = GEN_TYPE_VERTICAL;
                                }
                            }
                        }
                    }
                }
            }
        }

        // Count non-empty cells and copy tempGrid to puzzleGrid:
        // - Convert remaining '#' (unfilled) to '.' (empty cell in final puzzle)
        int nonEmptyCellCount = CURRENT_GRID_ROWS * CURRENT_GRID_COLS;
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                if(tempGrid[i][j] == '#'){
                    tempGrid[i][j] = '.'; // Mark unfilled cells as empty
                    nonEmptyCellCount--;  // Decrement non-empty count
                }
                puzzleGrid[i][j] = tempGrid[i][j]; // Copy to final puzzle grid
                answerGrid[i][j] = tempGrid[i][j];
            }
        }

        // Log initial grid details after generation
        LOG << getTimestamp() << " - generatePuzzleGrid(): Matrix generated (ready for hollowing), non-empty cells: " << nonEmptyCellCount << endl;
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            string rowLog = "";
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                rowLog += puzzleGrid[i][j];
            }
            LOG << getTimestamp() << " - Row " << setw(2) << i << ": " << rowLog << endl;
        }

        return nonEmptyCellCount; // Return number of non-empty cells
    }

    // Check if a cell can be hollowed (converted to '.') without breaking valid expressions
    // Logic: Ensure the cell is uniquely determined (no other possible characters fit)
    // Parameters:
    //   x - Row coordinate of the cell to check
    //   y - Column coordinate of the cell to check
    // Returns: true if cell can be hollowed, false otherwise
    bool checkCellValidity(int x, int y){
        char originalChar = puzzleGrid[x][y]; // Save original character (restore if invalid)
        puzzleGrid[x][y] = '#'; // Temporarily mark cell as unfilled for mask checking

        int start, end; // Start/end indices of the expression containing the cell
        string str;     // Expression string containing the cell
        bitset<BITSET_SIZE> validExpressionMask; // Mask for valid expressions

        // ------------------------------ Check Horizontal Expression ------------------------------
        start = end = y;
        // Expand left to find start of horizontal expression (stop at empty cell '.' or grid boundary)
        while(start != 1 && puzzleGrid[x][start-1] != '.') start--;
        // Expand right to find end of horizontal expression (stop at empty cell '.' or grid boundary)
        while(end != CURRENT_GRID_COLS && puzzleGrid[x][end+1] != '.') end++;

        // If horizontal expression exists (start != end), check uniqueness
        if(start != end){
            str = "";
            // Build the horizontal expression string (including the temporary '#')
            for(int i = start; i <= end; i++) str += puzzleGrid[x][i];
            
            // Initialize mask to all 1s and filter by the expression string
            validExpressionMask.reset();
            validExpressionMask.flip();
            validExpressionMask = filterExpressionByBit(str, validExpressionMask);
            
            // Check if any other character (excluding original) can fit in the cell:
            // If yes, cell is not unique → cannot be hollowed
            for(int i = 0; i <= 14; i++){
                if(codeToChar(i) == originalChar) continue; // Skip the original character (we check other possible characters)
                // If there's any valid expression with a different character at this position, cell is not unique
                if((validExpressionMask & expressionFilter[str.size()][y - start][i]).any()){
                    puzzleGrid[x][y] = originalChar; // Restore original character
                    return false; // Cannot hollow this cell
                }
            }
        }

        

        // ------------------------------ Check Vertical Expression ------------------------------
        start = end = x;
        // Expand up to find start of vertical expression (stop at empty cell '.' or grid boundary)
        while(start != 1 && puzzleGrid[start-1][y] != '.') start--;
        // Expand down to find end of vertical expression (stop at empty cell '.' or grid boundary)
        while(end != CURRENT_GRID_ROWS && puzzleGrid[end+1][y] != '.') end++;

        // If vertical expression exists (start != end), check uniqueness
        if(start != end){
            str = "";
            // Build the vertical expression string (including the temporary '#')
            for(int i = start; i <= end; i++) str += puzzleGrid[i][y];
            
            // Initialize mask to all 1s and filter by the expression string
            validExpressionMask.reset();
            validExpressionMask.flip();
            validExpressionMask = filterExpressionByBit(str, validExpressionMask);
            
            // Check if any other character (excluding original) can fit in the cell:
            // If yes, cell is not unique → cannot be hollowed
            for(int i = 0; i <= 14; i++){
                if(codeToChar(i) == originalChar) continue; // Skip the original character
                // If there's any valid expression with a different character at this position, cell is not unique
                if((validExpressionMask & expressionFilter[str.size()][x - start][i]).any()){
                    puzzleGrid[x][y] = originalChar; // Restore original character
                    return false; // Cannot hollow this cell
                }
            }
        }

        LOG << getTimestamp() << " - checkCellValidity(): Hollowed cell at (Row: " << x << ", Col: " << y << ")" << endl;
        return true;
    }

    // Finalize the puzzle by hollowing non-unique cells (convert to '.') and save to file
    // Returns: 0 (success flag, no specific error code)
    int finalizePuzzleGrid(){
        LOG << getTimestamp() << " - Enter finalizePuzzleGrid(): Start hollowing puzzle matrix" << endl;

        // Log the puzzle grid BEFORE hollowing (for debugging/tracking)
        LOG << getTimestamp() << " - finalizePuzzleGrid(): Matrix BEFORE hollowing:" << endl;
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            string rowLog = "";
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                rowLog += puzzleGrid[i][j];
            }
            LOG << getTimestamp() << " - Row " << setw(2) << i << ": " << rowLog << endl;
        }

        // Populate the priority queue with non-empty cells ('.' skipped)
        // Each cell is assigned a random value to determine hollowing order
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                if(puzzleGrid[i][j] == '.') continue; // Skip already empty cells
                // Generate a random integer (full range of int) for priority sorting
                uniform_int.param(uniform_int_distribution<int>::param_type(0, INT_MAX));
                randomGridPriorityQueue.push({i, j, uniform_int(rng)});
            }
        }

        LOG << getTimestamp() << " - finalizePuzzleGrid(): Start hollowing cells (coordinates logged below)" << endl;
        // Process cells in priority queue order (max-heap: highest randomValue first)
        while(!randomGridPriorityQueue.empty()){
            RandomGrid currentCell = randomGridPriorityQueue.top(); // Get cell with highest priority
            randomGridPriorityQueue.pop(); // Remove from queue after retrieval
            // Check if cell can be hollowed (calls checkCellValidity internally)
            checkCellValidity(currentCell.x, currentCell.y);
        }

        // Log the puzzle grid AFTER hollowing (final state before saving)
        LOG << getTimestamp() << " - finalizePuzzleGrid(): Matrix AFTER hollowing:" << endl;
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            string rowLog = "";
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                rowLog += puzzleGrid[i][j];
            }
            LOG << getTimestamp() << " - Row " << setw(2) << i << ": " << rowLog << endl;
        }

        // Save the finalized puzzle grid to "puzzle.txt"
        ofstream outFile("puzzle.txt");
        for(int i = 1; i <= CURRENT_GRID_ROWS; i++){
            for(int j = 1; j <= CURRENT_GRID_COLS; j++){
                outFile << puzzleGrid[i][j]; // Write each cell to file (no spaces)
            }
            outFile << endl; // New line after each row
        }
        outFile.close(); // Close file to ensure data is flushed

        LOG << getTimestamp() << " - finalizePuzzleGrid(): Hollowed matrix saved to puzzle.txt" << endl;
        return 0;
    }
public:
    // Public entry point to start the full puzzle generation process
    void startPuzzleGeneration(){
        // Log the start of the entire generation workflow
        LOG << getTimestamp() << " - Enter startPuzzleGeneration(): Start full puzzle generation process" << endl;
        cout << "Generating puzzle, please wait..." << endl; // User-facing progress prompt
        
        // Retry generation until the grid meets the difficulty requirement (enough non-empty cells)
        while(1){
            // Step 1: Generate initial filled grid and count non-empty cells
            int nonEmptyCells = generatePuzzleGrid();
            
            // Check if the grid meets the difficulty threshold (predefined by puzzleDifficulty)
            if(nonEmptyCells >= puzzleDifficulty){ 
                // Step 2: Finalize grid by hollowing non-unique cells and save
                finalizePuzzleGrid();
                // Log successful completion and notify user
                LOG << getTimestamp() << " - startPuzzleGeneration(): Puzzle generation completed" << endl;
                cout << "Puzzle generated successfully." << endl; // User-facing success message
                break; // Exit loop (generation complete)
            } else {
                // Log retry reason (not enough non-empty cells) and notify user
                LOG << getTimestamp() << " - startPuzzleGeneration(): Retrying generation (non-empty cells: " << nonEmptyCells << " < required: " << puzzleDifficulty << ")" << endl;
                // cout << "Retrying to meet difficulty requirements..." << endl; // User-facing retry prompt
            }
        }
    }

    // Get the current character of a specified cell (e.g., '1', '+', '#')
    char getPuzzleCurrentChar(int x, int y){
        return puzzleGrid[x][y];
    }
    char getPuzzleOriginalChar(int x, int y){
        return answerGrid[x][y];
    }
}puzzleGenerator; // Global instance of PuzzleGenerator (ready for use)
