#include "Unit.h"

Unit::Unit(int startX, int startY, const Map& mapRef) // Constructor
    : x(startX), y(startY), map(mapRef) {
}  

void Unit::SetPos(int newX, int newY) { // Update position
    x = newX;
    y = newY;
}

bool Unit::IsValidMove(int newX, int newY) const { // Check cell location
    if (newX < 0 || newX >= map.GetHeight() || newY < 0 || newY >= map.GetWidth()) {
        return false;  
    }
    return map.IsPassable(newX, newY); 
}

int Unit::GetX() const { // Return X
    return x;
}

int Unit::GetY() const { // Return Y
    return y;
}
