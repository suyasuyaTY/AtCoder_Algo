#include <algorithm>
#include <cassert>
#include <cmath>
#include <ranges>
#include <vector>

class Mo {
 private:
  int N, Q, block_size;

  std::vector<std::pair<int, int>> query;
  std::vector<int> idxs;

  bool qcomp(int a, int b) const {
    int ab = query[a].first / block_size;
    int bb = query[b].first / block_size;

    if (ab != bb) return ab < bb;

    // 典型テク：ブロックが偶数なら r 昇順、奇数なら r 降順
    if (ab % 2 == 0)
      return query[a].second < query[b].second;
    else
      return query[a].second > query[b].second;
  }

 public:
  Mo(int n) : N(n) {}

  // [l, r) として入れる
  void add(int l, int r) {
    query.emplace_back(l, r);
  }

  void build() {
    Q = ssize(query);
    assert(Q > 0);

    block_size = N / std::min(N, static_cast<int>(sqrt(Q)));
    idxs.resize(Q);

    std::ranges::iota(idxs, 0);

    std::ranges::sort(idxs, [this](int a, int b) { return qcomp(a, b); });
  }

  // ここを実装
  std::vector<int> solve(const std::vector<int> &A) {
  }
};