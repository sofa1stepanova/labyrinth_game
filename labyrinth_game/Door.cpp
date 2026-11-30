#include "Door.h"
#include "Player.h"

Door::Door()
    : Entity({5, 3}, 'D'), open_(false) {
}

bool Door::IsOpen() const {
    return open_;
}

bool Door::TryOpen(Player& player) {
    if (open_) {
        return true;
    }

    if (!player.SpendKey()) {
        return false;
    }

    open_ = true;
    return true;
}