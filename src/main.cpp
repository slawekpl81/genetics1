#include <iostream>
#include <vector>

// #include "maze_generator.h"
#include "../include/genetic.h"
#include "../include/maze_generator.h"

// =====================================================================================================
int main() {
    std::cout << "GENETIC ALGORITHMS!" << std::endl;

    const MazeGenerator maze(100, 20, 0.15);
    maze.draw_maze();

    Population p1(100, 500, maze);
    p1.sort_population_by_fit();
    p1.print_population();

    return 0;
}

// =====================================================================================================

