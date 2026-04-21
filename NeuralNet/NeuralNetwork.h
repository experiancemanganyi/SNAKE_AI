#pragma once
#ifndef NEURALNET_POINT_H
#define NEURALNET_POINT_H

#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <cmath>
#include "matrix.h"
#include "ops.h"

class Layer {
public:
    Matrix* weights;
    Matrix* bias;
    Matrix* output;
    Matrix* input;
    Matrix* weight_gradients;
    Matrix* bias_gradients;
    std::string activation;

    Layer(int input_size, int output_size, std::string act = "relu");
    ~Layer();

    void update_weights(double learning_rate);
    void zero_gradients();
};

class NeuralNet {
private:
    std::vector<Layer*> layers;
    double learning_rate;

    double activate(double x, const std::string& type);
    double activate_derivative(double x, const std::string& type);
    Matrix* apply_activation(Matrix* m, const std::string& type);
    Matrix* apply_activation_derivative(Matrix* m, const std::string& type);

public:
    NeuralNet(double lr = 0.01);
    ~NeuralNet();

    void add_layer(int input_size, int output_size, std::string activation = "relu");
    Matrix* forward(Matrix* input);
    void backward(Matrix* target);
    void update_weights();
    void train(std::vector<Matrix*>& inputs, std::vector<Matrix*>& targets, int epochs);
    Matrix* predict(Matrix* input);
    void print_architecture();
    double compute_loss(Matrix* predicted, Matrix* actual);
    void save(const std::string& filename);
    void load(const std::string& filename);
};

#endif