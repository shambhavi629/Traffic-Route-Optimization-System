# Traffic Route Optimization System

This project is a traffic route optimization system developed in C++ to explore how shortest path algorithms work on road networks. The main goal of this project was to understand graph algorithms through a practical application instead of solving only individual coding problems.

The program generates a synthetic city road network with up to 500 nodes and models roads as weighted edges. Different traffic conditions such as free flow, light traffic, moderate congestion, heavy traffic, and severe traffic are simulated by changing the edge weights. Based on the selected traffic condition, the program finds the shortest route between any two locations.

The project implements both **Dijkstra's Algorithm** and **Bidirectional Dijkstra** and compares their performance on the same graph. It also measures execution time, path cost, path length, and the number of nodes explored, making it easier to observe how both algorithms behave on different network sizes and traffic conditions.

Everything runs through a simple console interface where users can generate a city graph, change traffic conditions, run either algorithm individually, or compare both algorithms side by side.

## Features

- Generate synthetic city road networks
- Implement Dijkstra's Algorithm
- Implement Bidirectional Dijkstra
- Simulate multiple traffic conditions
- Compare both algorithms using benchmark metrics
- Display graph information and adjacency list
- Simple console-based interface

## Technologies Used

- C++
- STL
- Graph Data Structures
- Dijkstra's Algorithm
- Bidirectional Dijkstra
- Object-Oriented Programming (OOP)

## Running the Project

Compile the project using:

```bash
make
```

Run the generated executable.

## Future Improvements

- Add A* Search Algorithm
- Improve the traffic simulation model
- Add graphical visualization
- Integrate real map datasets instead of synthetic road networks

This project was built as a learning project to strengthen my understanding of graph algorithms, data structures, and performance analysis through a practical implementation.
