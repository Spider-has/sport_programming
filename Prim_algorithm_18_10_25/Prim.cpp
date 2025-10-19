#include <climits>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

struct Edge {
  int weight, to;
  bool operator>(const Edge &other) const { return weight > other.weight; }
};

std::vector<std::pair<int, int>>
prim(int n, const std::vector<std::vector<Edge>> &graph) {
  std::vector<bool> inMST(n, false);
  std::vector<int> minWeight(n, 1000000);
  std::vector<int> parent(n, -1);

  std::priority_queue<Edge, std::vector<Edge>, std::greater<Edge>> priorityQ;
  minWeight[0] = 0;
  priorityQ.push({0, 0});

  std::vector<std::pair<int, int>> MST;

  int total_min_weight = 0;

  while (!priorityQ.empty()) {
    int minU = priorityQ.top().to;
    std::cout << "min u: " << minU << "\n";

    int minW = priorityQ.top().weight;
    priorityQ.pop();

    if (inMST[minU])
      continue;

    inMST[minU] = true;
    total_min_weight += minW;

    if (parent[minU] != -1) {
      MST.push_back({parent[minU], minU});
    }

    for (Edge edge : graph[minU]) {
      int newU = edge.to;
      int newW = edge.weight;
      if (!inMST[newU] && newW < minWeight[newU]) {
        minWeight[newU] = newW;
        parent[newU] = minU;
        priorityQ.push({newW, newU});
      }
    }
  }
  std::cout << "min path = " << total_min_weight << "\n";
  return MST;
}

int main() {
  int k;
  std::cin >> k;
  std::vector<std::vector<Edge>> graph(k);
  for (int i = 0; i < k; i++) {
    std::cout << "edges for vertex " << i << ": \n";
    std::cout << "count edges for vertex " << i << ": \n";
    int count;
    std::cin >> count;
    for (int j = 0; j < count; j++) {
      int to, weight;
      std::cout << "to, from:" << "\n";
      std::cin >> to >> weight;
      if (to < k) {
        graph[i].push_back({weight, to});
        if (i != k)
          graph[to].push_back({weight, i});
      } else
        std::cout << "Input Error";
    }
  }

  std::vector<std::pair<int, int>> MST = prim(k, graph);
  for (std::pair<int, int> vPair : MST) {
    std::cout << "from v: " << vPair.first << " to v: " << vPair.second << "\n";
  }
  return 0;
}
