#include "genetic_algo.h"
#include <sstream>
#include <iomanip>
#include <cmath>

SnakeEnvironment::SnakeEnvironment(int width, int height, int cell)
    : grid_width(width), grid_height(height), cell_size(cell) {
    reset();
}

void SnakeEnvironment::reset() {
    snake.clear();
    snake.push_back(Point(grid_width / 2, grid_height / 2));
    snake.push_back(Point(grid_width / 2 - 1, grid_height / 2));
    snake.push_back(Point(grid_width / 2 - 2, grid_height / 2));
    direction = 3;
    score = 0;
    steps_without_food = 0;
    game_over = false;
    num1 = 0;
    num2 = 0;
    num3 = 0;
    num4 = 0;
    last_action = 0;
    prev_action = 0;
    tail_chase_counter = 0;
    last_distance_to_tail = 100;
    spawn_food();
}

void SnakeEnvironment::spawn_food() {
    do {
        food.x = rand() % grid_width;
        food.y = rand() % grid_height;
    } while (std::find(snake.begin(), snake.end(), food) != snake.end());
}

bool SnakeEnvironment::check_collision() {
    Point head = snake.front();
    if (head.x < 0 || head.x >= grid_width || head.y < 0 || head.y >= grid_height) {
        return true;
    }
    for (size_t i = 1; i < snake.size(); i++) {
        if (snake[i] == head) {
            return true;
        }
    }
    return false;
}

std::vector<double> SnakeEnvironment::get_state() {
    std::vector<double> state;
    Point head = snake.front();

    double food_dx = (food.x - head.x) / (double)grid_width;
    double food_dy = (food.y - head.y) / (double)grid_height;
    double distance_to_food = sqrt(pow(food.x - head.x, 2) + pow(food.y - head.y, 2)) / 30.0;

    state.push_back(food_dx);
    state.push_back(food_dy);
    state.push_back(distance_to_food);

    Point up(head.x, head.y - 1);
    Point down(head.x, head.y + 1);
    Point left(head.x - 1, head.y);
    Point right(head.x + 1, head.y);

    state.push_back((up.y < 0 || std::find(snake.begin(), snake.end(), up) != snake.end()) ? 1.0 : 0.0);
    state.push_back((down.y >= grid_height || std::find(snake.begin(), snake.end(), down) != snake.end()) ? 1.0 : 0.0);
    state.push_back((left.x < 0 || std::find(snake.begin(), snake.end(), left) != snake.end()) ? 1.0 : 0.0);
    state.push_back((right.x >= grid_width || std::find(snake.begin(), snake.end(), right) != snake.end()) ? 1.0 : 0.0);

    state.push_back(direction / 4.0);
    state.push_back(snake.size() / 50.0);
    state.push_back(steps_without_food / 200.0);

    return state;
}

