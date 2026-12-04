#include<bits/stdc++.h>
#include<windows.h>
#include <conio.h>
using namespace std;


class GameEngine{
private:
    // Structure to store 2D coordinates (row x, column y) of grid cells
    struct Position{
        int x,y;
    };
    // Structure to store detailed information of each grid cell
    struct Cell{
        char originalChar;   // Original character from loaded puzzle file (unchanged)
        char currentChar;    // Current character displayed/modified by the user
        char answerChar;     // Correct answer character for the cell (initially ' ')
        bool isVisited;      // Flag to mark if the cell has been processed in solving
        CellState cellState; // State of the cell (CELL_EMPTY/CELL_TO_FILL/CELL_FIXED)
        int horizontalEqId;  // ID of the horizontal equation this cell belongs to (0 if none)
        int verticalEqId;    // ID of the vertical equation this cell belongs to (0 if none)
        bool isAvailable[15];// Array to mark available characters (0~14 map to valid tokens)
        int availableCount;  // Count of available characters for the cell

        // Initialize cell properties with a given original character
        void init(char c){
            originalChar=c,currentChar=c,answerChar=c;
            isVisited=false;
            if(originalChar=='.')cellState=CELL_EMPTY;
            else if(originalChar=='#')cellState=CELL_TO_FILL,answerChar=' ';
            else cellState=CELL_FIXED;
            horizontalEqId=0,verticalEqId=0;
            memset(isAvailable,true,sizeof isAvailable);
            availableCount=15;
        }
    };
    // Structure to store information of a single equation (horizontal or vertical)
    struct Equation{
        string equationStr;   // The equation string (e.g., "1+2=3")
        int rowOrColIndex;    // Row index (for horizontal) or column index (for vertical)
        int startIndex;       // Start position (column for horizontal, row for vertical)
        int endIndex;         // End position (column for horizontal, row for vertical)
        bitset<BITSET_SIZE>validMask; // Bitset marking valid expressions matching this equation

        // Initialize equation properties to default values
        void init(){
            equationStr="";
            rowOrColIndex=0;
            startIndex=0,endIndex=0;
            validMask.reset();
            validMask.flip();
        }
    };
    // Structure for a queue to manage cells to be solved (FIFO order)
    struct CellQueue{
        Position data[maxn]; // Array to store queue elements (cell coordinates)
        int front;           // Front pointer (points to the first element)
        int rear;            // Rear pointer (points to the last element)

        // Clear the queue (reset front and rear pointers)
        void clear(){
            front=1,rear=0;
        }

        // Get the front element without removing it
        Position now(){
            return data[front];
        }

        // Push a new element (cell coordinates) to the end of the queue
        void push(Position num){
            data[++rear]=num;
            return ;
        }

        // Pop and return the front element of the queue
        Position pop(){
            return data[front++];
        }

        // Check if the queue is empty (front > rear means empty)
        bool empty(){
            return front<=rear?false:true;
        }

    };

    Equation horizontalEquations[3*105]; // Array to store all horizontal equations
    Equation verticalEquations[3*105];   // Array to store all vertical equations
    Cell gamePuzzleGrid[105][105];       // 2D array to store the game's puzzle grid (max 105x105)
    int horizontalEquationCount;         // Total count of horizontal equations
    int verticalEquationCount;           // Total count of vertical equations
    CellQueue solveQueue; // Queue to store cells that can be solved (availableCount == 1)

