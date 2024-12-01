#include "Unit.h"

Unit::Unit(int startX, int startY, const Map& mapRef)
    : x(startX), y(startY), map(mapRef) {
}  

Unit::~Unit() {}

void Unit::SetPos(int newX, int newY) {
    x = newX;
    y = newY;
}

bool Unit::IsValidMove(int newX, int newY) const {
    if (newX < 0 || newX >= map.GetHeight() || newY < 0 || newY >= map.GetWidth()) {
        return false;  
    }
    return map.IsPassable(newX, newY); 
}

int Unit::GetX() const {
    return x;
}

int Unit::GetY() const {
    return y;
}
