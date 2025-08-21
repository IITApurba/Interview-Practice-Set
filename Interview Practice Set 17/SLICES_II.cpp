#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

int getMinTime(int tree_nodes,
               vector<int> tree_from,
               vector<int> tree_to,
               int start_node,
               int end_node,
               vector<int> task_nodes)
{
    int k = task_nodes.size();
    // 1) Build adjacency
    vector<vector<int>> adj(tree_nodes + 1);
    for (int i = 0; i < tree_nodes - 1; i++)
    {
        int u = tree_from[i], v = tree_to[i];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // 2) Gather relevant nodes: start, tasks..., end
    vector<int> nodes;
    nodes.push_back(start_node);
    for (int x : task_nodes)
        nodes.push_back(x);
    nodes.push_back(end_node);
    int m = nodes.size(); // = k + 2

    // 3) Compute pairwise distances via BFS
    const int INF = 1e9;
    vector<vector<int>> dist(m, vector<int>(m, INF));

    auto bfs = [&](int i)
    {
        vector<int> d(tree_nodes + 1, -1);
        queue<int> q;
        d[nodes[i]] = 0;
        q.push(nodes[i]);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int v : adj[u])
            {
                if (d[v] == -1)
                {
                    d[v] = d[u] + 1;
                    q.push(v);
                }
            }
        }
        for (int j = 0; j < m; j++)
        {
            dist[i][j] = d[nodes[j]];
        }
    };

    for (int i = 0; i < m; i++)
    {
        bfs(i);
    }

    // 4) DP over subsets of tasks
    if (k == 0)
    {
        // no tasks → just go start→end
        return dist[0][1];
    }

    int ALL = 1 << k;
    // dp[mask][last], mask over k tasks, last ∈ [0..k-1]
    vector<vector<int>> dp(ALL, vector<int>(k, INF));

    // Base: visit exactly one task i from start
    for (int i = 0; i < k; i++)
    {
        dp[1 << i][i] = dist[0][i + 1];
    }

    for (int mask = 0; mask < ALL; mask++)
    {
        for (int last = 0; last < k; last++)
        {
            if (!(mask & (1 << last)))
                continue;
            int cur = dp[mask][last];
            if (cur >= INF)
                continue;
            // try to go to nxt
            for (int nxt = 0; nxt < k; nxt++)
            {
                if (mask & (1 << nxt))
                    continue;
                int nm = mask | (1 << nxt);
                dp[nm][nxt] = min(
                    dp[nm][nxt],
                    cur + dist[last + 1][nxt + 1]);
            }
        }
    }

    // 5) Finish at end_node
    int full = ALL - 1;
    int answer = INF;
    for (int last = 0; last < k; last++)
    {
        answer = min(
            answer,
            dp[full][last] + dist[last + 1][m - 1]);
    }
    return answer;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tree_nodes;
    cin >> tree_nodes;

    vector<int> tree_from(tree_nodes - 1), tree_to(tree_nodes - 1);
    for (int i = 0; i < tree_nodes - 1; i++)
    {
        cin >> tree_from[i] >> tree_to[i];
    }

    int start_node, end_node;
    cin >> start_node >> end_node;

    int num_tasks;
    cin >> num_tasks;
    vector<int> task_nodes(num_tasks);
    for (int i = 0; i < num_tasks; i++)
    {
        cin >> task_nodes[i];
    }

    cout << getMinTime(
                tree_nodes,
                tree_from,
                tree_to,
                start_node,
                end_node,
                task_nodes)
         << "\n";

    return 0;
}
