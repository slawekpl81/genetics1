//
// Created by sj on 12/1/25.
//

#pragma once
#include <vector>

#include "maze_generator.h"

class Individual {
public:
    std::pmr::vector<int> genomes;
    int fitness;
    bool is_in_goal = false;

    explicit Individual(int size);

    void calculate_fitness(const MazeGenerator &maze);

    void print_genome() const;

    void print_fitness() const;
};

class Population {
public:
    std::vector<Individual> content;
    MazeGenerator maze;

    Population(int population_size, int genome_size, const MazeGenerator &_maze);

    void sort_population_by_fit();

    void print_population() const;
};