double SnakeEnvironment::step(int action) {
    if (game_over) return -1.0;

    prev_action = last_action;
    last_action = action;

    int new_direction = direction;
    if (action == 0 && direction != 1) new_direction = 0;
    else if (action == 1 && direction != 0) new_direction = 1;
    else if (action == 2 && direction != 3) new_direction = 2;
    else if (action == 3 && direction != 2) new_direction = 3;
    direction = new_direction;

    Point head = snake.front();
    Point new_head = head;
    switch (direction) {
    case 0: new_head.y--; break;
    case 1: new_head.y++; break;
    case 2: new_head.x--; break;
    case 3: new_head.x++; break;
    }

    snake.push_front(new_head);

    double reward = -0.01;

    if (new_head == food) {
        if (score == 0) reward = 50.0;
        else if (score == 1) reward = 100.0;
        else if (score == 2) reward = 200.0;
        else if (score == 3) reward = 400.0;
        else if (score == 4) reward = 800.0;
        else reward = 1600.0;
        score++;
        steps_without_food = 0;
        tail_chase_counter = 0;
        spawn_food();
    }
    else {
        snake.pop_back();
        steps_without_food++;
        double distance = sqrt(pow(food.x - new_head.x, 2) + pow(food.y - new_head.y, 2));
        if (distance < 2) reward += 10.0;
        if (distance < 3) reward += 5.0;
    }

    Point tail = snake.back();
    int distance_to_tail = abs(head.x - tail.x) + abs(head.y - tail.y);

    if (distance_to_tail < 3 && score > 0) {
        tail_chase_counter++;
        reward -= 0.5;

        if (tail_chase_counter > 20) {
            reward -= 5.0;
        }
        if (tail_chase_counter > 50) {
            game_over = true;
            reward = -20.0;
        }
    }
    else {
        if (tail_chase_counter > 0) tail_chase_counter--;
    }

    last_distance_to_tail = distance_to_tail;

    if (check_collision() && direction == 0)
    {
        num1++;
    }
    else if (check_collision() && direction == 1)
    {
        num2++;
    }
    else if (check_collision() && direction == 2)
    {
        num3++;
    }
    else if (check_collision() && direction == 3)
    {
        num4++;
    }

    if (check_collision()) {
        game_over = true;
        reward = -50.0;
    }

    if ((num1 > 5) || (num2 > 5) || (num3 > 5) || (num4 > 5)) {
        game_over = true;
        reward = -30.0;
    }

    if (steps_without_food > 500) {
        game_over = true;
        reward = -100.0;
    }
    return reward;
}

void SnakeEnvironment::render(sf::RenderWindow& window, float offset_x, float offset_y) {
    sf::RectangleShape cell(sf::Vector2f(cell_size - 1, cell_size - 1));
    for (const auto& segment : snake) {
        cell.setPosition(offset_x + segment.x * cell_size, offset_y + segment.y * cell_size);
        cell.setFillColor(sf::Color::Blue);
        window.draw(cell);
    }
    cell.setPosition(offset_x + food.x * cell_size, offset_y + food.y * cell_size);
    cell.setFillColor(sf::Color::Red);
    window.draw(cell);
    sf::CircleShape head_circle(cell_size / 2);
    head_circle.setPosition(offset_x + snake.front().x * cell_size, offset_y + snake.front().y * cell_size);
    head_circle.setFillColor(sf::Color::White);
    window.draw(head_circle);
}

Visualizer::Visualizer(int width, int height) : window_width(width), window_height(height) {
    window.create(sf::VideoMode(width, height), "Snake Game - Genetic Evolution");
}

Visualizer::~Visualizer() {
    window.close();
}

void Visualizer::render_game(SnakeEnvironment& env, double fitness, int hits, double avg_fit, int gen, int total_gens) {
    window.clear(sf::Color(30, 30, 40));
    sf::RectangleShape bg(sf::Vector2f((float)window_width, (float)window_height));
    bg.setFillColor(sf::Color(20, 25, 35));
    window.draw(bg);
    sf::Text title;
    title.setFont(font);
    title.setString("SNAKE AI - Generation " + std::to_string(gen) + "/" + std::to_string(total_gens) +
        " | Best Fitness: " + std::to_string((int)fitness) +
        " | Avg Fitness: " + std::to_string((int)avg_fit) +
        " | Best Score: " + std::to_string(hits));
    title.setCharacterSize(16);
    title.setFillColor(sf::Color::White);
    title.setPosition(20.0f, 10.0f);
    window.draw(title);
    int game_width = env.grid_width * env.cell_size;
    int game_height = env.grid_height * env.cell_size;
    float game_x = (window_width - game_width) / 2;
    float game_y = 80;
    sf::RectangleShape game_bg(sf::Vector2f(game_width, game_height));
    game_bg.setPosition(game_x, game_y);
    game_bg.setFillColor(sf::Color(10, 20, 10));
    game_bg.setOutlineThickness(3);
    game_bg.setOutlineColor(sf::Color::White);
    window.draw(game_bg);
    env.render(window, game_x, game_y);
    sf::Text stats;
    stats.setFont(font);
    std::stringstream ss;
    ss << "Score: " << env.score << " | Length: " << env.snake.size() << " | Steps: " << env.steps_without_food;
    stats.setString(ss.str());
    stats.setCharacterSize(14);
    stats.setFillColor(sf::Color::White);
    stats.setPosition(20.0f, (float)(window_height - 50));
    window.draw(stats);
    sf::Text progress;
    progress.setFont(font);
    progress.setString("Training: Generation " + std::to_string(gen) + "/" + std::to_string(total_gens));
    progress.setCharacterSize(12);
    progress.setFillColor(sf::Color::Green);
    progress.setPosition(20.0f, (float)(window_height - 25));
    window.draw(progress);
    window.display();
}

