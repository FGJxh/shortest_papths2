#include <bits/stdc++.h>
using namespace std;

const int INF = 1e5;
bool found = false;
int cycle_end = 0;
void solve(int n,
           vector<vector<pair<int, int>>>& graph,
           vector<int>& dist,
           queue<pair<int, int>>& pq,
           vector<int>& prev,
           vector<bool>& visited,
           vector<int>& cnt) {
        while (!pq.empty()) {
        int v = pq.front().first;
        visited[v] = false;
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
                prev[next_v] = v;
                if (!visited[next_v]) {
                    visited[next_v] = true;
                    pq.push({next_v , sum_of_weights});
                    cnt[next_v]++;
                    if (cnt[next_v] > n) {
                        cycle_end = next_v;
                        found = true;
                        return;
                    }
                }
            }
        }
    }
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    queue<pair<int , int>> pq;
    vector<vector<pair<int , int>>> graph(n + 1);
    vector<int> dist(n + 1 , INF);
    vector<int> prev(n + 1);
    vector<bool> visited(n + 1 , false);
    vector<int> cnt(n + 1 , 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            if (w != INF) {
                graph[i].push_back({j , w});
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        pq.push({i , 0});
        dist[i] = 0;
    }
    solve(n , graph , dist , pq , prev , visited , cnt);
    if (found) {
        cout << "YES\n";
        int v = cycle_end;
        vector<int> ans;
        for (int i = 0; i < n; i++) {
            v = prev[v];
        }
        int start = v;
        ans.push_back(start);
        v = prev[start];
        while (v != start) {
            ans.push_back(v);
            v = prev[v];
        }
        ans.push_back(start);
        reverse(ans.begin(), ans.end());
        cout << ans.size() << "\n";
        for (int x : ans) {
            cout << x << " ";
        }
    } else {
        cout << "NO";
    }
    return 0;
}