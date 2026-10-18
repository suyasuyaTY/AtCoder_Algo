# ランダムテストケース生成マニュアル

[`generate.py`](generate.py) は、`main.cpp` と `naive.cpp` をランダムテストで比較するための入力生成テンプレートです。

## 基本的な使い方

1. `generate.py` の `main()` を問題の入力形式に合わせて書き換える
2. リポジトリ直下で `./test.sh` を実行する
3. 停止するときは `Ctrl+C` を押す

`test.sh` は次の処理を繰り返します。

```text
generate.py ──入力──> main
             └入力──> naive
                         │
                  2つの出力を diff
```

不一致が見つかったときは、次のファイルが残ります。

| ファイル | 内容 |
| --- | --- |
| `input.txt` | 不一致を起こした入力 |
| `main.txt` | `main.cpp` の出力 |
| `naive.txt` | `naive.cpp` の出力 |

まずは愚直解が十分速く動く、小さな制約で生成してください。

## 基本の乱数

`main()` 内の `rng` を使います。

```python
n = rng.randint(1, 10)                 # 1以上10以下
x = rng.randrange(n)                   # 0以上n未満
a = [rng.randint(-10, 10) for _ in range(n)]
choice = rng.choice(a)                  # 要素を1つ選ぶ
sample = rng.sample(range(1, 21), 5)    # 重複なしで5個選ぶ
rng.shuffle(a)                          # リストをランダムに並べ替える
```

同じケースを再生成したい場合は seed を指定できます。

```bash
python3 testcase/generate.py --seed 123
```

## 順列

`1, 2, ..., N` のランダムな順列を出力します。

```python
n = rng.randint(1, 10)
p = random_permutation(rng, n)

print(n)
print(*p)
```

`0, 1, ..., N-1` にしたい場合は `start=0` を指定します。

```python
p = random_permutation(rng, n, start=0)
```

## 木

自己ループと多重辺のない `N` 頂点 `N-1` 辺の木を生成します。返される頂点番号は標準で 1-indexed です。

```python
n = rng.randint(1, 10)
edges = random_tree(rng, n)

print(n)
for u, v in edges:
    print(u, v)
```

辺に重みを付ける場合は、出力時に生成します。

```python
for u, v in edges:
    w = rng.randint(1, 20)
    print(u, v, w)
```

根付き木として親配列を直接生成したい場合は、次の形も使えます。

```python
n = rng.randint(1, 10)
parent = [rng.randrange(v) for v in range(1, n)]

print(n)
print(*(p + 1 for p in parent))  # 頂点2以降の親を1-indexedで出力
```

## 無向単純グラフ

自己ループと多重辺のないグラフを生成します。連結とは限りません。

```python
n = rng.randint(1, 10)
max_edges = n * (n - 1) // 2
m = rng.randint(0, max_edges)
edges = random_simple_graph(rng, n, m)

print(n, m)
for u, v in edges:
    print(u, v)
```

`random_simple_graph` は候補となる全辺を列挙するため、非常に大きな `N` ではなく、愚直解を試せる小さな `N` に使う想定です。

## 連結な無向単純グラフ

最初に全頂点を結ぶ木を作り、残りの辺を追加します。

```python
n = rng.randint(1, 10)
min_edges = n - 1
max_edges = n * (n - 1) // 2
m = rng.randint(min_edges, max_edges)
edges = random_connected_graph(rng, n, m)

print(n, m)
for u, v in edges:
    print(u, v)
```

`N = 1` の場合は `M = 0` となり、辺は出力されません。

## 0-indexed のグラフ

木・単純グラフの生成関数は `one_indexed=False` を指定すると、頂点番号を `0` 以上 `N-1` 以下にできます。

```python
edges = random_tree(rng, n, one_indexed=False)
edges = random_simple_graph(rng, n, m, one_indexed=False)
edges = random_connected_graph(rng, n, m, one_indexed=False)
```

## 区間クエリ

半開区間 `[L, R)` を生成する例です。

```python
n = rng.randint(1, 10)
q = rng.randint(1, 20)

print(n, q)
for _ in range(q):
    l = rng.randrange(n)
    r = rng.randint(l + 1, n)
    print(l, r)
```

1-indexed の閉区間 `[L, R]` を出力するなら、最後を `print(l + 1, r)` にします。

## 境界ケースも混ぜる

完全な乱数だけでは、最小値や最大値がなかなか出ないことがあります。一定確率で境界値を選ぶとバグを見つけやすくなります。

```python
n = rng.choice([1, 2, 10, rng.randint(1, 10)])

if rng.random() < 0.3:
    a = [0] * n                         # 全要素が同じ
else:
    a = [rng.randint(-10, 10) for _ in range(n)]
```

特に次のケースを意識して混ぜます。

- `N = 1` などの最小ケース
- 値がすべて同じ、昇順、降順
- `M = 0`、木、完全グラフ
- 負数、`0`、制約上限の値
- クエリ区間の長さが `1` または全体
