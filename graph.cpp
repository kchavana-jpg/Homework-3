// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name: Kasom C  
// CruzID:2102651
//
// Implement every function declared in graph.h. You may add your own helper
// functions, but mark them static. Do not use std::queue, std::deque, or
// std::priority_queue: use your own Queue from queue.h.
#include "graph.h"
#include "queue.h"

// ---------------------------------------------------------------------------
// Part 2: building the graph (Section 4)
// ---------------------------------------------------------------------------

int addActor(Graph& g, const std::string& name) {
    auto it = g.actorId.find(name);
    if (it != g.actorId.end()) return it->second;
    int id = static_cast<int>(g.actorName.size());
    g.actorName.push_back(name);
    g.actorId[name] = id;
    g.adj.push_back({});
    return id;
}

int findActor(const Graph& g, const std::string& name) {
    auto it = g.actorId.find(name);
    return (it == g.actorId.end()) ? -1 : it->second;
}

void addMovie(Graph& g, const std::string& title, const std::vector<int>& cast) {
    int movie = static_cast<int>(g.movieTitle.size());
    g.movieTitle.push_back(title);
    for (size_t i = 0; i < cast.size(); ++i) {
        for (size_t j = i + 1; j < cast.size(); ++j) {
            if (cast[i] != cast[j]) {
                g.adj[cast[i]].push_back({cast[j], movie});
                g.adj[cast[j]].push_back({cast[i], movie});
            }
        }
    }
}



int costars(const Graph& g, int actor) {
    std::unordered_map<int, bool> seen;
    for (const Edge& e : g.adj[actor]) {
        if (e.actor != actor) seen[e.actor] = true;
    }
    return static_cast<int>(seen.size());
}

int common(const Graph& g, int a, int b) {
    std::unordered_map<int, bool> seenA;
    for (const Edge& e : g.adj[a]) {
        if (e.actor != a && e.actor != b) seenA[e.actor] = true;
    }
    int count = 0;
    for (const Edge& e : g.adj[b]) {
        if (e.actor == a || e.actor == b) continue;
        auto it = seenA.find(e.actor);
        if (it != seenA.end() && it->second) {
            it->second = false;
            ++count;
        }
    }
    return count;
}

// ---------------------------------------------------------------------------
// Part 3: shortest paths (Section 5)
// ---------------------------------------------------------------------------

void bfs(const Graph& g, int source, int blocked, int maxDist,
         std::vector<int>& dist, std::vector<Edge>& parent) {
    int n = static_cast<int>(g.actorName.size());
    dist.assign(n, -1);
    parent.assign(n, Edge{-1, -1});
    if (source == blocked) return;

    Queue q;
    dist[source] = 0;
    enqueue(q, source);

    while (!isEmpty(q)) {
        int u = dequeue(q);
        if (maxDist != -1 && dist[u] >= maxDist) continue;
        for (const Edge& e : g.adj[u]) {
            int v = e.actor;
            if (v == blocked || dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            parent[v] = {u, e.movie};
            enqueue(q, v);
        }
    }
}

std::string formatPath(const Graph& g, int source, int target,
                       const std::vector<Edge>& parent) {
    if (source == target) return g.actorName[source];
    return formatPath(g, source, parent[target].actor, parent)
         + " -(" + g.movieTitle[parent[target].movie] + ")- "
         + g.actorName[target];
}




// ---------------------------------------------------------------------------
// Part 4: one BFS, different questions (Section 6)
// ---------------------------------------------------------------------------

int within(const Graph& g, int actor, int k) {
    if (k <= 0) return 0;
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, k, dist, parent);
    int count = 0;
    for (int d : dist) {
        if (d >= 1) ++count;
    }
    return count;
}

int farthest(const Graph& g, int actor) {
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, -1, dist, parent);
    int best = 0;
    for (int d : dist) {
        if (d > best) best = d;
    }
    return best;
}

int avoid(const Graph& g, int a, int b, int blocked) {
    if (blocked == a || blocked == b) return -1;
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, a, blocked, -1, dist, parent);
    return dist[b];
}

// ---------------------------------------------------------------------------
// Part 5: new BFS techniques (Section 7)
// ---------------------------------------------------------------------------

int countShortestPaths(const Graph& g, int a, int b) {
    if (a == b) return 1;
    const int MOD = 1000000007;
    int n = static_cast<int>(g.actorName.size());
    std::vector<int> dist(n, -1);
    std::vector<int> ways(n, 0);
    std::vector<int> lastFrom(n, -1);

    Queue q;
    dist[a] = 0;
    ways[a] = 1;
    enqueue(q, a);

    while (!isEmpty(q)) {
        int u = dequeue(q);
        if (dist[b] != -1 && dist[u] >= dist[b]) continue;
        for (const Edge& e : g.adj[u]) {
            int v = e.actor;
            if (lastFrom[v] == u) continue;
            lastFrom[v] = u;
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                ways[v] = ways[u];
                enqueue(q, v);
            } else if (dist[v] == dist[u] + 1) {
                ways[v] = (ways[v] + ways[u]) % MOD;
            }
        }
    }
    return ways[b];
}

int meet(const Graph& g, int a, int b) {
    if (a == b) return 1;
    std::vector<int> distA, distB;
    std::vector<Edge> parent;
    bfs(g, a, -1, -1, distA, parent);
    int d = distA[b];
    if (d == -1) return 0;
    bfs(g, b, -1, d, distB, parent);
    int count = 0;
    for (size_t v = 0; v < distA.size(); ++v) {
        if (distA[v] != -1 && distB[v] != -1 && distA[v] + distB[v] == d) {
            ++count;
        }
    }
    return count;
}
