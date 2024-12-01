#pragma once
#include "Map.h"

class Unit {
protected:
    int x, y;
    const Map& map;  

public:
    Unit(int startX, int startY, const Map& mapRef);
    virtual ~Unit();
    void SetPos(int newX, int newY);
    virtual void Move(int newX, int newY) = 0;
    virtual bool IsValidMove(int newX, int newY) const;
    int GetX() const;
    int GetY() const;
};
