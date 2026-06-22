# SocialNet: Graph-Based Social Network Simulator

## Overview

SocialNet is a command-line social networking platform developed in C++. The project models users and friendships as a graph and provides features commonly found in social media systems, including friend recommendations, degrees of separation analysis, and post management.

The application combines graph algorithms, self-balancing AVL trees, and STL data structures to efficiently manage users, relationships, and posts.

## Features

* Create and manage user profiles
* Add friendships between users
* Store and display user posts
* Friend recommendation system based on mutual connections
* Degrees of separation calculation between users
* Chronological post management using AVL Trees
* Command-line interface for interaction

## Data Structures and Algorithms

### Graph Representation

* Users are represented as nodes
* Friendships are represented as edges
* Implemented using `unordered_map` and `unordered_set`

### Breadth First Search (BFS)

* Calculates degrees of separation between users
* Finds the shortest connection path length in the social network

### AVL Trees

* Self-balancing binary search tree used for post storage
* Supports efficient insertion and retrieval of posts
* Includes left and right rotations for balancing

### Recommendation System

* Suggests friends based on the number of mutual connections
* Sorts recommendations by relevance

## Technologies Used

* C++
* STL Containers

  * unordered_map
  * unordered_set
  * vector
  * queue
* AVL Trees
* Graph Algorithms
* Breadth First Search (BFS)

## Example Commands

ADD USER Alice

ADD USER Bob

ADD USER Charlie

ADD FRIEND Alice Bob

ADD FRIEND Bob Charlie

ADD POST Alice "Hello World"

LIST FRIENDS Alice

SUGGEST FRIENDS Alice 5

DEGREESOFSEPARATION Alice Charlie

OUTPUT POSTS Alice 5

## Compilation

Compile using g++:

g++ -std=c++17 -O2 -Wall social.cpp -o SocialNet

## Running

After compilation:

./SocialNet

## Learning Outcomes

This project strengthened understanding of:

* Graph data structures
* Breadth First Search (BFS)
* AVL Trees and tree rotations
* Hash-based containers
* Object-oriented design
* Command-line application development
* Recommendation system design
