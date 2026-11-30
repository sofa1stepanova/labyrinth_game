#pragma once

class Maze {
public:
    static const int HEIGHT = 7;
    static const int WIDTH = 11;

    Maze();

    bool IsInside(int x, int y) const;
    char GetCell(int x, int y) const;
    void RemoveKey(int x, int y);

private:
    char cells_[HEIGHT][WIDTH + 1];
};