#include "maze.hpp"
#include <vector>

int main(int argc, char* argv[])
{
    if (argc != 1 && argc != 3)
    {
        std::cout << "Will accept no arguments for random, and 2 arguments for width, height\n";
        return 1;
    }

    Maze* maze;

    srand(time(0));
    if (argc == 1)
    {
        maze = new Maze{static_cast<size_t>(rand() % 40 + 10), static_cast<size_t>(rand() % 40 + 10)};
    }
    else
    {
        maze = new Maze{static_cast<size_t>(std::stoi(argv[1])), static_cast<size_t>(std::stoi(argv[2]))};
    }

    maze->generatePath();
    maze->drawMaze("maze.bmp", false);
    maze->drawMaze("maze_solution.bmp", true);

    delete maze;
    return 0;
}