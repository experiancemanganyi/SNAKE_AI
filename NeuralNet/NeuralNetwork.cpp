#include "NeuralNetwork.h"

double clamp(double v) {
    if (v > 1.0) return 1.0;
    if (v < -1.0) return -1.0;
    return v;
}

Layer::Layer(int input_size, int output_size, std::string act) : activation(act) {
    weights = new Matrix(output_size, input_size);
    bias = new Matrix(output_size, 1);
    weight_gradients = new Matrix(output_size, input_size);
    bias_gradients = new Matrix(output_size, 1);
    input = nullptr;
    output = nullptr;

    double limit = sqrt(6.0 / (input_size + output_size));
    for (int i = 0; i < output_size; i++) {
        bias->entries[i][0] = 0.0;
        for (int j = 0; j < input_size; j++) {
            weights->entries[i][j] = Matrix::uniform_distribution(-limit, limit);
        }
    }
    zero_gradients();
}

Layer::~Layer() {
    delete weights;
    delete bias;
    delete weight_gradients;
    delete bias_gradients;
    if (input) delete input;
    if (output) delete output;
}

void Layer::zero_gradients() {
    for (int i = 0; i < weight_gradients->rows; i++) {
        for (int j = 0; j < weight_gradients->cols; j++) {
            weight_gradients->entries[i][j] = 0.0;
        }
    }
    for (int i = 0; i < bias_gradients->rows; i++) {
        bias_gradients->entries[i][0] = 0.0;
    }
}

void Layer::update_weights(double lr) {
    for (int i = 0; i < weights->rows; i++) {
        for (int j = 0; j < weights->cols; j++) {
            weights->entries[i][j] -= lr * clamp(weight_gradients->entries[i][j]);
        }
        bias->entries[i][0] -= lr * clamp(bias_gradients->entries[i][0]);
    }
}

NeuralNet::NeuralNet(double lr) : learning_rate(lr) {}

NeuralNet::~NeuralNet() {
    for (Layer* layer : layers) {
        delete layer;
    }
}

double NeuralNet::activate(double x, const std::string& type) {
    if (type == "sigmoid") return 1.0 / (1.0 + exp(-x));
    if (type == "tanh") return tanh(x);
    if (type == "relu") return x > 0 ? x : 0.0;
    if (type == "leaky_relu") return x > 0 ? x : 0.01 * x;
    if (type == "linear") return x;
    return x > 0 ? x : 0.0;
}

double NeuralNet::activate_derivative(double x, const std::string& type) {
    if (type == "sigmoid") {
        double s = 1.0 / (1.0 + exp(-x));
        return s * (1 - s);
    }
    if (type == "tanh") {
        double t = tanh(x);
        return 1 - t * t;
    }
    if (type == "relu") return x > 0 ? 1.0 : 0.0;
    if (type == "leaky_relu") return x > 0 ? 1.0 : 0.01;
    if (type == "linear") return 1.0;
    return x > 0 ? 1.0 : 0.0;
}

Matrix* NeuralNet::apply_activation(Matrix* m, const std::string& type) {
    Matrix* mat = m->copy();
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            double x = m->entries[i][j];
            if (type == "sigmoid")
                mat->entries[i][j] = 1.0 / (1.0 + exp(-x));
            else if (type == "tanh")
                mat->entries[i][j] = tanh(x);
            else if (type == "relu")
                mat->entries[i][j] = x > 0 ? x : 0.0;
            else if (type == "leaky_relu")
                mat->entries[i][j] = x > 0 ? x : 0.01 * x;
            else
                mat->entries[i][j] = x;
        }
    }
    return mat;
}

Matrix* NeuralNet::apply_activation_derivative(Matrix* m, const std::string& type) {
    Matrix* mat = m->copy();
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            double x = m->entries[i][j];
            if (type == "sigmoid") {
                double s = 1.0 / (1.0 + exp(-x));
                mat->entries[i][j] = s * (1 - s);
            }
            else if (type == "tanh") {
                double t = tanh(x);
                mat->entries[i][j] = 1 - t * t;
            }
            else if (type == "relu")
                mat->entries[i][j] = x > 0 ? 1.0 : 0.0;
            else if (type == "leaky_relu")
                mat->entries[i][j] = x > 0 ? 1.0 : 0.01;
            else
                mat->entries[i][j] = 1.0;
        }
    }
    return mat;
}

void NeuralNet::add_layer(int input_size, int output_size, std::string activation) {
    layers.push_back(new Layer(input_size, output_size, activation));
}

Matrix* NeuralNet::forward(Matrix* input) {
    Matrix* current = input->copy();

    for (size_t i = 0; i < layers.size(); i++) {
        Layer* layer = layers[i];

        if (layer->input) delete layer->input;
        layer->input = current->copy();

        Matrix* weighted = dot(layer->weights, current);
        Matrix* biased = add(weighted, layer->bias);
        Matrix* activated = apply_activation(biased, layer->activation);

        if (layer->output) delete layer->output;
        layer->output = activated->copy();

        delete current;
        delete weighted;
        delete biased;
        current = activated;
    }

    return current;
}