    // Initialize horizontal and vertical equations by parsing the puzzle grid
    // Groups consecutive non-empty cells into equations and sets their valid masks
    void initializeExpressions(){
        LOG << getTimestamp() << " - Enter initializeExpressions(): Start initializing horizontal/vertical equations" << endl;
        
        // Step 1: Extract horizontal equations (traverse row by row)
        for(int i=1;i<=CURRENT_GRID_ROWS;i++){
            for(int j=1;j<=CURRENT_GRID_COLS;j++){
                // Skip empty cells (CELL_EMPTY)
                if(gamePuzzleGrid[i][j].cellState==CELL_EMPTY)continue;
                // Start a new horizontal equation if:
                // - Left neighbor is empty (CELL_EMPTY) 
                // - Right neighbor is non-empty (not CELL_EMPTY)
                if(gamePuzzleGrid[i][j-1].cellState==CELL_EMPTY&&gamePuzzleGrid[i][j+1].cellState!=CELL_EMPTY){
                    horizontalEquationCount++; // Increment horizontal equation count
                    horizontalEquations[horizontalEquationCount].init(); // Initialize new equation
                    horizontalEquations[horizontalEquationCount].rowOrColIndex=i; // Set row index for this equation
                    horizontalEquations[horizontalEquationCount].startIndex=j; // Set start column of the equation
                    string str=""; // Temporary string to build the equation
                    int currentPosition=j; // Track the end column of the equation

                    // Expand right to collect all consecutive non-empty cells
                    for(;j<=CURRENT_GRID_COLS;j++){
                        if(gamePuzzleGrid[i][j].cellState==CELL_EMPTY)break; // Stop at empty cell
                        else{
                            str += gamePuzzleGrid[i][j].currentChar; // Add cell's character to equation string
                            currentPosition=j; // Update end position
                            gamePuzzleGrid[i][j].horizontalEqId=horizontalEquationCount; // Assign equation ID to cell
                        }
                    }

                    // Set end position, equation string, and valid mask for the horizontal equation
                    horizontalEquations[horizontalEquationCount].endIndex=currentPosition;
                    horizontalEquations[horizontalEquationCount].equationStr=str;
                    // Filter valid expressions that match the equation string (using filterExpressionByBit)
                    horizontalEquations[horizontalEquationCount].validMask=filterExpressionByBit(str,horizontalEquations[horizontalEquationCount].validMask);
                }
            }
        }

        // Step 2: Extract vertical equations (traverse column by column)
        for(int j=1;j<=CURRENT_GRID_COLS;j++){
            for(int i=1;i<=CURRENT_GRID_ROWS;i++){
                // Skip empty cells (CELL_EMPTY)
                if(gamePuzzleGrid[i][j].cellState==CELL_EMPTY)continue;
                // Start a new vertical equation if:
                // - Top neighbor is empty (CELL_EMPTY) 
                // - Bottom neighbor is non-empty (not CELL_EMPTY)
                if(gamePuzzleGrid[i-1][j].cellState==CELL_EMPTY&&gamePuzzleGrid[i+1][j].cellState!=CELL_EMPTY){
                    verticalEquationCount++; // Increment vertical equation count
                    verticalEquations[verticalEquationCount].init(); // Initialize new equation
                    verticalEquations[verticalEquationCount].rowOrColIndex=j; // Set column index for this equation
                    verticalEquations[verticalEquationCount].startIndex=i; // Set start row of the equation
                    string str=""; // Temporary string to build the equation
                    int currentPosition=i; // Track the end row of the equation

                    // Expand down to collect all consecutive non-empty cells
                    for(;i<=CURRENT_GRID_ROWS;i++){
                        if(gamePuzzleGrid[i][j].cellState==CELL_EMPTY)break; // Stop at empty cell
                        else{
                            str += gamePuzzleGrid[i][j].currentChar; // Add cell's character to equation string
                            currentPosition=i; // Update end position
                            gamePuzzleGrid[i][j].verticalEqId=verticalEquationCount; // Assign equation ID to cell
                        }
                    }

                    // Set end position, equation string, and valid mask for the vertical equation
                    verticalEquations[verticalEquationCount].endIndex=currentPosition;
                    verticalEquations[verticalEquationCount].equationStr=str;
                    // Filter valid expressions that match the equation string (using filterExpressionByBit)
                    verticalEquations[verticalEquationCount].validMask=filterExpressionByBit(str,verticalEquations[verticalEquationCount].validMask);
                }
            }
        }
        LOG << getTimestamp() << " - initializeExpressions(): Completed. Horizontal equations: " << horizontalEquationCount << ", Vertical equations: " << verticalEquationCount << endl;
        return ;
    }
    
