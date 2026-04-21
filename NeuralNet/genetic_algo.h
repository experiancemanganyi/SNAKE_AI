#pragma once
#ifndef GENETIC_ALGO_H
#define GENETIC_ALGO_H

#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <string>
#include <iostream>
#include <fstream>
#include <deque>
#include <SFML/Graphics.hpp>
#include "NeuralNetwork.h"

struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
};

class SnakeEnvironment {
public:
    std::deque<Point> snake;
    Point food;
    int direction;
    int score;
    int grid_width, grid_height;
    int cell_size;
    bool game_over;
    int steps_without_food;
    int num1, num2, num3, num4;
    int last_action;
    int prev_action;
    int tail_chase_counter;
    int last_distance_to_tail;

    SnakeEnvironment(int width = 20, int height = 15, int cell = 25);
    void reset();
    std::vector<double> get_state();
    double step(int action);
    void render(sf::RenderWindow& window, float offset_x, float offset_y);
    bool is_alive() { return !game_over; }

private:
    void spawn_food();
    bool check_collision();
};

class Visualizer {
private:
    sf::RenderWindow window;
    sf::Font font;
    int window_width;
    int window_height;

public:
    Visualizer(int width = 800, int height = 600);
    ~Visualizer();
    void render_game(SnakeEnvironment& env, double fitness, int hits, double avg_fit, int gen, int total_gens);
    bool is_open() { return window.isOpen(); }
    void handle_events();
};

class GeneticSnake {
public:
    struct Individual {
        NeuralNet* brain;
        double fitness;
        int score;
        int length;

        Individual(double lr) : brain(new NeuralNet(lr)), fitness(0.0), score(0), length(0) {}
        ~Individual() { delete brain; }
    };

    std::vector<Individual*> population;
    Visualizer visualizer;
    int population_size;
    double mutation_rate;
    double crossover_rate;
    std::mt19937 rng;

    GeneticSnake(int pop_size = 100, double mut_rate = 0.3, double cross_rate = 0.7);
    ~GeneticSnake();
    void normalize_state(std::vector<double>& state);
    double calculate_fitness(int score, int length, int steps);
    void copy_weights(Individual* src, Individual* dst);
    void mutate_weights(Individual* individual);
    void crossover_weights(Individual* parent1, Individual* parent2, Individual* child);
    void evaluate_individual(Individual* individual, SnakeEnvironment& env, bool visualize = false, int gen = 0, int total_gens = 0);
    void initialize_population();
    void run_visualization(int generations);
};

#endif