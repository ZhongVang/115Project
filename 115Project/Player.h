#pragma once
#include "Unit.h"
#include "Enemy.h"
#include "Map.h"

class Player : public Unit {
public:
    Player(int startX, int startY, const Map& mapRef);
    void Move(int newX, int newY) override;
    bool Move(char direction, int& remainingTime, const Enemy& enemy);
    bool IsValidMove(int newX, int newY) const override;
    bool IsAdjToEnemy(const Enemy& enemy)const;
    void GameOver();
};
