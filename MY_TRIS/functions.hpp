#pragma once
#include <iostream>
#include <limits>
#include <optional>
#include <vector>
#include <string>
using namespace std;

const int WIDTH = 3; // FOR COLOUMNS
const int HEIGHT = 3; // FOR ROWS

inline int input(const std::string& msg, const std::optional<int>& minimum, const std::optional<int>& maximum){
    int n;
    std::cout << msg;

    while (true) {
        if (std::cin >> n) {
            if (minimum.has_value()) {
                if (n < minimum.value()) {
                    std::cout << "Invalid input. Please enter a number greater than or equal to " << minimum.value() << ": ";
                    continue;
                }
            }
            if (maximum.has_value()) {
                if (n > maximum.value()) {
                    std::cout << "Invalid input. Please enter a number lower-equal to " << maximum.value() << ": ";
                    continue;
                }
            }

			break;
        }
        else {
            std::cout << "Invalid input. Please enter a number: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    return n;
}

inline int menu(const std::vector<std::string>& options){
    for(const auto& op : options){
        std::cout << op << "\n";
    }

    return input("Choice: ", 1, (int)options.size());
}

inline void get_Tic_Tac_Toe_Choice(std::optional<char> grid[][WIDTH], char c){
    int row;
    int coloumn;

    do{
        std::cout << "Remember: The position has to be valid and not occupied yet" << std::endl;

        row = input("Insert number of the row in the grid(1-" + std::to_string(HEIGHT) + "): ", 1, HEIGHT);
        coloumn = input("Insert number of the coloumn in the grid(1-" + std::to_string(WIDTH) + "): ", 1, WIDTH);
    } while(grid[row-1][coloumn-1].has_value());

    grid[row - 1][coloumn - 1] = c;
}

inline bool check_Rows(const std::optional<char> grid[][WIDTH], char& victory_Char){

    for(int r = 0; r < HEIGHT; r++){
        bool valid = true;

        for(int c = 0; c < WIDTH - 1; c++){
            if (!grid[r][c].has_value() || !grid[r][c + 1].has_value()) {
                valid = false;
                break;
            }
            if (grid[r][c].value() != grid[r][c + 1].value()) {
                valid = false;
                break;
            }
        }

        if (valid) {
			victory_Char = grid[r][0].value(); // A RANDOM POSITION IN THE ROW
			return true;
        }

    }

    return false;
}

inline bool check_Coloumns(const std::optional<char> grid[][WIDTH], char& victory_Char){
    
    for(int c = 0; c < WIDTH; c++){
        bool valid = true;

        for(int r = 0; r < HEIGHT - 1; r++){
            if(!grid[r][c].has_value() || !grid[r+1][c].has_value()) {
                valid = false;
                break;
            }

            if(grid[r][c].value() != grid[r+1][c].value()) {
                valid = false;
                break;
            }
        }

        if(valid){
            victory_Char = grid[0][c].value(); // A RANDOM POSITION IN THE COLOUMNS
            return true;
        }
    }

    return false;
}

// I CHECK AS FIRST THE DIAGONAL THAT GOES FROM LEFT TO RIGHT, THEN THE OTHER ONE
inline bool check_Diagonals(const std::optional<char> grid[][WIDTH], char& victory_Char){
    bool diagonal = true;

    // THE CHOICE OF USING WIDTH OR HEIGHT IS IRRELEVANT
    for(int i = 0; i < WIDTH - 1; i++){
        if(!grid[i][i].has_value() || !grid[i+1][i+1].has_value()) {
            diagonal = false;
            break;
        }
        if(grid[i][i].value() != grid[i+1][i+1].value()) {
            diagonal = false;
            break;
        }
    }
    
    if(diagonal){
        victory_Char = grid[0][0].value(); // A RANDOM POSITION IN THE DIAGONAL
        return true;
    }

    diagonal = true;

    for(int i = 0; i < WIDTH - 1; i++){
        if(!grid[i][WIDTH - 1 - i].has_value() || !grid[i + 1][WIDTH - 1 - (i+1)].has_value()) {
            diagonal = false;
            break;
        }

        if(grid[i][WIDTH - 1 - i].value() != grid[i + 1][WIDTH - 1 - (i + 1)].value()) {
            diagonal = false;
            break;
        }
    }

    if (diagonal) {
        victory_Char = grid[0][WIDTH - 1].value();
		return true;
    }


    return false; // THIS MEANS THAT THE DIAGONAL CANT BE CONSIDERED AS REASON OF VICTORY
}

// THIS ONE CHECK IF THERE IS A ROW/COLOUMN/DIAGONAL FULL OF SAME CHARS, AND IF IT IS IT RETURNS TRUE
inline bool check_Grid(const std::optional<char> grid[][WIDTH], char& victory_Char){

    return (check_Rows(grid, victory_Char) || check_Coloumns(grid, victory_Char) || check_Diagonals(grid, victory_Char));
}


inline void show_Grid(const std::optional<char> grid[][WIDTH]){
    for(int r = 0; r < HEIGHT; r++){
        std::cout << "[";

        for(int c = 0; c < WIDTH; c++){
            std::string output;
            if (grid[r][c].has_value())
                output = grid[r][c].value();
            else
                output = " ";

            if(c != WIDTH - 1){
                std::cout << output << " | ";
            }
            else{
                std::cout << output << " ]";
            }
        }

        std::cout << std::endl;
    }
}

inline void clean_Screen(){
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Press any key to continue...\n";
    std::cin.get();

    std::cout << "\033c";
}

inline void users_Gamplay(std::optional<char> grid[][WIDTH]){
    char victory_char;
    int number_Cells = WIDTH * HEIGHT;

    std::cout << "*** THE FIRST CHOICE IS THE (X), THE SECOND IS THE (O) ***" << "\n";
    while(true){
        clean_Screen();
        show_Grid(grid);

        // I CONTROL IF THERE IS ANY FREE CELLS: IF NOT, I STOP THE WHILE LOOP
        if (number_Cells == 0) {
            std::cout << "NO ONE WON THE MATCH, DRAW!" << std::endl;
            break;
        }
        
        std::cout << "*** FIRST CHOICE ***" << std::endl;
        get_Tic_Tac_Toe_Choice(grid, 'X');
        std::cout << std::endl << std::endl;
        number_Cells--;

        clean_Screen();
        show_Grid(grid);

        // IF IN THE MOMENT IN WHICH I CONTROLLED THE NUMBER OF FREE CELLS THERE WAS ONLY 1 FREE CELL, NOW THAT THE FIRST PLAYER TOOK IT THERE ISN'T ANY FREE CELL, SO THE SECOND PLAYER CANT DO ANY INPUT
        if (number_Cells == 0) {
            std::cout << "NO ONE WON THE MATCH, DRAW!" << std::endl;
            break;
        }

        if (check_Grid(grid, victory_char)) {
			if (victory_char == 'X') // ITS SURE THAT THE FIRST PLAYER WON, BECAUSE HE IS THE FIRST TO DO INPUT BUT I STILL CHECK IT BECAUSE I WANT TO BE SURE
			    std::cout << "THE FIRST PLAYER(X) WON THE MATCH!" << std::endl; // I ADDED THIS BECAUSE IF THE FIRST PLAYER WINS, THE SECOND PLAYER DOESN'T HAVE TO DO ANY INPUT

            break;
        }
        

        std::cout << "*** SECOND CHOICE ***" << std::endl;
        get_Tic_Tac_Toe_Choice(grid, 'O');
        number_Cells--;
        
        if(check_Grid(grid, victory_char)){
            clean_Screen();

            if(victory_char == 'X')
                std::cout << "THE FIRST PLAYER(X) WON THE MATCH!" << std::endl;
            else
                std::cout << "THE SECOND PLAYER(O) WON THE MATCH!" << std::endl;

            break;
        }
    }
}

void clean_Grid(std::optional<char> grid[][WIDTH]) {
	for (int r = 0; r < HEIGHT; r++) {
		for (int c = 0; c < WIDTH; c++) {
			grid[r][c].reset();
		}
	}
}
