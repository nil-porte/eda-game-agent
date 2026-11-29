# Maat — Autonomous Game-Playing Agent

A rule-based **C++ agent** for *Money Heist*, a turn-based programming game used in the **Algorithms and Data Structures (EDA)** course at the Facultat d'Informàtica de Barcelona (**FIB–UPC**).

## The game

Four teams compete on a **60 × 60** grid over **200 rounds**. Each team controls a professor and a group of soldiers. Teams collect money and resources, can attack opponents, and can open safes to score points. A safe's code is a partition of its numerical clues into triplets: in each triplet, one number must be the sum of the other two.

## How the agent works

The agent uses **BFS** to find and navigate towards objectives, prioritizing targets based on their type and distance. The professor focuses on safes and resources, while soldiers collect supplies, seek money and attack enemies when possible.

To open safes, the agent uses **recursive backtracking** to find a valid grouping of the clue numbers into triplets.

## Build and run

The agent is implemented in AIMaat.cc and depends on the original Money Heist engine and Player.hh provided by the course. These files are not included, so the repository cannot be compiled on its own.

## Credits

I developed AIMaat.cc using the API provided by FIB–UPC. The game engine, rules and supporting files were created and provided by the teaching staff.
