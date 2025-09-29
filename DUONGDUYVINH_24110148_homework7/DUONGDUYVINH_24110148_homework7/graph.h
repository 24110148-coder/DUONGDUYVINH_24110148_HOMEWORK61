#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <map>

class Graph {
public:
    void readFromFile(const std::string& filename);
    void dijkstra(const std::string& startName);
    void bellmanFord(const std::string& startName);
    void floydWarshall();

private:
    int getId(const std::string& name);

    std::map<std::string, int> nameToId;
    std::vector<std::string> idToName;
    std::vector<std::vector<std::pair<int, int>>> adj;
    std::vector<std::vector<int>> dist;
    int nodeCount = 0;
};

#endif