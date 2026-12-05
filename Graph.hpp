#pragma once

#include <vector>
#include <algorithm>
#include <stdexcept>

class Graph {
private:
    struct Pair {
        int weight;
        int to;

        Pair(int w, int v) : weight(w), to(v) {}
    };

    int numVertices;
    bool directed;
    std::vector<std::vector<Pair>> adjList;

    static int checkVertices(int vertices) {
        if (vertices <= 0) {
            throw std::invalid_argument("Vertex count must be positive");
        }
        return vertices;
    }

    void validateVertex(int v) const {
        if (v < 0 || v >= numVertices) {
            throw std::out_of_range("Vertex index out of range");
        }
    }

    bool removeDirectedEdge(int u, int v) {
        auto& list = adjList[u];
        auto it = std::find_if(list.begin(), list.end(), [v](const Pair& p) {
            return p.to == v;
            });
        if (it == list.end()) {
            return false;
        }
        list.erase(it);
        return true;
    }

public:
    explicit Graph(int vertices)
        : numVertices(checkVertices(vertices)), directed(false), adjList(numVertices) {
    }

    Graph(int vertices, bool directed)
        : numVertices(checkVertices(vertices)), directed(directed), adjList(numVertices) {
    }

    ~Graph() = default;

    Graph(const Graph& other)
        : numVertices(other.numVertices),
        directed(other.directed),
        adjList(other.adjList) {
    }

    Graph& operator=(const Graph& other) {
        if (this != &other) {
            numVertices = other.numVertices;
            directed = other.directed;
            adjList = other.adjList;
        }
        return *this;
    }

    void addEdge(int u, int v, int weight = 1) {
        validateVertex(u);
        validateVertex(v);

        adjList[u].emplace_back(weight, v);
        if (!directed && u != v) {
            adjList[v].emplace_back(weight, u);
        }
    }

    bool hasEdge(int u, int v) const {
        validateVertex(u);
        validateVertex(v);

        for (const auto& edge : adjList[u]) {
            if (edge.to == v) {
                return true;
            }
        }
        return false;
    }

    bool getWeight(int u, int v, int& outWeight) const {
        validateVertex(u);
        validateVertex(v);

        for (const auto& edge : adjList[u]) {
            if (edge.to == v) {
                outWeight = edge.weight;
                return true;
            }
        }
        return false;
    }

    const std::vector<Pair>& neighbors(int u) const {
        validateVertex(u);
        return adjList[u];
    }

    bool removeEdge(int u, int v) {
        validateVertex(u);
        validateVertex(v);

        bool removedFromU = removeDirectedEdge(u, v);
        if (!directed && u != v) {
            bool removedFromV = removeDirectedEdge(v, u);
            return removedFromU || removedFromV;
        }
        return removedFromU;
    }

    int vertexCount() const noexcept {
        return numVertices;
    }

    bool isDirected() const noexcept {
        return directed;
    }
};