void Visualizer::handle_events() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) window.close();
    }
}

GeneticSnake::GeneticSnake(int pop_size, double mut_rate, double cross_rate)
    : population_size(pop_size), mutation_rate(mut_rate), crossover_rate(cross_rate),
    visualizer(800, 600) {
    rng.seed((unsigned int)std::chrono::steady_clock::now().time_since_epoch().count());
}

GeneticSnake::~GeneticSnake() {
    for (auto ind : population) delete ind;
}

void GeneticSnake::copy_weights(Individual* src, Individual* dst) {
    std::string temp_file = "tmp_weights.bin";
    src->brain->save(temp_file);
    dst->brain->load(temp_file);
    std::remove(temp_file.c_str());
}

void GeneticSnake::mutate_weights(Individual* individual) {
    if ((double)(rng() % 100) / 100.0 < mutation_rate) {
        std::string temp_file = "tmp_mutate.bin";
        individual->brain->save(temp_file);
        individual->brain->load(temp_file);
        std::remove(temp_file.c_str());
    }
}

void GeneticSnake::crossover_weights(Individual* parent1, Individual* parent2, Individual* child) {
    if ((double)(rng() % 100) / 100.0 < crossover_rate) {
        copy_weights(parent1, child);
    }
    else {
        copy_weights(parent2, child);
    }
}

void GeneticSnake::initialize_population() {
    std::vector<double> test_state = SnakeEnvironment(20, 15, 25).get_state();
    int input_size = (int)test_state.size();
    std::cout << "Actual state size: " << input_size << std::endl;
    for (int i = 0; i < population_size; i++) {
        Individual* ind = new Individual(0.001);
        ind->brain->add_layer(input_size, 128, "relu");
        ind->brain->add_layer(128, 64, "relu");
        ind->brain->add_layer(64, 32, "relu");
        ind->brain->add_layer(32, 4, "softmax");
        population.push_back(ind);
    }
}

void GeneticSnake::normalize_state(std::vector<double>& state) {
    for (size_t i = 0; i < state.size(); i++) {
        if (std::isnan(state[i]) || std::isinf(state[i])) state[i] = 0;
        if (state[i] > 1) state[i] = 1;
        if (state[i] < -1) state[i] = -1;
    }
}

double GeneticSnake::calculate_fitness(int score, int length, int steps) {
    if (score == 0) return steps * 0.1;
    if (score == 1) return 500 + length * 10 + steps;
    if (score == 2) return 2000 + length * 20 + steps * 2;
    if (score == 3) return 5000 + length * 50 + steps * 3;
    if (score >= 4) return 10000 * score + length * 100 + steps * 5;
    return score * 100 + length * 10 + steps;
}

