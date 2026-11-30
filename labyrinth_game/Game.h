#pragma once

#include <string>

#include "Maze.h"
#include "Player.h"
#include "Door.h"

class Game {
public:
    Game();
    int Run();

private:
    enum class Status {
        RUNNING,
        WON,
        QUIT
    };

    Maze maze_;
    Player player_;
    Door door_;
    Status status_;

    void PrintState() const;
    void PrintMap() const;
    void PrintStatus() const;

    void ProcessCommand(
        const std::string& command,
        std::string& event
    );

    void TryMove(
        int dx,
        int dy,
        std::string& event
    );

    void Finish(const std::string& event) const;
};