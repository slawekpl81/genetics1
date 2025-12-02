//
// Created by sj on 12/1/25.
//

#include "maze_generator.h"

#include <iostream>

#include "slk_defs.h"

MazeGenerator::MazeGenerator(int width, int height, float obstacle_density) : width(width),
                                                                              height(height),
                                                                              obstacle_density(obstacle_density) {
    for (int i = 0; i < width * height; i++) content.push_back(((random_int() / 10.0f) < obstacle_density) ? 1 : 0);

    content[0] = 0;
    content[1] = 0;
    content[2] = 0;
    content[3] = 0;
    content[width * height - 1] = 0;
    content[width * height - 2] = 0;
    content[width * height - 3] = 0;
    content[width * height - 4] = 0;
}

void MazeGenerator::draw_maze() const {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            std::cout << (content[y * width + x] ? '#' : '.');
        }
        std::cout << std::endl;
    }
    std::cout << "***********************************************************" << std::endl;
}

int MazeGenerator::get_weight(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return 1000; // Poza mapą
    if (x == (width - 1) && y == (height - 1)) return 0; // CEL (Najważniejszy!)

    int val = content[y * width + x];
    if (val == 0) return 1; // Puste
    if (val == 1) return 10; // Przeszkoda
    return 1000; // Domyślnie błąd
}

int MazeGenerator::distance_to_goal(int x, int y) const {
    int n = y * width + x;
    return content.size() - n;
}
