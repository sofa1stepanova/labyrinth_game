#pragma once

#include "Entity.h"

class Player;

class Door : public Entity {
public:
    Door();

    bool IsOpen() const;
    bool TryOpen(Player& player);

private:
    bool open_;
};