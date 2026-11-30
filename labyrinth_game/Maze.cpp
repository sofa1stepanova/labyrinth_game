#include "Maze.h"

Maze::Maze()
    : cells_{
    "###########",
    "#...#....E#",
    "#.#.#.###.#",
    "#.#.......#",
    "#.###.###.#",
    "#K....#...#",
    "###########"
} {
}

bool Maze::IsInside(int x, int y) const {
    return x >= 0 && x < WIDTH &&
           y >= 0 && y < HEIGHT;
}

char Maze::GetCell(int x, int y) const {
    if (!IsInside(x, y)) {
        return '#';
    }

    return cells_[y][x];
}

void Maze::RemoveKey(int x, int y) {
    if (IsInside(x, y) && cells_[y][x] == 'K') {
        cells_[y][x] = '.';
    }
}