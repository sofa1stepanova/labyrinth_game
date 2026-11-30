#pragma once

#include "Position.h"

class Entity {
public:
    Position GetPosition() const;
    char GetSymbol() const;

protected:
    Entity(Position position, char symbol);
    void SetPosition(Position position);

private:
    Position position_;
    char symbol_;
};