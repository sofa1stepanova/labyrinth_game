#include "Player.h"

Player::Player()
    : Entity({1, 1}, 'P'), keys_(0), steps_(0) {
}

int Player::GetKeys() const {
    return keys_;
}

int Player::GetSteps() const {
    return steps_;
}

void Player::MoveTo(Position position) {
    SetPosition(position);
    steps_++;
}

void Player::CollectKey() {
    keys_++;
}

bool Player::HasKey() const {
    return keys_ > 0;
}

bool Player::SpendKey() {
    if (keys_ <= 0) {
        return false;
    }

    keys_--;
    return true;
}