void GeneticSnake::evaluate_individual(Individual* individual, SnakeEnvironment& env, bool visualize, int gen, int total_gens) {
    env.reset();
    int steps_taken = 0;
    for (int step = 0; step < 5000; step++) {
        std::vector<double> state = env.get_state();
        normalize_state(state);
        Matrix input((int)state.size(), 1);
        for (size_t j = 0; j < state.size(); j++) {
            input.entries[j][0] = state[j];
        }
        Matrix* output = individual->brain->forward(&input);
        int action = 0;
        double max_prob = output->entries[0][0];
        for (int j = 1; j < 4; j++) {
            if (output->entries[j][0] > max_prob) {
                max_prob = output->entries[j][0];
                action = j;
            }
        }
        env.step(action);
        steps_taken++;
        delete output;
        if (visualize) {
            visualizer.render_game(env, individual->fitness, individual->score, 0, gen, total_gens);
            sf::sleep(sf::milliseconds(10));
            visualizer.handle_events();
            if (!visualizer.is_open()) return;
        }
        if (!env.is_alive()) break;
    }
    individual->score = env.score;
    individual->length = (int)env.snake.size();
    individual->fitness = calculate_fitness(env.score, (int)env.snake.size(), steps_taken);
}

void GeneticSnake::run_visualization(int generations) {
    initialize_population();
    for (int gen = 0; gen < generations; gen++) {
        for (auto individual : population) {
            SnakeEnvironment env(20, 15, 25);
            evaluate_individual(individual, env, false, gen + 1, generations);
        }
        std::sort(population.begin(), population.end(),
            [](Individual* a, Individual* b) { return a->fitness > b->fitness; });
        double best_fit = population[0]->fitness;
        double avg_fit = 0;
        for (auto ind : population) avg_fit += ind->fitness;
        avg_fit /= population_size;
        std::cout << "Gen " << gen + 1 << "/" << generations
            << " | Best: " << (int)best_fit
            << " | Avg: " << (int)avg_fit
            << " | Best Score: " << population[0]->score
            << " | Best Length: " << population[0]->length << std::endl;
        SnakeEnvironment best_env(20, 15, 25);
        evaluate_individual(population[0], best_env, true, gen + 1, generations);
        visualizer.render_game(best_env, best_fit, population[0]->score, avg_fit, gen + 1, generations);
        visualizer.handle_events();
        if (!visualizer.is_open()) return;
        std::vector<Individual*> new_population;
        int elite_count = (int)(population_size * 0.4);
        for (int i = 0; i < elite_count; i++) {
            Individual* elite = new Individual(0.001);
            copy_weights(population[i], elite);
            new_population.push_back(elite);
        }
        while ((int)new_population.size() < population_size) {
            int idx1 = rng() % population_size;
            int idx2 = rng() % population_size;
            Individual* parent1 = population[idx1];
            Individual* parent2 = population[idx2];
            Individual* child = new Individual(0.001);
            if (rng() % 2 == 0) {
                copy_weights(parent1, child);
            }
            else {
                copy_weights(parent2, child);
            }
            if ((double)(rng() % 100) / 100.0 < mutation_rate) {
                std::string temp_file = "tmp_mutate_2.bin";
                child->brain->save(temp_file);
                child->brain->load(temp_file);
                std::remove(temp_file.c_str());
            }
            new_population.push_back(child);
        }
        for (auto ind : population) delete ind;
        population = new_population;
        sf::sleep(sf::milliseconds(20));
    }
    std::sort(population.begin(), population.end(),
        [](Individual* a, Individual* b) { return a->fitness > b->fitness; });

    std::cout << "\n=== BEST SNAKE AI ===" << std::endl;
    std::cout << "Fitness: " << population[0]->fitness << std::endl;
    std::cout << "High Score: " << population[0]->score << std::endl;
    std::cout << "Length: " << population[0]->length << std::endl;
    population[0]->brain->save("snake_model.bin");
    SnakeEnvironment final_env(20, 15, 25);
    evaluate_individual(population[0], final_env, true, generations, generations);
    while (visualizer.is_open()) {
        visualizer.handle_events();
        sf::sleep(sf::milliseconds(100));
    }
}