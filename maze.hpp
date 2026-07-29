#ifndef MAZE_HPP
#define MAZE_HPP

#include <iostream>
#include <cstddef>
#include <vector>
#include <cstdlib>
#include <iterator>
#include <random>
#include <set>
#include <map>

#include "cell.hpp"
#include "bmp.hpp"
#include <algorithm>

class Maze
{
private:
    std::vector<std::vector<Cell>> board;
    uint8_t *pixelData = nullptr; // 1 bytes per pixel for grayscale, 10x10 pixels per cell
    Cell* start = nullptr;
    Cell* end   = nullptr;
    size_t W, H;

    std::vector<Cell*> path;

    Cell* getCellPointer(std::size_t x, std::size_t y) const
    {
        return const_cast<Cell*>(&board.at(x).at(y));
    }
public:
    Maze(size_t wd, size_t ht)
    {
        W = wd;
        H = ht;

        pixelData = new uint8_t[(W*10) * (H*10) * 1];

        for (std::size_t i = 0; i < W; ++i)
        {
            std::vector<Cell> col;
            for (std::size_t j = 0; j < H; ++j)
                col.push_back(Cell(i, j));
            board.push_back(std::move(col));
        }

        for (size_t i = 0; i < W; ++i)
        {
            for (size_t j = 0; j < H; ++j)
            {
                const Cell& cell = getCell(i, j);
                cell.setWalls(true, true, true, true);
            }
        }

        setStart();
        setEnd();

    }
    ~Maze()
    {
        if (pixelData)
        {
            delete[] pixelData;
            pixelData = nullptr;
        }
    }

    void drawMaze(const char* filename, bool showSolution=true) const
    {
        for (std::size_t i = 0; i < W; ++i)
        {
            for (std::size_t j = 0; j < H; ++j)
            {
                board[i][j].draw(pixelData, W, H, showSolution);
            }
        }

        // Build a 256-entry color table (BGRA quads). Cell::draw() only ever
        // writes pixel byte values 0, 1, 2, and 255, so only those four
        // entries matter; the rest are zero-filled to keep the table's
        // on-disk size consistent with what the headers declare.
        uint8_t colorMap[256 * 4] = {0};
        colorMap[0 * 4 + 0] = 0;   colorMap[0 * 4 + 1] = 0;   colorMap[0 * 4 + 2] = 0;   colorMap[0 * 4 + 3] = 0;   // index 0   -> black (walls)
        colorMap[1 * 4 + 0] = 0;   colorMap[1 * 4 + 1] = 0;   colorMap[1 * 4 + 2] = 255; colorMap[1 * 4 + 3] = 0;   // index 1   -> red   (start)
        colorMap[2 * 4 + 0] = 0;   colorMap[2 * 4 + 1] = 255; colorMap[2 * 4 + 2] = 0;   colorMap[2 * 4 + 3] = 0;   // index 2   -> green (end)
        colorMap[3 * 4 + 0] = 255;   colorMap[3 * 4 + 1] = 0; colorMap[3 * 4 + 2] = 0;   colorMap[3 * 4 + 3] = 0;   // index 3   -> blue (path -- mainly for testing)
        colorMap[255 * 4 + 0] = 255; colorMap[255 * 4 + 1] = 255; colorMap[255 * 4 + 2] = 255; colorMap[255 * 4 + 3] = 0; // index 255 -> white

        // Save the pixel data as a BMP file
        int colors = 256;
        save_as_bmp(filename, pixelData, colorMap, W * 10, H * 10, 8, 0, 96, 96, colors, 0);
    }

    const Cell& getCell(std::size_t x, std::size_t y) const
    {
        return board.at(x).at(y);
    }

    // returns 0 if successful, 1 if not
    // -1 means pick random
    /*
        valid start points
            - perimeter of board (x = 0->W-1, y = 0->H-1), one must be 0 or max
    */
    int setStart(std::size_t x=-1, std::size_t y=-1)
    {
        Directions dir = Directions::NONE;
        if (x <= -1 || y <= -1) // at least one unspecified
        {
            if (x > -1) // column specified
            {
                if (x == 0 || x == W - 1)
                {
                    // y can be any row 0 -> H-1s
                    y = rand() % H; 
                    dir = x == 0 ? Directions::LEFT : Directions::RIGHT;
                }
                else 
                {
                    // y must be 0 or H-1
                    int choice = rand() % 2; // 0 or 1
                    if (choice)
                    {
                        y = H - 1;
                        dir = Directions::DOWN;
                    }
                    else
                    {
                        y = 0;
                        dir = Directions::UP;
                    }
                }

            }
            else if (y > -1) // row specified
            {
                if (y == 0 || y == H - 1)
                {
                    // x can be any col 0 -> W-1s
                    x = rand() % W; 
                    dir = y == 0 ? Directions::UP : Directions::DOWN;
                }
                else 
                {
                    // x must be 0 or W-1
                    int choice = rand() % 2; // 0 or 1
                    if (choice)
                    {
                        x = W - 1;
                        dir = Directions::RIGHT;
                    }
                    else
                    {
                        x = 0;
                        dir = Directions::LEFT;
                    }
                }

            }
            else // neither specified
            {
                int choiceXY = rand() % 2; // choose between x and y
                int choiceMinMax = rand() % 2; // choose between 0 and [W/H] - 1

                if (choiceXY) // start from left or right (x)
                {
                    x = choiceMinMax ? W - 1 : 0;
                    y = rand() % H;
                    dir = x == 0 ? Directions::LEFT : Directions::RIGHT;
                }
                else // start from top/bottom (y)
                {
                    y = choiceMinMax ? H - 1 : 0;
                    x = rand() % W;
                    dir = y == 0 ? Directions::UP : Directions::DOWN;
                }
            }

        }

        if (isValidStart(x, y))
        {
            start = &board[x][y];
            board.at(x).at(y).setStart();
            board.at(x).at(y).setWall(dir, false);
            return 0;
        }

        return 1;
    }

