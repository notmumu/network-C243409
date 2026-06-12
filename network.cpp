#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <functional>

using namespace std;

int main() {

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int,int>>> graph(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back(make_pair(v, w));
    }

    int k;
    cin >> k;

    vector<int> dist(n + 1, INT_MAX);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    dist[k] = 0;
    pq.push(make_pair(0, k));

    while (!pq.empty()) {

        int time = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (time > dist[node])
            continue;

        for (int i = 0; i < graph[node].size(); i++) {

            int next = graph[node][i].first;
            int weight = graph[node][i].second;

            if (dist[next] > time + weight) {
                dist[next] = time + weight;
                pq.push(make_pair(dist[next], next));
            }
        }
    }

    int ans = 0;

    for (int i = 1; i <= n; i++) {

        if (dist[i] == INT_MAX) {
            cout << -1;
            return 0;
        }

        if (dist[i] > ans)
            ans = dist[i];
    }

    cout << ans;

    return 0;
}
