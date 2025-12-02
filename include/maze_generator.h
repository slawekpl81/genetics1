//
// Created by sj on 12/1/25.
//

#pragma once
#include <vector>

class MazeGenerator {
public:
    int width, height;
    float obstacle_density;
    std::vector<int> content;

    MazeGenerator(int width, int height, float obstacle_density);

    void draw_maze() const;

    [[nodiscard]] int get_weight(int x, int y) const;

    int distance_to_goal(int x, int y) const;
};
