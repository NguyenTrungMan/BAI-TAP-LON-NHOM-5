#include "Game.h"
#include <ctime>

int main() {
    srand(time(0)); // random seed

    Game game;
    game.run();
    return 0;
}

