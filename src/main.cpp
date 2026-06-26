#include "Graph.h"
#include "Parser.h"
#include "Algorithms.h"
#include "Benchmark.h"
#include <iostream>
using namespace std;
#define ll long long

int main() {

    Graph g = parseOSM("../data/city.osm");

    cout << "Nodes loaded : " << g.nodes.size() << '\n';
    cout << "Road nodes   : " << g.adj.size() << '\n';

    if (g.nodes.empty()) return 0;

    // testing on random nodes
    auto it1 = g.adj.begin();
    ll src = it1->first;
    it1++;
    ll dst = it1->first;

    auto d = Benchmark::runDijkstra(g, src, dst);
    auto a = Benchmark::runAStar(g, src, dst);

    Benchmark::printComparison(d, a);

    return 0;
}