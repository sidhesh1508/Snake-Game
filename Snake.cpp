#include "Snake.h"

#include <algorithm>
#include <queue>

namespace
{
    constexpr int cellPixelInset = 4;
}

bool Snake::IsInsideBoard(Cell cell) const
{
    return cell.x >= 0 && cell.x < columns &&
        cell.y >= 0 && cell.y < rows;
}

bool Snake::PlaceFruit()
{
    std::vector<Cell> emptyCells;

    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < columns; ++x)
        {
            Cell candidate{ x, y };
            bool occupied = false;

            for (const Cell& segment : body)
            {
                if (segment == candidate)
                {
                    occupied = true;
                    break;
                }
            }

            if (!occupied)
            {
                emptyCells.push_back(candidate);
            }
        }
    }

    if (emptyCells.empty())
    {
        return false;
    }

    int chosenIndex =
        GetRandomValue(0, static_cast<int>(emptyCells.size()) - 1);

    fruit = emptyCells[chosenIndex];
    return true;
}

// Breadth-First Search finds a route through the grid to the fruit.
std::vector<Snake::Cell> Snake::FindPath() const
{
    bool blocked[rows][columns]{};
    bool visited[rows][columns]{};
    Cell parent[rows][columns];

    // Mark the snake's body as blocked. The tail is allowed because
    // it normally moves away as the head moves.
    for (std::size_t i = 1; i < body.size(); ++i)
    {
        if (i != body.size() - 1)
        {
            blocked[body[i].y][body[i].x] = true;
        }
    }

    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < columns; ++x)
        {
            parent[y][x] = Cell{ -1, -1 };
        }
    }

    std::queue<Cell> cellsToCheck;
    Cell start = body.front();

    visited[start.y][start.x] = true;
    cellsToCheck.push(start);

    const Cell neighbors[4] = {
        Cell{ 1, 0 },
        Cell{ -1, 0 },
        Cell{ 0, 1 },
        Cell{ 0, -1 }
    };

    while (!cellsToCheck.empty())
    {
        Cell current = cellsToCheck.front();
        cellsToCheck.pop();

        if (current == fruit)
        {
            break;
        }

        for (const Cell& offset : neighbors)
        {
            Cell next{
                current.x + offset.x,
                current.y + offset.y
            };

            if (!IsInsideBoard(next) ||
                blocked[next.y][next.x] ||
                visited[next.y][next.x])
            {
                continue;
            }

            visited[next.y][next.x] = true;
            parent[next.y][next.x] = current;
            cellsToCheck.push(next);
        }
    }

    if (!visited[fruit.y][fruit.x])
    {
        return {};
    }

    std::vector<Cell> result;
    Cell current = fruit;
    result.push_back(current);

    while (!(current == start))
    {
        current = parent[current.y][current.x];

        if (current.x < 0 || current.y < 0)
        {
            return {};
        }

        result.push_back(current);
    }

    std::reverse(result.begin(), result.end());
    return result;
}

void Snake::ReadPlayerInput()
{
    if (IsKeyPressed(KEY_P))
    {
        showPath = !showPath;
    }

    if (IsKeyPressed(KEY_F))
    {
        autoPlay = !autoPlay;

        if (autoPlay)
        {
            showPath = true;
        }
    }

    if (IsKeyPressed(KEY_R))
    {
        Restart();
        return;
    }

    if (gameOver || autoPlay)
    {
        return;
    }

    Cell requestedDirection = direction;

    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
    {
        requestedDirection = Cell{ 1, 0 };
    }
    else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
    {
        requestedDirection = Cell{ -1, 0 };
    }
    else if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    {
        requestedDirection = Cell{ 0, -1 };
    }
    else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        requestedDirection = Cell{ 0, 1 };
    }

    // Prevent the snake from reversing directly into its own neck.
    if (requestedDirection.x != -direction.x ||
        requestedDirection.y != -direction.y)
    {
        direction = requestedDirection;
    }
}

void Snake::MoveOneCell()
{
    if (autoPlay)
    {
        path = FindPath();

        if (path.size() < 2)
        {
            autoPlay = false;
            return;
        }

        direction = Cell{
            path[1].x - path[0].x,
            path[1].y - path[0].y
        };
    }

    Cell nextHead{
        body.front().x + direction.x,
        body.front().y + direction.y
    };

    bool willEatFruit = nextHead == fruit;

    if (!IsInsideBoard(nextHead))
    {
        gameOver = true;
        return;
    }

    // The tail moves away during a normal move, so entering its
    // current cell is allowed unless the snake is eating fruit.
    std::size_t bodyCellsToCheck =
        willEatFruit ? body.size() : body.size() - 1;

    for (std::size_t i = 0; i < bodyCellsToCheck; ++i)
    {
        if (body[i] == nextHead)
        {
            gameOver = true;
            return;
        }
    }

    body.insert(body.begin(), nextHead);

    if (willEatFruit)
    {
        ++score;

        if (!PlaceFruit())
        {
            won = true;
            gameOver = true;
        }
    }
    else
    {
        body.pop_back();
    }
}