    // Load puzzle grid from a file 
    // Initializes gamePuzzleGrid and updates CURRENT_GRID_ROWS/CURRENT_GRID_COLS
    void loadGameFromFile(string str){
        LOG << getTimestamp() << " - Enter loadGameFromFile(): Start loading game from " << str << endl;
        
        system("cls"); // Clear console (Windows only)
        ifstream inputFile(str); // Open input file

        // Handle file opening failure
        if(!inputFile.is_open()){ 
            LOG << getTimestamp() << " - loadGameFromFile(): ERROR - Failed to open file " << str << ", use default gamePuzzleGrid size" << endl;
            MessageBox(NULL,"Failed to open file! Use default gamePuzzleGrid size.", "Error", MB_OK);
            inputFile.close();
            return;
        }

        int x=1,y=1; // Current row (x) and column (y) indices (1-based)
        char ch=' '; // Temporary variable to read each character

        // Read file content character by character
        while (inputFile.get(ch)) {
            if(ch == '\n') { // New line: move to next row
                CURRENT_GRID_COLS=y-1; // Update column count (y-1 because y was incremented after last cell)
                y=1; // Reset column to 1
                x++; // Move to next row
                continue;
            }
            else { // Non-newline character: initialize cell
                gamePuzzleGrid[x][y].init(ch);
            }
            y++; // Move to next column
        }

        CURRENT_GRID_ROWS=x-1; // Update row count (x-1 because x was incremented after last row)
        inputFile.close(); // Close input file

        // Initialize boundary cells (0 and CURRENT_GRID_*+1) to CELL_EMPTY (avoids out-of-bounds checks)
        for(int i=0;i<=CURRENT_GRID_ROWS+1;i++){
            gamePuzzleGrid[i][0].init('.');
            gamePuzzleGrid[i][CURRENT_GRID_COLS+1].init('.');
        }
        for(int i=0;i<=CURRENT_GRID_COLS+1;i++){
            gamePuzzleGrid[0][i].init('.');
            gamePuzzleGrid[CURRENT_GRID_ROWS+1][i].init('.');
        }

        // Log successful load with grid size
        LOG << getTimestamp() << " - loadGameFromFile(): Completed. Grid size: " << CURRENT_GRID_ROWS << " rows × " << CURRENT_GRID_COLS << " cols" << endl;
    
    }
    // Check if a cell is solvable: filter available characters using its equations' valid masks
    // Pushes cell to solveQueue if only 1 available character remains
    void checkCellSolvability(int x,int y){
        // Skip if cell already has an answer or has been processed
        if(gamePuzzleGrid[x][y].answerChar!=' '||gamePuzzleGrid[x][y].isVisited)return ;

        // Traverse all possible characters (0~14, mapped to valid tokens via codeToChar)
        for(int k=0;k<=14;k++){
            if(!gamePuzzleGrid[x][y].isAvailable[k])continue; // Skip already unavailable characters

            // Step 1: Filter by horizontal equation (if cell belongs to one)
            if(gamePuzzleGrid[x][y].horizontalEqId){
                int tmp=gamePuzzleGrid[x][y].horizontalEqId; // Get horizontal equation ID
                // Check if character k is valid for this cell in the horizontal equation:
                // Valid if (equation's validMask AND expressionFilter for k) is not empty
                if((horizontalEquations[tmp].validMask&expressionFilter[horizontalEquations[tmp].equationStr.size()][y-horizontalEquations[tmp].startIndex][k]).any());
                else{
                    gamePuzzleGrid[x][y].isAvailable[k]=false; // Mark character k as unavailable
                }
            }

            // Step 2: Filter by vertical equation (if cell belongs to one)
            if(gamePuzzleGrid[x][y].verticalEqId){
                int tmp=gamePuzzleGrid[x][y].verticalEqId; // Get vertical equation ID
                // Check if character k is valid for this cell in the vertical equation:
                // Valid if (equation's validMask AND expressionFilter for k) is not empty
                if((verticalEquations[tmp].validMask&expressionFilter[verticalEquations[tmp].equationStr.size()][x-verticalEquations[tmp].startIndex][k]).any());
                else{
                    gamePuzzleGrid[x][y].isAvailable[k]=false; // Mark character k as unavailable
                }
            }

            // Decrement availableCount if character k was just marked as unavailable
            if(!gamePuzzleGrid[x][y].isAvailable[k])gamePuzzleGrid[x][y].availableCount--;
        }

        // Push cell to solveQueue if only 1 available character remains (can be solved)
        if(gamePuzzleGrid[x][y].availableCount==1){
            solveQueue.push({x,y});
            gamePuzzleGrid[x][y].isVisited=true; // Mark cell as processed
        }
        return ;
    }

