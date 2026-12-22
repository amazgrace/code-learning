#include <iostream>
#include <vector>

using namespace std;

int n;
vector<int> father = vector<int>(1001, 0);

void init() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
    }
}

int find(int u) {
    return u == father[u] ? u : father[u] = find(father[u]);
}

bool isSame(int u, int v) {
    u = find(u);
    v = find(v);
    return u == v;
}

void join(int u, int v) {
    u = find(u);
    v = find(v);
    if (u == v) return;
    father[v] = u;
}

void getRemoveEdge(const vector<vector<int>>& edges) {
    init();
    for (int i = 0; i < n; i++) {
        if (isSame(edges[i][0], edges[i][1])) {
            cout << edges[i][0] << " " << edges[i][1] << endl;
            return;
        } else {
            join(edges[i][0], edges[i][1]);
        }
    }
}

bool isTreeAfterRemoveEdge(const vector<vector<int>>& edges, int deleteEdge) {
    init();
    for (int i = 0; i < n; i++) {
        if (i == deleteEdge) continue;
        if (isSame(edges[i][0], edges[i][1])) {
            return false;
        } else {
            join(edges[i][0], edges[i][1]);
        }
    }
    return true;
}

int main() {
    int s, t;
    vector<vector<int>> edges;
    cin >> n;
    vector<int> inDegree(n + 1, 0);
    for (int i = 0; i < n; i++) {
        cin >> s >> t;
        edges.push_back({s, t});
        inDegree[t]++;
    }

    vector<int> vec; //记录入度为2的边
    for (int i = n - 1; i >= 0; i--) {
        if (inDegree[edges[i][1]] == 2) {
            vec.push_back(i);
        }
    }

    if (vec.size() > 0) {
        if (isTreeAfterRemoveEdge(edges, vec[0])) {
            cout << edges[vec[0]][0] << " " << edges[vec[0]][1] << endl;
        } else {
            cout << edges[vec[1]][0] << " " << edges[vec[1]][1] << endl;
        }
        return 0;
    }

    getRemoveEdge(edges);
}

