# Competitive Programming Library

競技プログラミング用の C++ ライブラリ集です。用途から探せるように、6 分野に分けています。

## 分野から探す

| 分野 | 主な用途 |
| --- | --- |
| [`algorithm/`](algorithm/) | 二分探索、LIS、Mo's algorithm、組合せ列挙 |
| [`data_structure/`](data_structure/) | 区間・矩形クエリ、累積和、Union-Find、SWAG |
| [`graph/`](graph/) | ダブリング、Functional Graph |
| [`math/`](math/) | 素数、べき乗、形式的べき級数、XOR 基底 |
| [`string/`](string/) | Trie、複数パターン照合、文字列ハッシュ |
| [`tree/`](tree/) | Euler Tour、LCA、HLD、Cartesian Tree |

```text
library/
├── algorithm/       # 汎用アルゴリズム・列挙
├── data_structure/  # データ構造・区間クエリ
├── graph/           # 一般のグラフ
├── math/            # 数学・代数
├── string/          # 文字列
└── tree/            # 木
```

## Algorithm

| ファイル | できること | 主な API・備考 |
| --- | --- | --- |
| [`LIS.cpp`](algorithm/LIS.cpp) | 最長増加部分列を求める | `LIS(A)`。二分探索版とセグメント木版のスニペット |
| [`binary_search.cpp`](algorithm/binary_search.cpp) | 単調な判定関数に対して整数二分探索する | `my_lower_bound(L, R, check)` |
| [`mo_algorithm.cpp`](algorithm/mo_algorithm.cpp) | オフライン区間クエリの処理順を Mo's algorithm で並べる | `Mo::add`, `build`。`solve` 内の追加・削除処理は問題ごとに実装する |
| [`next_combination.cpp`](algorithm/next_combination.cpp) | `N` 個から `K` 個を選ぶ全組合せを列挙する | `next_permutation` を使う実装例 |

## Data Structure

| ファイル | できること | 主な API・備考 |
| --- | --- | --- |
| [`2d_segment_tree.cpp`](data_structure/2d_segment_tree.cpp) | 点更新と半開矩形領域のモノイド積 | `SegmentTree2D::set`, `build`, `update`, `query` |
| [`Wavelet_Matrix.cpp`](data_structure/Wavelet_Matrix.cpp) | 部分配列の k 番目、値の出現数、前後の値を検索する | `kth_smallest`, `kth_largest`, `range_freq`, `prev_value`, `next_value` |
| [`prefix_sum.cpp`](data_structure/prefix_sum.cpp) | 任意次元の累積和を構築し、閉直方体領域の総和を求める | `prefix_sum<T, base, dim>`、`add`, `build`, `prefix`, `range_sum` |
| [`segment_tree.cpp`](data_structure/segment_tree.cpp) | ACL セグメント木用の max・min・sum モノイドを定義する | `MaxMonoid`, `MinMonoid`, `SumMonoid` |
| [`swag.cpp`](data_structure/swag.cpp) | キュー全体の最小値をならし O(1) で管理する | `SWAG::push`, `pop`, `fold`, `size` |
| [`weighted_union_find.cpp`](data_structure/weighted_union_find.cpp) | 頂点間のポテンシャル差を保ちながら集合を併合する | `merge`, `same`, `get_diff`, `groups` |

## Graph

| ファイル | できること | 主な API・備考 |
| --- | --- | --- |
| [`doubling.cpp`](graph/doubling.cpp) | 遷移を最大 `K` 回先まで高速にたどる | `Doubling(next_nodes, max_steps)`, `query(start, steps)` |
| [`functional_graph.cpp`](graph/functional_graph.cpp) | Functional Graph をサイクルまたは終端を根とする逆向きグラフへ分解する | `Functional_Graph::roots`, `G` |

## Math

| ファイル | できること | 主な API・備考 |
| --- | --- | --- |
| [`FPS.cpp`](math/FPS.cpp) | 形式的べき級数の四則演算、微積分、逆数、対数、指数、べき乗を計算する | `FormalPowerSeries<mint>`。ACL の畳み込みと `modint998244353` を使用 |
| [`eratosthenes.cpp`](math/eratosthenes.cpp) | 素数列挙、最小素因数、メビウス関数、素因数分解、約数列挙 | `Eratosthenes` |
| [`noshi_basis.cpp`](math/noshi_basis.cpp) | 複数の 64-bit 整数を一行とした XOR 線形基底を構築する | `Row<K>`, `noshi_basis(input)` |
| [`pow.cpp`](math/pow.cpp) | 整数のべき乗と、上限を超えたら打ち切るべき乗を計算する | `powll`, `safe_pow` |

## String

| ファイル | できること | 主な API・備考 |
| --- | --- | --- |
| [`aho-corasick.cpp`](string/aho-corasick.cpp) | 複数パターンをまとめたオートマトンを構築し、文字ごとに遷移する | `AhoCorasick<char_size, base>`、包含パターンの削減モード付き |
| [`rolling_hash.cpp`](string/rolling_hash.cpp) | 文字列の部分区間ハッシュを O(1) で取得する | `RollingHash::get(l, r)`。2 法・乱択基数 |
| [`trie_tree.cpp`](string/trie_tree.cpp) | 単語の挿入、完全一致検索、接頭辞検索をする | `Trie<char_size, base>`、`insert`, `search`, `start_with` |

## Tree

| ファイル | できること | 主な API・備考 |
| --- | --- | --- |
| [`HLD.cpp`](tree/HLD.cpp) | Heavy-Light Decomposition で頂点を並べ、祖先・LCA を求める | 問題コードへ組み込むためのひな形 |
| [`LCA.cpp`](tree/LCA.cpp) | Euler Tour と Sparse Table から最小共通祖先を求める | `LCA(v_tour, depth_tour, v_in)`, `query(u, v)` |
| [`cartesian_tree.cpp`](tree/cartesian_tree.cpp) | 配列から最小 Cartesian Tree と各部分木の対応区間を構築する | `CartesianTree`, `CartesianTreeIntervals` |
| [`euler_tour.cpp`](tree/euler_tour.cpp) | 頂点または辺に注目した Euler Tour の列を作る | 問題コードへ組み込むためのひな形 |

## 利用時の注意

- 各 `.cpp` は、共通ヘッダーとして完成したものだけでなく、問題コードへ貼り付けて調整するひな形も含みます。
- `FPS.cpp`、`LIS.cpp`、`segment_tree.cpp` は [AtCoder Library](https://github.com/atcoder/ac-library) に依存します。
- `ranges`、`views`、`popcount`、テンプレートの `requires` などを使う実装があるため、まとめて使う場合は C++20 を推奨します。
- `LIS.cpp` には用途の異なる同名実装、`euler_tour.cpp` には頂点版の重複スニペットがあります。必要な方を選んで貼り付けてください。
