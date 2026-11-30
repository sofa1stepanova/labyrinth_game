#pragma once

#include "Entity.h"

class Player : public Entity {
public:
    Player();

    int GetKeys() const;
    int GetSteps() const;

    void MoveTo(Position position);
    void CollectKey();

    bool HasKey() const;
    bool SpendKey();

private:
    int keys_;
    int steps_;
};