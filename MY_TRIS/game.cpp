#include <iostream>
#include <optional>
#include "functions.hpp"
using namespace std;

class My_Tic_Tac_Toe {
private:
    std::optional<char> grid[WIDTH][HEIGHT];

public:
    void start() {
        int mainChoice;
        do {
            mainChoice = menu({ "- 1) Play", "- 2) EXIT" });
            switch (mainChoice) {
            case 1: {
                users_Gamplay(grid);
                clean_Grid(grid);
                break;
            }
            case 2:
                std::cout << "OK" << std::endl;
                break;
            }

            clean_Screen();
        } while (mainChoice != 2);
    }
};

int main()
{
    My_Tic_Tac_Toe tic_tac_toe;
    tic_tac_toe.start();
}