#pragma once

#include <raylib.h>
#include <vector>

class Snake
{
private:
    struct Cell
    {
        int x;
        int y;

        bool operator==(const Cell& other) const
        {
            return x == other.x && y == other.y;
        }
    };

    static constexpr int tileSize = 71;
    static constexpr int columns = 11;
    static constexpr int rows = 8;
    static constexpr int screenWidth = 800;
    static constexpr int screenHeight = 600;

    std::vector<Cell> body;
    std::vector<Cell> path;

    Cell fruit{};
    Cell direction{ 1, 0 };

    bool showPath = false;
    bool autoPlay = false;
    bool gameOver = false;
    bool won = false;

    int score = 0;
    float moveTimer = 0.0f;
    float moveDelay = 0.25f;

    bool IsInsideBoard(Cell cell) const;
    bool PlaceFruit();
    std::vector<Cell> FindPath() const;

    void ReadPlayerInput();
    void MoveOneCell();
    void Restart();
    void DrawGame() const;

public:
    void Main();
    void Start();
    void Update();
};