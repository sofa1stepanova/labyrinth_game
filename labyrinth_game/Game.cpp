#include "Game.h"

#include <iostream>

Game::Game()
    : maze_(), player_(), door_(),
      status_(Status::RUNNING) {
}

int Game::Run() {
    std::cout << "MAZE_ESCAPE\n";

    PrintState();

    std::cout << "COMMAND\n";

    std::string command;

    while (status_ == Status::RUNNING) {

        if (!std::getline(std::cin, command)) {
            status_ = Status::QUIT;
            Finish("EVENT INPUT_END");
            break;
        }

        // Удаляем только символ CR от окончания строки CRLF.
        if (!command.empty() && command.back() == '\r') {
            command.pop_back();
        }

        std::string event;

        ProcessCommand(command, event);

        Finish(event);

        if (status_ != Status::RUNNING) {
            break;
        }

        std::cout << "COMMAND\n";
    }

    return 0;
}

void Game::PrintState() const {
    PrintMap();

    std::cout << "KEYS " << player_.GetKeys() << '\n';
    std::cout << "STEPS " << player_.GetSteps() << '\n';

    PrintStatus();
}

void Game::PrintMap() const {
    std::cout << "MAP\n";

    for (int y = 0; y < Maze::HEIGHT; y++) {

        for (int x = 0; x < Maze::WIDTH; x++) {

            Position playerPosition = player_.GetPosition();

            if (playerPosition.x == x &&
                playerPosition.y == y) {

                std::cout << player_.GetSymbol();
            }
            else if (!door_.IsOpen() &&
                     door_.GetPosition().x == x &&
                     door_.GetPosition().y == y) {

                std::cout << door_.GetSymbol();
            }
            else {
                std::cout << maze_.GetCell(x, y);
            }
        }

        std::cout << '\n';
    }
}

void Game::PrintStatus() const {
    if (status_ == Status::RUNNING) {
        std::cout << "STATUS RUNNING\n";
    }
    else if (status_ == Status::WON) {
        std::cout << "STATUS WON\n";
    }
    else {
        std::cout << "STATUS QUIT\n";
    }
}

void Game::ProcessCommand(
    const std::string& command,
    std::string& event
) {
    if (command.size() != 1) {
        event = "EVENT INVALID_COMMAND";
        return;
    }

    char key = command[0];

    if (key >= 'a' && key <= 'z') {
        key = static_cast<char>(key - 'a' + 'A');
    }

    if (key == 'Q') {
        status_ = Status::QUIT;
        event = "EVENT QUIT";
    }
    else if (key == 'W') {
        TryMove(0, -1, event);
    }
    else if (key == 'A') {
        TryMove(-1, 0, event);
    }
    else if (key == 'S') {
        TryMove(0, 1, event);
    }
    else if (key == 'D') {
        TryMove(1, 0, event);
    }
    else {
        event = "EVENT INVALID_COMMAND";
    }
}

void Game::TryMove(
    int dx,
    int dy,
    std::string& event
) {
    Position current = player_.GetPosition();

    Position target{
        current.x + dx,
        current.y + dy
    };

    // Проверяем границы карты.
    if (!maze_.IsInside(target.x, target.y)) {
        event = "EVENT BLOCKED";
        return;
    }

    char cell = maze_.GetCell(target.x, target.y);

    // Проверяем стену.
    if (cell == '#') {
        event = "EVENT BLOCKED";
        return;
    }

    // Проверяем дверь.
    if (target.x == door_.GetPosition().x &&
        target.y == door_.GetPosition().y &&
        !door_.IsOpen()) {

        if (!door_.TryOpen(player_)) {
            event = "EVENT LOCKED";
            return;
        }

        player_.MoveTo(target);

        event = "EVENT DOOR_OPENED";
        return;
    }

    // Выполняем перемещение.
    player_.MoveTo(target);

    // Проверяем ключ.
    if (cell == 'K') {
        maze_.RemoveKey(target.x, target.y);
        player_.CollectKey();

        event = "EVENT KEY_COLLECTED";
    }
    // Проверяем выход.
    else if (cell == 'E') {
        status_ = Status::WON;

        event = "EVENT WON";
    }
    else {
        event = "EVENT MOVED";
    }
}

void Game::Finish(const std::string& event) const {
    std::cout << event << '\n';

    PrintState();
}