#include<bits/stdc++.h>
#include<windows.h>
#include <conio.h>
using namespace std;
// Global constant definitions
const int maxn = 105;                  // Maximum size for arrays/structures
const int TOKEN_NUMBER = 4;            // Token type: Numeric (0-9)
const int TOKEN_MULT_DIV = 3;          // Token type: Multiplication/Division (*, /)
const int TOKEN_ADD_SUB = 2;           // Token type: Addition/Subtraction (+, -)
const int TOKEN_EQUAL = 1;             // Token type: Equal sign (=)
const int TOKEN_OTHER = 5;             // Token type: Invalid/Other characters
const int OP_ADD = 10;                 // Operation code: Addition (+)
const int OP_MINUS = 11;               // Operation code: Subtraction (-)
const int OP_MULTI = 12;               // Operation code: Multiplication (*)
const int OP_DIVIDE = 13;              // Operation code: Division (/)
const int OP_EQUAL = 14;               // Operation code: Equal sign (=)
const int BITSET_SIZE = 1403561;       // Size for bitset (filters valid expressions)

// Global statistical variables
long long validEquationCount[15];      // Count of valid equations by length (index = length)
long long equationTotalCount[15];      // Count of total generated equations by length
vector<string> equationList[15];       // List of valid equations stored by length

// Expression filter: bitset[expression_length][position_in_expression][char_code]
// Marks whether a character is valid at a specific position of an expression with given length
bitset<BITSET_SIZE> expressionFilter[11][11][15];

// Puzzle grid configuration (modifiable via settings)
int CURRENT_GRID_ROWS = 10;            // Puzzle grid rows 
int CURRENT_GRID_COLS = 10;            // Puzzle grid columns 
int puzzleDifficulty = 50;             // Puzzle difficulty (number of non-empty cells)
double LENGTH_3_PROBABILITY = 0.05;    // Probability of generating length-3 expressions

// Random number generator (Mersenne Twister)
mt19937 rng;                           // Mersenne Twister engine
uniform_int_distribution<int> uniform_int;  // Integer uniform distribution (params set dynamically)
uniform_real_distribution<double> uniform_real(0.0, 1.0);  // Float uniform distribution (0~1 for probability checks)

ofstream LOG("LOG.txt");               // Log file stream (records runtime events with timestamps)
