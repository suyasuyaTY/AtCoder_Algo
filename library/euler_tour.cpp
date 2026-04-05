#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

struct EulerTour {
  int n, m, root;
  vector<vector<int>> g;

  // 1) 頂点を並べたEuler Tour
  vector<int> v_in, v_out, v_tour;

  // 2) 辺を並べたEuler Tour
  //    + (v+1): enter v
  //    - (v+1): exit v
  //    enter[v], exit_[v] = 位置
  vector<int> e_in, e_out, e_tour;

  EulerTour(int n = 0, int r = 0, vector<vector<int>> g) : n(n), root(r), g(g) {
    m = n - 1;
    build();
  }

 private:
  void build() {
    v_in.assign(n, -1);
    v_out.assign(n, -1);
    v_tour.clear();
    v_tour.reserve(max(1, 2 * n - 1));

    e_in.assign(n, -1);
    e_out.assign(n, -1);
    e_tour.clear();
    e_tour.reserve(2 * n);

    dfs(root, -1);
  }

  void dfs(int v, int p) {
    // 頂点版: enter
    v_in[v] = (int)v_tour.size();
    v_tour.push_back(v);

    // 辺版: enter
    e_in[v] = (int)e_tour.size();
    e_tour.push_back(v + 1);

    for (const int nv : g[v]) {
      if (nv == p) continue;
      dfs(nv, v);

      // 子から戻った後、頂点版では親 v をもう一度置く
      v_tour.push_back(v);
    }

    // 頂点版: last occurrence
    v_out[v] = (int)v_tour.size() - 1;

    // 辺版: exit
    e_out[v] = (int)e_tour.size();
    e_tour.push_back(-(v + 1));
  }
};

// 使い方
// 1. 頂点重み
//    ・e_in[v] = W[v]
//    ・
// 2.