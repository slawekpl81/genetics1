//
// Created by sj on 12/1/25.
//

#include "genetic.h"

#include <iostream>
#include <ostream>

#include "slk_defs.h"

Individual::Individual(int size) {
    fitness = 0;
    // const int genomes_size = random_int(100, 5000);
    for (int i{0}; i < size; i++) genomes.push_back(random_int(0, 4));
}

void Individual::calculate_fitness(const MazeGenerator &maze) {
    int current_x = 0;
    int current_y = 0;
    fitness = 0; // Pamiętaj: w Twoim kodzie mniej = lepiej (to jest Cost, nie Fitness)

    for (const auto &gene: genomes) {
        int next_x = current_x;
        int next_y = current_y;

        // Proponowany ruch
        if (gene == 0) next_y--;
        else if (gene == 1) next_x++;
        else if (gene == 2) next_y++;
        else if (gene == 3) next_x--;

        int weight = maze.get_weight(next_x, next_y);

        if (weight == 1000) {
            // Ściana lub poza mapą: Kara, ale NIE RUSZAJ SIĘ
            fitness += 1000;
        } else if (weight == 10) {
            // Przeszkoda (jeśli chcesz pozwalać wchodzić na przeszkody za karę):
            fitness += 10;
            current_x = next_x;
            current_y = next_y;
        } else if (weight == 0) {
            // CEL!
            is_in_goal = true;
            break; // Koniec symulacji dla tego agenta
        } else {
            // Czysto (1)
            fitness += 1;
            current_x = next_x;
            current_y = next_y;
        }
    }
    // Ważne: Dodaj karę za odległość od celu na koniec,
    // żeby agenci, którzy doszli bliżej, mieli lepszy wynik!
    if (!is_in_goal) {
        // Tutaj przydałaby się metoda w MazeGenerator zwracająca dystans (Manhattan)
        // fitness += dystans_do_celu * 10;
        fitness += maze.distance_to_goal(current_x, current_y) * 10;
    }
}

void Individual::print_genome() const {
    for (const auto &gene: genomes) { std::cout << gene << ' '; }
    std::cout << std::endl;
}

void Individual::print_fitness() const {
    if (is_in_goal) {
        std::cout << "------------\n";
    }
    std::cout << "Fit: " << fitness << std::endl;
    if (is_in_goal) {
        std::cout << "------------\n";
    }
}

Population::Population(const int population_size, const int genome_size, const MazeGenerator &_maze) : maze(_maze) {
    // maze = _maze;
    while (population_size > content.size()) {
        auto i = Individual(genome_size);
        i.calculate_fitness(maze);
        content.push_back(i);
        // i.print_genome();
        // i.print_fitness();
    };
    std::cout << "*** Population created! ***\n" << std::endl;
}

void Population::sort_population_by_fit() {
    std::sort(content.begin(), content.end(), [](const Individual &a, const Individual &b) {
        return a.fitness < b.fitness;
    });
}

void Population::print_population() const {
    for (const auto &i: content) i.print_fitness();
    std::cout << "*** Population printed! ***\n" << std::endl;
}