void NeuralNet::backward(Matrix* target) {
    std::vector<Matrix*> gradients;

    Layer* output_layer = layers.back();
    Matrix* error = subtract(output_layer->output, target);
    Matrix* derivative = apply_activation_derivative(output_layer->output, output_layer->activation);
    Matrix* delta = multiply(error, derivative);
    gradients.push_back(delta);

    delete error;
    delete derivative;

    for (int i = layers.size() - 2; i >= 0; i--) {
        Layer* current = layers[i];
        Layer* next = layers[i + 1];

        Matrix* weights_T = transpose(next->weights);
        Matrix* delta_prev = dot(weights_T, gradients[0]);
        Matrix* deriv = apply_activation_derivative(current->output, current->activation);
        Matrix* delta_current = multiply(delta_prev, deriv);

        gradients.insert(gradients.begin(), delta_current);

        delete weights_T;
        delete delta_prev;
        delete deriv;
    }

    for (size_t i = 0; i < layers.size(); i++) {
        Layer* layer = layers[i];
        layer->zero_gradients();

        Matrix* input_T = transpose(layer->input);
        Matrix* weight_grad = dot(gradients[i], input_T);

        for (int j = 0; j < weight_grad->rows; j++) {
            for (int k = 0; k < weight_grad->cols; k++) {
                layer->weight_gradients->entries[j][k] += weight_grad->entries[j][k];
            }
            layer->bias_gradients->entries[j][0] += gradients[i]->entries[j][0];
        }

        delete input_T;
        delete weight_grad;
    }

    for (Matrix* grad : gradients) {
        delete grad;
    }
}

void NeuralNet::update_weights() {
    for (Layer* layer : layers) {
        layer->update_weights(learning_rate);
    }
}

double NeuralNet::compute_loss(Matrix* p, Matrix* t) {
    double loss = 0;
    for (int i = 0; i < p->rows; i++)
        for (int j = 0; j < p->cols; j++) {
            double d = p->entries[i][j] - t->entries[i][j];
            loss += d * d;
        }
    return loss / (p->rows * p->cols);
}

void NeuralNet::train(std::vector<Matrix*>& inputs, std::vector<Matrix*>& targets, int epochs) {
    for (int epoch = 0; epoch < epochs; epoch++) {
        double total_loss = 0;

        for (size_t i = 0; i < inputs.size(); i++) {
            Matrix* prediction = forward(inputs[i]);
            total_loss += compute_loss(prediction, targets[i]);

            backward(targets[i]);
            update_weights();

            delete prediction;
        }

        double avg_loss = total_loss / inputs.size();

        if (epoch % 100 == 0) {
            std::cout << "Epoch " << epoch << ", Loss: " << avg_loss << "\n";
        }
    }
}

Matrix* NeuralNet::predict(Matrix* input) {
    return forward(input);
}

void NeuralNet::print_architecture() {
    std::cout << "\n=== Neural Network Architecture ===\n";
    for (size_t i = 0; i < layers.size(); i++) {
        std::cout << "Layer " << i << ": "
            << layers[i]->weights->rows << " neurons, "
            << "activation: " << layers[i]->activation << "\n";
    }
    std::cout << "Learning rate: " << learning_rate << "\n\n";
}

void NeuralNet::save(const std::string& filename) {
    std::ofstream file(filename);

    file << layers.size() << "\n";
    file << learning_rate << "\n";

    for (size_t i = 0; i < layers.size(); i++) {
        Layer* layer = layers[i];
        file << layer->weights->rows << " " << layer->weights->cols << "\n";
        file << layer->activation << "\n";

        for (int j = 0; j < layer->weights->rows; j++) {
            for (int k = 0; k < layer->weights->cols; k++) {
                file << layer->weights->entries[j][k] << " ";
            }
            file << "\n";
        }

        for (int j = 0; j < layer->bias->rows; j++) {
            file << layer->bias->entries[j][0] << "\n";
        }
    }

    file.close();
  //  std::cout << "Model saved to " << filename << "\n";
}

void NeuralNet::load(const std::string& filename) {
    std::ifstream file(filename);

    size_t num_layers;
    file >> num_layers;
    file >> learning_rate;

    for (size_t i = 0; i < layers.size(); i++) {
        delete layers[i];
    }
    layers.clear();

    for (size_t i = 0; i < num_layers; i++) {
        int rows, cols;
        std::string act;
        file >> rows >> cols;
        file >> act;

        Layer* layer = new Layer(cols, rows, act);

        for (int j = 0; j < rows; j++) {
            for (int k = 0; k < cols; k++) {
                file >> layer->weights->entries[j][k];
            }
        }

        for (int j = 0; j < rows; j++) {
            file >> layer->bias->entries[j][0];
        }

        layers.push_back(layer);
    }

    file.close();
  //  std::cout << "Model loaded from " << filename << "\n";
}