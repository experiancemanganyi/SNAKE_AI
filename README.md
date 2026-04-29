# 🐍 Snake AI Game (C++ | SFML | Neural Networks | Genetic Algorithm | Reinforcement Learning)

## 📌 Overview

This project is an intelligent version of the classic **Snake Game**, built in **C++** using **SFML** for graphics.
An AI agent learns to play the game autonomously using **Neural Networks**, **Genetic Algorithms**, and **Reinforcement Learning**.

---

## 🚀 Features

* Real-time Snake game using **SFML**
* Fully AI-controlled gameplay
* Neural network decision making
* Training with Genetic Algorithm + Reinforcement Learning
* Evolution across generations
* Modular and extensible design

---

## 🧠 How It Works

* The snake observes its environment (food, danger, direction)
* A neural network decides the next move
* Genetic Algorithm evolves better agents over time
* Reinforcement Learning refines behavior using rewards

---

## 🛠️ Tech Stack

* **C++**
* **SFML**
* Neural Networks
* Genetic Algorithms
* Reinforcement Learning

---

## 📂 Project Structure

```id="structure"
 /SnakeAI
 │── main.cpp
 │── matrix.cpp
 │── ops.cpp
 │── genetic_algo.cpp
 │── NerualNetwork.cpp
 │── assets/
 │── README.md
```

---

## ⚙️ Setup Instructions

### 🔧 Prerequisites

* C++ compiler (MSVC / g++ / clang)
* SFML installed
* Git installed

---

## 📥 Clone the Repository

```bash id="clone"
git clone https://github.com/your-username/snake-ai.git
cd snake-ai
```

---

## ▶️ Build & Run (Windows - MSVC)

If you're using **Visual Studio Developer Command Prompt**, compile using:

```bash id="msvc"
cl /EHsc main.cpp matrix.cpp ops.cpp genetic_algo.cpp NerualNetwork.cpp
```

Then run:

```bash id="run"
main.exe
```

---

## ▶️ Build & Run (Alternative - g++)

```bash id="gpp"
g++ -std=c++17 main.cpp matrix.cpp ops.cpp genetic_algo.cpp NerualNetwork.cpp -o snake
./snake
```

---

## ⚠️ Notes

* Ensure SFML is properly linked if your project uses rendering
* Fix typo if needed: `NerualNetwork.cpp` → `NeuralNetwork.cpp` (recommended)
* Place required SFML `.dll` files in the executable directory (Windows)

---

## 📊 Training Process

1. Initialize snake population
2. Run simulation
3. Evaluate fitness
4. Select best agents
5. Apply crossover + mutation
6. Repeat for generations
7. Apply RL fine-tuning

---

## 📈 Future Improvements

* Save/load trained models (.dat)
* Deep Q-Learning (DQN)
* Visualization tools
* Performance optimization

---

## 🤝 Contributing

Pull requests are welcome.

---

## 📜 License

MIT License

---
