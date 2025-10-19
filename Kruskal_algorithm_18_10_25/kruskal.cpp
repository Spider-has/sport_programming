#include <algorithm>
#include <iostream>
#include <vector>
struct Edge {
  int weight, u, v;
  bool operator<(const Edge &edge) const { return weight < edge.weight; }
};

class DSU {
  std::vector<int> parent, rank;

public:
  DSU(int n) {
    parent.resize(n);
    rank.resize(n, 0);
    for (int i = 0; i < n; i++)
      parent[i] = i;
  }

  int find(int x) {
    if (parent[x] != x)
      parent[x] = find(parent[x]);
    return parent[x];
  }

  bool unite(int x, int y) {
    int px = find(x);
    int py = find(y);

    if (px == py)
      return false;

    if (rank[px] > rank[py]) {
      parent[py] = px;
    } else if (rank[px] < rank[py]) {
      parent[px] = py;
    } else {
      parent[py] = px;
      rank[px]++;
    }
    return true;
  }
};

void edges_output(std::vector<Edge> &edges) {
  for (int i = 0; i < edges.size(); i++) {
    std::cout << "Vert1: " << edges[i].u << ", vert2: " << edges[i].v
              << ", weight: " << edges[i].weight << "\n";
  }
}

int main() {
  int n, k;
  std::cin >> n;
  std::cin >> k;
  std::vector<Edge> edges(k);
  for (int i = 0; i < k; i++) {
    int weight, u, v;
    std::cin >> weight >> u >> v;
    edges[i] = {weight, u, v};
  }
  std::sort(edges.begin(), edges.end());

  DSU dsu(n);

  int total_min_weights = 0;
  std::vector<Edge> MST;

  for (const Edge &edge : edges) {
    if (dsu.unite(edge.u, edge.v)) {
      total_min_weights += edge.weight;
      MST.push_back(edge);
      if (MST.size() == n - 1)
        break;
    }
  }
  std::cout << "min_weights: " << total_min_weights << "\n";

  edges_output(MST);
  return 0;
}
