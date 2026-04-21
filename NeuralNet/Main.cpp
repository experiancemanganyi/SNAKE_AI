#include "genetic_algo.h"

int main() {
    srand((unsigned int)time(nullptr));
    GeneticSnake ga(100, 0.15, 0.9);
    ga.run_visualization(5000);
    return 0;
}