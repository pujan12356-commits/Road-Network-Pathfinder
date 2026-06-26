#include "Graph.h"
#include "Parser.h"
#include "Algorithms.h"
#include <iostream>

using namespace std;

int main() {

    Graph g = parseOSM("data/city.osm");

    long long src = nearestNode(g, 18.9182, 72.8318);
    long long dst = nearestNode(g, 18.9190, 72.8330);

    cout << "Source : " << src << endl;
    cout << "Destination : " << dst << endl;

    auto d = dijkstra(g, src, dst);

    cout << "\nDijkstra\n";
    cout << "Distance : " << d.first << endl;
    cout << "Nodes in path : " << d.second.size() << endl;

    auto a = astar(g, src, dst);

    cout << "\nA*\n";
    cout << "Distance : " << a.first << endl;
    cout << "Nodes in path : " << a.second.size() << endl;

    auto b = bfs(g, src, dst);

    cout << "\nBFS\n";
    cout << "Nodes in path : " << b.size() << endl;

    return 0;
}