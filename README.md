# Hexagonal Map Pathfinding - Algorithms and Data Structures Project 2024-25

[![C](https://img.shields.io/badge/C-11-A8B9CC)](https://en.cppreference.com/w/c/11) [![Algorithm](https://img.shields.io/badge/Algorithm-Dijkstra-2E7D32)](https://en.wikipedia.org/wiki/Dijkstra%27s_algorithm) [![Map](https://img.shields.io/badge/Map-Hexagonal-6A1B9A)](https://www.redblobgames.com/grids/hexagons/) [![License: MIT](https://img.shields.io/badge/License-MIT-yellow)](LICENSE) [![Politecnico di Milano](https://img.shields.io/badge/Politecnico_di_Milano-API_2024--25-1D3C6E)](https://www.polimi.it/)

**Algorithms and Data Structures Project** (Progetto di Algoritmi e Strutture Dati), the final project of the course **Algorithms and Principles of Computer Science** (Algoritmi e Principi dell'Informatica, API) at Politecnico di Milano, academic year 2024-25.

Professor: Matteo Pradella

## Overview

A C program that finds minimum-cost paths on a map of hexagonal tiles. Each tile has a traversal cost, and tiles can be connected by air routes. The program reads commands from standard input and answers each one on standard output:

| Command | Description |
|---------|-------------|
| `init <columns> <rows>` | creates a new map with every tile cost set to 1 |
| `change_cost <x> <y> <v> <radius>` | changes the cost of the tiles within `radius` of `(x, y)`, scaled by distance |
| `toggle_air_route <x1> <y1> <x2> <y2>` | adds the air route from one tile to another, or removes it if it already exists |
| `travel_cost <xs> <ys> <xd> <yd>` | prints the minimum cost from source to destination, or `-1` if it is unreachable or the coordinates are invalid |

The program is graded on correctness and on the memory and CPU time used by the official test cases. The full specification is in [documents/Specifica_2024-2025.pdf](documents/Specifica_2024-2025.pdf).

## Implementation

- **Map**: a single array of tiles in row-major order, using offset coordinates so the six neighbours of a tile depend on whether its row is even or odd. Each tile stores its cost and up to five outgoing air routes inline, with no per-tile allocation.
- **change_cost**: a breadth-first search from `(x, y)` finds the hexagonal distance of every tile within the radius. Each tile's cost then changes by `v · (radius - d) / radius`, rounded down and clamped at zero.
- **toggle_air_route**: a new route's cost is the floor of the average of the tile's cost and its existing routes' costs, as defined by the specification.
- **travel_cost**: Dijkstra's algorithm with a binary min-heap as the priority queue. Leaving a tile costs that tile's cost, air routes are extra edges, and tiles with cost 0 can be entered but not left. Stale heap entries are skipped instead of being updated in place.

## Build and run

```bash
gcc -std=c11 -O2 -o api 24.c -lm
./api < input.txt
```

## Tools

| Description | Tool |
|-------------|------|
| Language    | C11 |
| Compiler    | gcc |

## License

Distributed under the [MIT License](LICENSE).
