#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Enemy.h"

class Game {
private:
    Player* player;
    bool gameRunning;
    
    void combatEncounter(Enemy* enemy);
    
public:
    Game();
    void raid();
    void mainMenu();
    ~Game();
};

#endif
