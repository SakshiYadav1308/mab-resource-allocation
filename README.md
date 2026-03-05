# 🚀 Multi-Armed Bandit (MAB) Resource Allocation Engine

## 📌 Overview
This project is a high-performance, object-oriented C++ simulation engine designed to solve the Multi-Armed Bandit (MAB) problem. It models dynamic resource allocation and server routing using Game Theory and Reinforcement Learning principles. 

Instead of relying on standard Python libraries, the core statistical algorithms and environments were built from scratch in C++ to optimize execution speed, processing tens of thousands of real-time routing decisions in milliseconds.

## 🧠 Algorithms Implemented
The engine evaluates three distinct decision-making algorithms, balancing the classic **Exploration vs. Exploitation** dilemma:

* **Epsilon-Greedy:** A baseline approach that exploits the best-known option 90% of the time and explores randomly 10% of the time.
* **Upper Confidence Bound (UCB1):** A deterministic algorithm that uses mathematical optimism to explore options that have the highest uncertainty, adapting quickly to new data.
* **Thompson Sampling:** A sophisticated Bayesian probabilistic algorithm that builds Beta distributions (using Gamma curve mathematics) to seamlessly balance exploration and exploitation.

## ⚙️ Architecture & Features
* **Object-Oriented C++ Backend:** Utilizes abstract classes, inheritance, and pure virtual functions for modular agent design (`mab_agent.hpp`).
* **Trace-Driven Simulation:** Capable of ingesting massive time-series CSV datasets (`main_trace.cpp` & `main_gradual.cpp`) to evaluate algorithms on historical logs.
* **Non-Stationary Environments:** Simulates chaotic real-world server environments (sudden outages and gradual decay) to test algorithmic adaptability.
* **Data Visualization:** Integrated Python/Matplotlib ETL pipeline to parse C++ outputs into Regret Curves and performance graphs.

## 📊 Performance Analysis: Environment Volatility

### Experiment 1: The Sudden Crash Test
To test resilience, a dataset of 10,000 requests was generated where the best-performing server suffered a massive simulated outage at Step 4,000. 

![Sudden Crash Results](data/trace_graph.png)

**Conclusion:** **UCB1 (c=2.0)** utilized its high exploration bound to immediately identify the network shift, significantly outperforming Thompson Sampling, which suffered from "prior inertia" due to its massive historical probability curve.

### Experiment 2: Gradual Server Degradation
To test the limits of Bayesian updating, a second dataset simulated a slow memory leak where the primary server decayed from a 90% to 30% success rate over 6,000 requests.

![Gradual Shift Results](data/gradual_graph.png)

**Conclusion:** While Thompson Sampling smoothly tracked the gradual degradation, our simulation proved that a highly tuned **UCB1** still outperformed it. Thompson Sampling's heavy mathematical inertia from early successes made it sluggish to switch servers, whereas UCB1's aggressive exploration forced it to discover the rising alternative server much faster.

**The "Industry Standard" Paradox:** Despite UCB1's raw performance in these simulations, Thompson Sampling remains the wider industry standard for dynamic routing. UCB1's victory relies heavily on its `c` parameter being perfectly manually tuned to the specific reward scale of the environment. In massive, unpredictable production environments where hyperparameter tuning is impossible, Thompson Sampling's parameter-free Bayesian robustness makes it the safer, hands-off choice.

## 🌍 Real-World Integration & API Usage

This engine is a fully decoupled, header-only C++ library ready for live production environments. Based on our empirical trace data, we recommend the following deployment strategy:

### Scenario A: Highly Volatile Networks (Sudden Outages)
If you have the engineering bandwidth to tune the exploration parameter and your infrastructure is prone to sudden fiber-cuts or instant crashes, **UCB1** guarantees the fastest adaptation.

```cpp
#include "include/mab_agent.hpp"

// Initialize UCB1 with a tuned parameter (e.g., c=2.0)
UCB1 load_balancer(3, 2.0); 

int target_server = load_balancer.select_action();
bool success = route_traffic(target_server);
load_balancer.update_reward(target_server, success ? 1.0 : 0.0);
```

### Scenario B: Massive Scale & Unknown Variance
If your reward scales are completely unknown, highly variable, or you cannot manually tune parameters for thousands of microservices, fallback to **Thompson Sampling**. It adapts probabilistically to gradual degradation without human intervention.

```cpp
#include "include/mab_agent.hpp"

// Initialize Thompson Sampling (Zero parameters to tune!)
ThompsonSampling stable_balancer(3); 

int target_server = stable_balancer.select_action();
bool success = route_traffic(target_server);
stable_balancer.update_reward(target_server, success ? 1.0 : 0.0);
```

## 💻 How to Build and Run

This project requires a standard C++ compiler (`g++`) and Python 3.

### 1. Generate the synthetic server logs (Crash & Gradual)

```bash
cd scripts
python generate_logs.py
python generate_gradual.py
```

### 2. Compile and run the C++ Trace-Driven Engines

```bash
cd ../src
g++ main_trace.cpp -o main_trace
./main_trace

g++ main_gradual.cpp -o main_gradual
./main_gradual
```

### 3. Generate the performance graphs

```bash
cd ../scripts
python plot_trace.py
python plot_gradual.py
```

## 🛡️ Production Hardening: Concurrency & Thread Safety

In a live CDN or high-frequency trading environment, a Multi-Armed Bandit engine will be hit by thousands of concurrent asynchronous requests. Standard C++ implementations suffer from severe race conditions if two threads attempt to read and update an arm's Q-value at the exact same microsecond.

To solve this, the `mab_agent.hpp` library has been fortified with OS-level concurrency locks. Due to compiler constraints with MinGW POSIX threads, we bypassed `std::mutex` and implemented native **Windows API `CRITICAL_SECTION`** locks wrapped in a custom RAII (`Resource Acquisition Is Initialization`) class. This ensures thread-safe mathematical updates with zero memory leaks, proven via our multi-threaded stress tests.

To run the concurrency stress test:
```bash
g++ tests/concurrency_test.cpp -o tests/run_concurrency
tests\run_concurrency.exe
```

## 🚀 Future Scope & Architectural Decisions

The C++ trace-driven architecture is fully decoupled from the synthetic environment. The immediate next phase is to deploy the data ingestion engine on real-world Content Delivery Network (CDN) latency datasets to verify regret bounds against live internet traffic.

### Data Structure Optimization: Priority Queues vs. Vectors
Currently, action selection relies on an O(n) linear scan of a C++ `std::vector` to find the optimal server. For massive-scale server clusters (e.g., 10,000+ microservices), this creates a CPU bottleneck. 

To achieve O(1) optimal action selection, a **Max-Heap (`std::priority_queue`)** is the ideal data structure, but it can only be selectively applied based on the algorithm's underlying mathematics:

* **Epsilon-Greedy:** Perfectly suited for a Priority Queue. A server's average win rate only updates when that specific server is pulled, allowing for an efficient O(log n) heap update.
* **UCB1:** Must remain a `std::vector`. The UCB formula includes the total requests globally. Every time *any* server is pulled, the global total increases, which alters the upper confidence bound of every single node in the network simultaneously. Rebuilding the entire heap on every request would cost O(n), negating the structural advantage of the queue.

### Future Mathematical Optimizations: Segment Trees
To bypass the O(n) global time bottleneck in UCB1 mentioned above, future iterations of this engine will utilize a **Segment Tree (or Fenwick Tree)**. By propagating the global total time updates through the tree branches dynamically, we can reduce the UCB1 selection and update time complexity down to O(log n), allowing the engine to scale to millions of active nodes seamlessly.