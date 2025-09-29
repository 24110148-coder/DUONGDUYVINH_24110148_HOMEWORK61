#include "Graph.h"

int main() {
    Graph g;
    g.readFromFile("graph.txt");
    g.dijkstra("Dyer");
    g.bellmanFord("Dyer");
    g.floydWarshall();
    return 0;
}