    bool isValidStart(std::size_t x, std::size_t y)
    {
        return true;
    }

    // TODO: extend to allow for specified end point
    int setEnd()
    {
        Directions dir = Directions::NONE;

        if (!start) // start must be set first
        {
            return 1;
        } 

        std::pair<size_t, size_t> startPos = start->getPos();
        size_t x, y;

        // end on opposite side of start
        if (startPos.first == 0) // start on left side
        {
            x = W - 1;
            y = rand() % H;
            dir = Directions::RIGHT;

        }
        else if (startPos.first == W - 1) // start on right side
        {
            x = 0;
            y = rand() % H;
            dir = Directions::LEFT;
        }
        else if (startPos.second == 0) // start on top
        {
            y = H - 1;
            x = rand() % W;
            dir = Directions::DOWN;
        }
        else // start on bottom
        {
            y = 0;
            x = rand() % W;
            dir = Directions::UP;
        }

        end = &board[x][y];
        board.at(x).at(y).setEnd();
        board.at(x).at(y).setWall(dir, false);

        return 0;
    }

    // Carves the whole maze as a spanning tree via randomized DFS
    // (recursive backtracker), starting from `start`. Since a spanning tree
    // has exactly one simple path between any two nodes, this both builds
    // the maze and guarantees a start->end path exists -- no retries needed.
    void generatePath()
    {
        std::random_device rd;
        std::mt19937 g(rd());

        std::set<Cell*> visited = { start };
        std::vector<Cell*> stack = { start };
        std::map<Cell*, Cell*> parent;

        while (!stack.empty())
        {
            // push current cell to stack
            Cell* curr = stack.back();

            // get valid neighbors
            std::vector<Cell*> neighbors = getNeighbors(curr);
            std::shuffle(neighbors.begin(), neighbors.end(), g);

            Cell* next = nullptr;
            for (const auto& neighbor : neighbors)
            {   
                // if neighbor hasn't been visited, try them next
                if (!visited.count(neighbor))
                {
                    next = neighbor;
                    break;
                }
            }
            
            // if no valid neighbors haven't been visited
            if (!next) // dead end: backtrack instead of restarting
            {
                stack.pop_back();
                continue;
            }

            // set walls between current and next cell in path
            carve(curr, next);
            visited.insert(next); // next has now been visited
            parent[next] = curr; 
            stack.push_back(next);
        }

        path.clear();
        // follow path backwards and push to path
        for (Cell* cell = end; cell != start; cell = parent.at(cell))
        {
            path.push_back(cell);
        }
        path.push_back(start);
        std::reverse(path.begin(), path.end());

        // set cell to be path
        for (const auto& pathCell : path)
        {
            pathCell->setPath();
        }
    }

    static Directions directionTo(const Cell* from, const Cell* to)
    {
        std::pair<size_t, size_t> a = from->getPos();
        std::pair<size_t, size_t> b = to->getPos();
        int dx = static_cast<int>(b.first) - static_cast<int>(a.first);

        if (dx == 1)  return Directions::RIGHT;
        if (dx == -1) return Directions::LEFT;

        int dy = static_cast<int>(b.second) - static_cast<int>(a.second);
        return dy == 1 ? Directions::DOWN : Directions::UP;
    }

    static Directions opposite(Directions dir)
    {
        switch (dir)
        {
        case Directions::UP:    return Directions::DOWN;
        case Directions::DOWN:  return Directions::UP;
        case Directions::LEFT:  return Directions::RIGHT;
        default:                return Directions::LEFT; // RIGHT
        }
    }

    // Opens the wall between two grid-adjacent cells.
    void carve(Cell* a, Cell* b)
    {
        Directions dir = directionTo(a, b);
        a->setWall(dir, false);
        b->setWall(opposite(dir), false);
    }

    std::vector<Cell*> getNeighbors(const Cell* current)
    {
        std::vector<Cell*> neighbors;
        std::pair<size_t, size_t> pos = current->getPos();
        
        for (int i = -1; i <= 1; ++i)
        {
            for (int j = -1; j <= 1; ++j)
            {
                if (std::abs(i) == std::abs(j)) continue; // skip diagonals and current

                int thisX = pos.first + i;
                int thisY = pos.second + j;
                if (thisX >= 0 && thisX < W && thisY >= 0 && thisY < H) // check board bounds
                {
                    neighbors.push_back(getCellPointer(thisX, thisY));
                }
            }
        }

        return neighbors;
    }
};

#endif // MAZE_HPP