    // Calculate answers for the puzzle: initializes solve queue and runs automatic solving
    bool calculateAnswers(){
        // Log start of answer calculation
        LOG << getTimestamp() << " - Enter calculateAnswers(): Start calculating puzzle answers" << endl;
        // Step 1: Clear the solve queue to avoid residual data
        solveQueue.clear();
        // Step 2: Add initial solvable cells (availableCount == 1) to the queue
        addCellsToSolveQueue();
        // Step 3: Run automatic solving to process the queue and update answers
        solvePuzzleAutomatically();

        // Step 4: Check for unsolved cells after solving
        bool solvability=!hasUnsolvedCells();
        LOG << getTimestamp() << " - calculateAnswers(): Answer calculation completed" << endl;
        
        return solvability;
    }
    // Traverse all cells in the grid and add solvable cells (availableCount == 1) to solveQueue
    void addCellsToSolveQueue(){
        LOG << getTimestamp() << " - Enter addCellsToSolveQueue(): Start adding solvable cells to queue" << endl;
        // Iterate all cells (1-based indices)
        for(int i=1;i<=CURRENT_GRID_ROWS;i++){
            for(int j=1;j<=CURRENT_GRID_COLS;j++){
                // LOG<<i<<" "<<j<<endl;
                checkCellSolvability(i,j); // Check each cell's solvability and add to queue if needed
            }
        }
        // Log number of cells in the solve queue after traversal
        LOG << getTimestamp() << " - addCellsToSolveQueue(): Completed. Cells in solve queue: " << (solveQueue.rear - solveQueue.front + 1) << endl;
    }
    // Automatically solve the puzzle by processing cells in solveQueue
    // Updates cell answers and narrows down valid masks for related equations
    bool solvePuzzleAutomatically(){
        LOG << getTimestamp() << " - Enter solvePuzzleAutomatically(): Start automatic puzzle solving" << endl;
        
        // Process all cells in the solve queue (FIFO order)
        while(!solveQueue.empty()){
            Position currentPos = solveQueue.now(); // Get the front cell of the queue
            solveQueue.pop(); // Remove the front cell from the queue

            // Skip if cell already has an answer or no longer has exactly 1 available option
            if(gamePuzzleGrid[currentPos.x][currentPos.y].answerChar != ' ' || gamePuzzleGrid[currentPos.x][currentPos.y].availableCount != 1)
                continue;

            // Find the only available character for the current cell (this is the answer)
            for(int i=0; i<=14; i++){
                if(gamePuzzleGrid[currentPos.x][currentPos.y].isAvailable[i]){
                    // Set the answer character (no need to update currentChar here; currentChar is for user input)
                    gamePuzzleGrid[currentPos.x][currentPos.y].answerChar = codeToChar(i);

                    // -------------------------- Update Horizontal Equation --------------------------
                    int horizontalId = gamePuzzleGrid[currentPos.x][currentPos.y].horizontalEqId;
                    if(horizontalId != 0){ // If cell belongs to a horizontal equation
                        // Narrow down the equation's valid mask: only keep expressions that match the answer character at this cell
                        horizontalEquations[horizontalId].validMask = (
                            horizontalEquations[horizontalId].validMask 
                            & expressionFilter[horizontalEquations[horizontalId].equationStr.size()]
                                              [currentPos.y - horizontalEquations[horizontalId].startIndex]
                                              [i]
                        );
                        
                        // Recheck solvability for all cells in this horizontal equation (mask has changed)
                        for(int j = horizontalEquations[horizontalId].startIndex; j <= horizontalEquations[horizontalId].endIndex; j++){
                            checkCellSolvability(horizontalEquations[horizontalId].rowOrColIndex, j);
                        }
                    }

                    // -------------------------- Update Vertical Equation --------------------------
                    int verticalId = gamePuzzleGrid[currentPos.x][currentPos.y].verticalEqId;
                    if(verticalId != 0){ // If cell belongs to a vertical equation
                        // Narrow down the equation's valid mask: only keep expressions that match the answer character at this cell
                        verticalEquations[verticalId].validMask = (
                            verticalEquations[verticalId].validMask 
                            & expressionFilter[verticalEquations[verticalId].equationStr.size()]
                                              [currentPos.x - verticalEquations[verticalId].startIndex]
                                              [i]
                        );
                        
                        // Recheck solvability for all cells in this vertical equation (mask has changed)
                        for(int j = verticalEquations[verticalId].startIndex; j <= verticalEquations[verticalId].endIndex; j++){
                            checkCellSolvability(j, verticalEquations[verticalId].rowOrColIndex);
                        }
                    }
                }
            }
        }

        // After processing the queue, re-add any newly solvable cells (mask updates may create new 1-option cells)
        // addCellsToSolveQueue();
        LOG << getTimestamp() << " - solvePuzzleAutomatically(): Completed" << endl;
        return true;
    }
    // Check if there are any unsolved cells (CELL_TO_FILL with no answer but available options)
    // Pops up a warning and logs details if unsolved cells exist
    bool hasUnsolvedCells(){
        int unsolvedCount = 0; // Count of unsolved cells
        string unsolvedPositions = ""; // String to record positions of unsolved cells

        // Traverse all cells to find unsolved "to-fill" cells
        for(int i=1; i<=CURRENT_GRID_ROWS; i++){
            for(int j=1; j<=CURRENT_GRID_COLS; j++){
                // Unsolved condition:
                // 1. Cell state is CELL_TO_FILL (needs user input)
                // 2. No answer character assigned (answerChar == ' ')
                // 3. At least 1 available character (can be solved but not processed)
                if(gamePuzzleGrid[i][j].cellState == CELL_TO_FILL 
                   && gamePuzzleGrid[i][j].answerChar == ' ' 
                   && gamePuzzleGrid[i][j].availableCount >= 1){
                    unsolvedCount++;
                    unsolvedPositions += "(" + to_string(i) + "," + to_string(j) + ") "; // Record position
                }
            }
        }

        // If unsolved cells exist, notify user and log
        if(unsolvedCount > 0){
            string warnMsg = "Found " + to_string(unsolvedCount) + " unsolved cell(s) at positions: " + unsolvedPositions;
            // Pop up MessageBox with warning icon
            MessageBox(NULL, warnMsg.c_str(), "Puzzle Solve Warning", MB_OK | MB_ICONWARNING | MB_TOPMOST);
            // Log unsolved cells with timestamp
            LOG << getTimestamp() << " - hasUnsolvedCells(): WARNING - " << warnMsg << endl;
            return true;
        }

        // No unsolved cells
        LOG << getTimestamp() << " - hasUnsolvedCells(): No unsolved cells detected" << endl;
        return false;
    }
public:
    // Public entry point to initialize the game: loads puzzle, parses equations, calculates answers
    bool initializeGame(string str){
        // Log start of game initialization
        LOG << getTimestamp() << " - Enter initializeGame(): Start initializing game with file " << str << endl;
        
        // Reset global grid size and equation counts to default
        CURRENT_GRID_ROWS = 0, CURRENT_GRID_COLS = 0;
        horizontalEquationCount = 0, verticalEquationCount = 0;
        
        // Step 1: Load puzzle grid from file
        loadGameFromFile(str);
        // Step 2: Parse horizontal/vertical equations from the grid
        initializeExpressions();
        // Step 3: Calculate answers for solvable cells
        bool solvability=calculateAnswers();
        
        LOG << getTimestamp() << " - initializeGame(): Game initialization completed, solvability = " << solvability << endl;
        return solvability;
    }
    // Get the state of a specified cell (CELL_EMPTY/CELL_TO_FILL/CELL_FIXED)
    CellState getCellState(int x, int y){
        return gamePuzzleGrid[x][y].cellState;
    }
    // Get the current character of a specified cell (e.g., '1', '+', '#')
    char getCellCurrentChar(int x, int y){
        return gamePuzzleGrid[x][y].currentChar;
    }
    // Get the answer character of a specified cell (for 'P' key answer view, 'K' key check)
    char getCellAnswerChar(int x, int y){
        return gamePuzzleGrid[x][y].answerChar;
    }
    // Fill a cell (corresponds to character input logic in gameMenu)
    void fillCell(int x, int y, char ch) {
        // Only allow modification of cells in CELL_TO_FILL state (preserves original logic validation)
        if (gamePuzzleGrid[x][y].cellState == CELL_TO_FILL) {
            gamePuzzleGrid[x][y].currentChar = ch;
        }
    }
    // Clear a cell (corresponds to 'C' key clear logic in gameMenu)
    void clearCell(int x, int y) {
        // Only clear cells that are not '#' (preserves original logic validation)
        if (gamePuzzleGrid[x][y].currentChar != '#') {
            gamePuzzleGrid[x][y].currentChar = '#'; // Reset to unfilled placeholder
            gamePuzzleGrid[x][y].cellState = CELL_TO_FILL; // Ensure state remains "to-fill"
        }
    }

}; // End of GameEngine class
