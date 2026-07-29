#ifndef CELL_HPP
#define CELL_HPP

#include <array>
#include <vector>
#include <cstddef>
#include <cstdint>

#define CELL_THICKNESS 1

enum class Directions
{
    UP,
    RIGHT,
    DOWN,
    LEFT,
    NONE
};

class Cell
{
private:
    size_t x;
    size_t y;
    mutable std::array<bool, 4> walls = { false, false, false, false }; // top, right, bottom, left
    std::array<bool, 4> can_be_changed = { true, true, true, true };
    bool start, end, path;
public:
    Cell(size_t x, size_t y) : x(x), y(y)
    {
        start = false;
        end = false;
        path = false;
    }
    void setWalls(bool top, bool right, bool bottom, bool left) const
    {
        walls[0] = top;
        walls[1] = right;
        walls[2] = bottom;
        walls[3] = left;
    }
    void setStart(bool val=true)
    {
        start = val;
    }
    void setEnd(bool val=true)
    {
        end = val;
    }
    void setPath(bool val = true)
    {
        path = val;
    }
    std::vector<Directions> getValidDirs() const
    {
        std::vector<Directions> validDirs;
        if (!walls[0])
            validDirs.push_back(Directions::UP);
        if (!walls[1])
            validDirs.push_back(Directions::RIGHT);
        if (!walls[2])
            validDirs.push_back(Directions::DOWN);
        if (!walls[3])
            validDirs.push_back(Directions::LEFT);

        return validDirs;
    }
    // boardW/boardH are the maze dimensions in cells (not pixels); x indexes
    // columns (0..boardW-1) and y indexes rows (0..boardH-1), matching how
    // Maze builds the board (board[W][H], Cell(i, j) with i < W, j < H).
    void draw( uint8_t* const pixelData, size_t boardW, size_t boardH, bool showSolution) const
    {
        // Draw the cell as a 10x10 pixel square in the pixelData array
        size_t startRow = y * 10;
        size_t startCol = x * 10;
        size_t stride = boardW * 10; // pixels per image row

        // Start with coloring all pixels white
        for (size_t i = 0; i < 10; ++i)
        {
            for (size_t j = 0; j < 10; ++j)
            {
                size_t pixelIndex = (startRow + i) * stride + (startCol + j);
                if (showSolution)
                {
                    pixelData[pixelIndex] = start ? 2 : (end ? 1 : (path ? 3 : 255)); // 1 -> start (red), 2 -> end (green), 3 -> path (blue), 255 -> white
                }
                else
                {
                    pixelData[pixelIndex] = start ? 2 : (end ? 1 : 255);
                }
                
            }
        }

        // Draw walls if they exist in black (thickness=2)
        if (walls[0]) // Top wall
        {
            for (size_t i = 0; i < CELL_THICKNESS; ++i)
            {
                for (size_t j = 0; j < 10; ++j)
                {
                    size_t pixelIndex = (startRow + i) * stride + (startCol + j);
                    pixelData[pixelIndex] = 0; // Set pixel to black
                }
            }
        }
        if (walls[1]) // Right wall
        {
            for (size_t i = 0; i < 10; ++i)
            {
                for (size_t j = 0; j < CELL_THICKNESS; ++j)
                {
                    size_t pixelIndex = (startRow + i) * stride + (startCol + 9 - j);
                    pixelData[pixelIndex] = 0; // Set pixel to black
                }
            }
        }
        if (walls[2]) // Bottom wall
        {
            for (size_t i = 0; i < CELL_THICKNESS; ++i)
            {
                for (size_t j = 0; j < 10; ++j)
                {
                    size_t pixelIndex = (startRow + 9 - i) * stride + (startCol + j);
                    pixelData[pixelIndex] = 0; // Set pixel to black
                }
            }
        }
        if (walls[3]) // Left wall
        {
            for (size_t i = 0; i < 10; ++i)
            {
                for (size_t j = 0; j < CELL_THICKNESS; ++j)
                {
                    size_t pixelIndex = (startRow + i) * stride + startCol + j;
                    pixelData[pixelIndex] = 0; // Set pixel to black
                }
            }
        }
    }

    void setWall(Directions dir, bool exists)
    {
        switch (dir)
        {
        case Directions::UP:
            walls[0] = exists;
            break;
        case Directions::RIGHT:
            walls[1] = exists;
            break;
        case Directions::DOWN:
            walls[2] = exists;
            break;
        case Directions::LEFT:
            walls[3] = exists;
            break;
        }
    }

    std::pair<size_t, size_t> getPos() const
    {
        std::pair<size_t, size_t> pos = {x, y};
        return pos;
    }

};


#endif // CELL_HPP