#include "Graph.h"
#include "Parser.h"
#include <iostream>

using namespace std;

int main() {

    Graph g = parseOSM("data/city.osm");

    cout << "Nodes loaded : " << g.nodes.size() << endl;
    cout << "Road nodes   : " << g.adj.size() << endl;

    return 0;
}