#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

const int MAXN = 100005;

vector<int> adj[MAXN];
int dfn[MAXN], low[MAXN], timer;
int color[MAXN];
bool good[MAXN];

struct Edge {
    int u, v;
};

stack<Edge> st;

int bcc_nodes[600005];

void dfs(int u, int p) {
    dfn[u] = low[u] = ++timer;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (!dfn[v]) {
            color[v] = 1 - color[u];
            st.push({u, v});
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                bool is_bipartite = true;
                int bcc_cnt = 0;
                while (true) {
                    Edge edge = st.top();
                    st.pop();
                    int x = edge.u, y = edge.v;
                    if (color[x] == color[y]) {
                        is_bipartite = false;
                    }
                    bcc_nodes[bcc_cnt++] = x;
                    bcc_nodes[bcc_cnt++] = y;
                    if (x == u && y == v) break;
                }
                if (!is_bipartite) {
                    for (int i = 0; i < bcc_cnt; ++i) {
                        good[bcc_nodes[i]] = true;
                    }
                }
            }
        } else if (dfn[v] < dfn[u]) {
            st.push({u, v});
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        if (u == v) continue;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) {
            color[i] = 0;
            dfs(i, -1);
        }
    }

    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (!good[i]) {
            ans++;
        }
    }

    cout << ans << "\n";

    return 0;
}
