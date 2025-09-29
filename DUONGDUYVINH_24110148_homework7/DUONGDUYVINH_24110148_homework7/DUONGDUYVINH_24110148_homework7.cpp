#include "Graph.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <limits>
#include <algorithm>

const int INF = 1e9;

void Graph::readFromFile(const std::string& filename) {
    std::ifstream file(filename);
    std::string uName, vName;
    int w;

    while (file >> uName >> vName >> w) {
        int u = getId(uName);
        int v = getId(vName);
        if (adj.size() < nodeCount)
            adj.resize(nodeCount);
        adj[u].push_back({ v, w });
        adj[v].push_back({ u, w }); 
    }
}

void Graph::dijkstra(const std::string& startName) {
    std::cout << "\n Dijkstra from " << startName << ":\n";
    int start = nameToId[startName];
    std::vector<int> d(nodeCount, INF);
    d[start] = 0;
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> pq;
    pq.push({ 0, start });

    while (!pq.empty()) {
        auto du = pq.top().first;
        auto u = pq.top().second;
        pq.pop();
        if (du > d[u]) continue;
        for (auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (d[v] > d[u] + w) {
                d[v] = d[u] + w;
                pq.push({ d[v], v });
            }
        }
    }

    for (int i = 0; i < nodeCount; ++i)
        std::cout << startName << " → " << idToName[i] << " = " << d[i] << "\n";
}

void Graph::bellmanFord(const std::string& startName) {
    std::cout << "\n Bellman-Ford from " << startName << ":\n";
    int start = nameToId[startName];
    std::vector<int> d(nodeCount, INF);
    d[start] = 0;

    for (int i = 0; i < nodeCount - 1; ++i) {
        for (int u = 0; u < nodeCount; ++u) {
            for (auto& edge : adj[u]) {
                int v = edge.first;
                int w = edge.second;
                if (d[u] + w < d[v])
                    d[v] = d[u] + w;
            }
        }
    }

    for (int i = 0; i < nodeCount; ++i)
        std::cout << startName << " → " << idToName[i] << " = " << d[i] << "\n";
}

void Graph::floydWarshall() {
    std::cout << "\n Floyd-Warshall for all pairs:\n";
    dist.assign(nodeCount, std::vector<int>(nodeCount, INF));
    for (int i = 0; i < nodeCount; ++i) dist[i][i] = 0;
    for (int u = 0; u < nodeCount; ++u)
        for (auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            dist[u][v] = w;
        }

    for (int k = 0; k < nodeCount; ++k)
        for (int i = 0; i < nodeCount; ++i)
            for (int j = 0; j < nodeCount; ++j)
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    for (int i = 0; i < nodeCount; ++i)
        for (int j = 0; j < nodeCount; ++j)
            std::cout << idToName[i] << " → " << idToName[j] << " = " << dist[i][j] << "\n";
}

int Graph::getId(const std::string& name) {
    if (nameToId.count(name)) return nameToId[name];
    nameToId[name] = nodeCount++;
    idToName.push_back(name);
    return nameToId[name];
}