void Snake::Restart()
{
    body.clear();

    body.push_back(Cell{ columns / 2, rows / 2 });
    body.push_back(Cell{ columns / 2 - 1, rows / 2 });
    body.push_back(Cell{ columns / 2 - 2, rows / 2 });

    direction = Cell{ 1, 0 };
    score = 0;
    moveTimer = 0.0f;
    gameOver = false;
    won = false;
    autoPlay = false;
    path.clear();

    PlaceFruit();
}

void Snake::DrawGame() const
{
    int boardWidth = columns * tileSize;
    int boardHeight = rows * tileSize;
    int boardLeft = (screenWidth - boardWidth) / 2;
    int boardTop = (screenHeight - boardHeight) / 2;

    DrawRectangle(boardLeft, boardTop, boardWidth, boardHeight, RAYWHITE);

    for (int x = 0; x <= columns; ++x)
    {
        int lineX = boardLeft + x * tileSize;
        DrawLine(lineX, boardTop, lineX, boardTop + boardHeight, LIGHTGRAY);
    }

    for (int y = 0; y <= rows; ++y)
    {
        int lineY = boardTop + y * tileSize;
        DrawLine(boardLeft, lineY, boardLeft + boardWidth, lineY, LIGHTGRAY);
    }

    if (showPath && path.size() > 1)
    {
        // Draw the route, leaving the head and fruit cells visible.
        for (std::size_t i = 1; i + 1 < path.size(); ++i)
        {
            int x = boardLeft + path[i].x * tileSize + cellPixelInset;
            int y = boardTop + path[i].y * tileSize + cellPixelInset;

            DrawRectangle(
                x,
                y,
                tileSize - cellPixelInset * 2,
                tileSize - cellPixelInset * 2,
                Fade(GREEN, 0.35f)
            );
        }
    }

    int fruitX = boardLeft + fruit.x * tileSize;
    int fruitY = boardTop + fruit.y * tileSize;

    DrawCircle(
        fruitX + tileSize / 2,
        fruitY + tileSize / 2,
        tileSize * 0.34f,
        RED
    );

    for (std::size_t i = body.size(); i > 0; --i)
    {
        Cell segment = body[i - 1];
        int x = boardLeft + segment.x * tileSize + cellPixelInset;
        int y = boardTop + segment.y * tileSize + cellPixelInset;
        Color color = (i == 1) ? DARKBLUE : LIME;

        DrawRectangle(
            x,
            y,
            tileSize - cellPixelInset * 2,
            tileSize - cellPixelInset * 2,
            color
        );
    }

    DrawText(TextFormat("Score: %i", score), 16, 12, 24, DARKGRAY);

    DrawText(
        "Move: arrows/WASD   P: show route   F: auto   R: restart",
        190,
        16,
        18,
        DARKGRAY
    );

    DrawText(
        autoPlay ? "Auto: ON" : "Auto: OFF",
        16,
        screenHeight - 32,
        20,
        autoPlay ? DARKGREEN : DARKGRAY
    );

    if (gameOver)
    {
        const char* message = won
            ? "You filled the board! Press R to play again"
            : "Game over! Press R to restart";

        int textWidth = MeasureText(message, 28);

        DrawRectangle(
            0,
            screenHeight / 2 - 34,
            screenWidth,
            68,
            Fade(RAYWHITE, 0.9f)
        );

        DrawText(
            message,
            (screenWidth - textWidth) / 2,
            screenHeight / 2 - 14,
            28,
            DARKGRAY
        );
    }
}

void Snake::Start()
{
    Restart();
}

void Snake::Update()
{
    ReadPlayerInput();

    if (!gameOver)
    {
        moveTimer += GetFrameTime();

        while (moveTimer >= moveDelay && !gameOver)
        {
            moveTimer -= moveDelay;
            MoveOneCell();
        }
    }

    if (showPath && !gameOver)
    {
        path = FindPath();
    }

    DrawGame();
}

void Snake::Main()
{
    InitWindow(screenWidth, screenHeight, "Snake - BFS Fruit Finder");
    SetTargetFPS(60);

    Start();

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{ 245, 245, 245, 255 });

        Update();

        EndDrawing();
    }

    CloseWindow();
}