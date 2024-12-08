#pragma once
#include "Unit.h"
#include "Enemy.h"
#include "Map.h"

class Player : public Unit {
public:
    Player(int startX, int startY, const Map& mapRef);
    void Move(int newX, int newY) override;
    int Move(char direction, const Enemy& enemy1,const Enemy& enemy2, bool &gameOver);
    bool IsValidMove(int newX, int newY) const override;
    bool WinCheck(int newX, int newY) const;
};
