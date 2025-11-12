# High-Performance C++ Order Book Simulator

---

## Basic Overview

An **order book** is the central structure used by financial exchanges (Nasdaq, etc.) to match buyers and sellers. It keeps track of the current buy orders (bids) and sell orders (asks) for a given asset, usually a stock or crypto.
- A **buy order** means someone wants to purchase at a certain price or lower.
- A **sell order** means someone wants to sell at a certain price or higher.
- Each order has a price and a quantity.
  
Orders are grouped by price into two lists:
- **Bids**: sorted from highest to lowest price (best offers to buy)
- **Asks**: sorted from lowest to highest price (best offers to sell)

The best bid and best ask define the **market price**: the point where buyers and sellers are closest to agreement.

When a new order arrives, the engine checks if it can be matched with an existing order on the opposite side:
- If yes, a **trade** occurs.
- If not, the new order stays in the book, waiting for a future match.

This process repeats continuously, updating the market in real time.

---

## Lower-Level Overview

The simulator models the Limit Order Book using 2 core ideas:
- A *price-ordered map* for each side of the market
- A *queue of orders* at each price level to enforce **price-time priority**

While focusing on high performance, low latency, and memory efficiency.

When a new order arrives, the engine checks whether it can be matched against existing orders on the opposite side. Matching occurs whenever a buy price meets or exceeds the best sell price, or vice versa. Partial and full matches generate trades, while any remaining quantity is inserted back into the book at its corresponding price level.

The system supports three fundamental operations:
- **Add**: Insert a new order and trigger matching if applicable.
- **Cancel**: Remove an existing order from the book.
- **Modify**: Cancel and reinsert an order with updated parameters.
Implemented in O(1) or O(log N) time, ensuring scalability.

---

## Key Features

- **High-performance matching engine** capable of processing over 1M+ orders per second with minimal latency
- **Realistic market simulation** supporting limit, market, cancel, and modify order types with full price-time priority
- **Memory-efficient architecture** using preallocated pools, cache-aligned data structs, and minimal dynamic allocations
- **Benchmark and profiling suite** for latency measurement and flame-gtaph visualization
- **Modular design** - easy to extend with concurrency or real-time visualization
- **C++20** features, including RAII, move semantics, `constexpr`, etc

---

## Efficiency and Memory Design

Unlike a basic LOB implementation that relies heavily on STL containers and heap allocations, this implementation is specifically engineered for **performance** and **cache locality**.
- **Preallocated memory pools** and **object reuse** eliminate costly `new / delete` operations in hot paths
- **Cache-aligned data layouts** reduce pointer chasing
- **Profiling-driven optimization** using high-resolution timers and performance counters ensures *microsecond-level* latency

---

## Motivation

I created this project to explore the world of **finance** and **high-performance systems**. Modern financial exchanges operate at extreme scale, and this simulator is designed to replicate those constraints in a controlled environment.