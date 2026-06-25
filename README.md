# Road Network Pathfinder

I wanted to understand how navigation apps actually work — not use a library, but build the pathfinding from scratch on real map data.

## Dataset
Mumbai road network parsed directly from OpenStreetMap XML — 92,745 nodes, 23,271 edges. Every edge weight is a real GPS distance in km computed using the Haversine formula.

## How it works
You give it two GPS coordinates. It snaps them to the nearest road intersections, runs the algorithm, exports the path, and you open `map.html` to see it on a real map.

## Algorithms Benchmark
Comparing algorithms over 5 sample queries in South Mumbai:

| Query | Source ➔ Destination | Alg | Distance | Nodes Visited | Time | Use Case |
|---|---|---|---|---|---|---|
| **Q1** | Gateway ➔ CSMT | Dijkstra <br> A* <br> BFS | 2.28 km <br> 2.28 km <br> 3.20 km | 4,045 <br> 649 <br> 4,697 | 40.95ms <br> 25.37ms <br> 2.24ms | Shortest km <br> Shortest km (fast) <br> Fewest segments |
| **Q2** | Gateway ➔ Colaba Woods | Dijkstra <br> A* <br> BFS | 2.31 km <br> 2.31 km <br> 2.75 km | 4,130 <br> 694 <br> 3,015 | 35.10ms <br> 25.57ms <br> 1.45ms | Shortest km <br> Shortest km (fast) <br> Fewest segments |
| **Q3** | Marine Drive ➔ Gateway | Dijkstra <br> A* <br> BFS | 3.21 km <br> 3.21 km <br> 4.00 km | 12,077 <br> 1,285 <br> 13,348 | 32.59ms <br> 30.11ms <br> 6.36ms | Shortest km <br> Shortest km (fast) <br> Fewest segments |
| **Q4** | Churchgate ➔ CSMT | Dijkstra <br> A* <br> BFS | 1.33 km <br> 1.33 km <br> 1.51 km | 2,671 <br> 258 <br> 2,533 | 28.54ms <br> 27.71ms <br> 2.08ms | Shortest km <br> Shortest km (fast) <br> Fewest segments |
| **Q5** | Colaba Point ➔ CSMT | Dijkstra <br> A* <br> BFS | 4.55 km <br> 4.55 km <br> 4.97 km | 5,061 <br> 1,579 <br> 4,718 | 34.44ms <br> 27.73ms <br> 3.11ms | Shortest km <br> Shortest km (fast) <br> Fewest segments |

On average, **A* visited 69% to 90% fewer nodes than Dijkstra**!
The heuristic is the Haversine distance to the destination — which is admissible because road distance is always ≥ straight-line distance, ensuring A* is still guaranteed to find the optimal path.

## Architecture
```
OSM XML ➔ Parser ➔ Adjacency List Graph
        ➔ Dijkstra / A* / BFS
        ➔ JSON export ➔ Leaflet map
```

## What I learned
- **Dijkstra and A* are nearly identical in code**: The difference is just one line — the heuristic. But that one line cuts nodes visited by up to 90% because the algorithm now searches toward the destination instead of in all directions.
- **Haversine is real GPS distance — not Euclidean**: Using Euclidean on lat/lon gives wrong distances near the poles and doesn't account for Earth's curvature. Haversine uses spherical trigonometry to compute true distances.

## How to run
1. Compile the code:
   ```bash
   g++ -O3 -std=c++17 src/main.cpp -o pathfinder
   ```
2. Run the executable:
   ```bash
   ./pathfinder
   ```
3. Enter coordinates when prompted:
   - Source Lat: `18.9218`
   - Source Lon: `72.8347`
   - Dest Lat: `18.9400`
   - Dest Lon: `72.8350`
4. Start a local server (to avoid browser CORS blocks on opening local JSON files):
   ```bash
   python -m http.server
   ```
   Then open `http://localhost:8000/map.html` in your web browser.

## What's next
- **KD-tree** for $O(\log n)$ nearest node lookup instead of $O(n)$ linear scan.
- **Bidirectional Dijkstra** — run from both ends, meet in the middle, roughly 2x faster.
- **Contraction hierarchies** — what Google Maps actually uses on continental-scale graphs to preprocess shortcut edges and speed up queries to microseconds.
