#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
void solve(int n , vector<vector<pair<int , int>>> &graph, vector<int> &dist , queue<pair<int , int>> &pq) {
    while (!pq.empty()) {
        int v = pq.front().first;
        int weight = pq.front().second;
        pq.pop();
        if (weight > dist[v]) {
            continue;
        }
        for (auto &x : graph[v]) {
            int next_v = x.first;
            int next_weight = x.second;
            int sum_of_weights = weight + next_weight;
            if (sum_of_weights < dist[next_v]) {
                dist[next_v] = sum_of_weights;
                pq.push({next_v , sum_of_weights});
            }
        }
    }
    for (int d = 1; d < n + 1; d++) {
        if (dist[d] == INF) {
            cout << 30000 << " ";
        } else {
            cout << dist[d] << " ";
        }
    }
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n , m;
    cin >> n >> m;
    int start = 1;
    queue<pair<int , int>> pq;
    vector<vector<pair<int , int>>> graph(n + 1);
    vector<int> dist(n + 1 , INF);
    pq.push({start , 0});
    dist[start] = 0;
    for (int i = 1; i <= m; i++) {
        int from , to , cost;
        cin >> from >> to >> cost;
        graph[from].push_back({to , cost});
    }
    solve(n , graph , dist , pq);
    return 0;
}