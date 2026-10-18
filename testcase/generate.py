#!/usr/bin/env python3
"""ランダムテストケース生成用のテンプレート。

問題に合わせて main() の N、制約、出力形式を書き換えて使う。
生成方法の例は README.md を参照。
"""

from __future__ import annotations

import argparse
import random
from itertools import combinations

Edge = tuple[int, int]


def random_permutation(
    rng: random.Random,
    n: int,
    *,
    start: int = 1,
) -> list[int]:
    """start, ..., start + n - 1 のランダムな順列を返す。"""
    permutation = list(range(start, start + n))
    rng.shuffle(permutation)
    return permutation


def random_tree(
    rng: random.Random,
    n: int,
    *,
    one_indexed: bool = True,
) -> list[Edge]:
    """自己ループ・多重辺のないランダムな木の辺を返す。"""
    if n < 1:
        raise ValueError("n must be at least 1")

    vertices = list(range(n))
    rng.shuffle(vertices)

    edges: list[Edge] = []
    for i in range(1, n):
        parent = vertices[rng.randrange(i)]
        child = vertices[i]
        edges.append((parent, child))

    rng.shuffle(edges)
    if one_indexed:
        return [(u + 1, v + 1) for u, v in edges]
    return edges


def random_simple_graph(
    rng: random.Random,
    n: int,
    m: int,
    *,
    one_indexed: bool = True,
) -> list[Edge]:
    """n 頂点 m 辺の無向単純グラフを返す。連結性は保証しない。"""
    if n < 1:
        raise ValueError("n must be at least 1")

    max_edges = n * (n - 1) // 2
    if not 0 <= m <= max_edges:
        raise ValueError(f"m must satisfy 0 <= m <= {max_edges}")

    candidates = list(combinations(range(n), 2))
    edges = rng.sample(candidates, m)

    if one_indexed:
        return [(u + 1, v + 1) for u, v in edges]
    return edges


def random_connected_graph(
    rng: random.Random,
    n: int,
    m: int,
    *,
    one_indexed: bool = True,
) -> list[Edge]:
    """n 頂点 m 辺の連結な無向単純グラフを返す。"""
    if n < 1:
        raise ValueError("n must be at least 1")

    min_edges = n - 1
    max_edges = n * (n - 1) // 2
    if not min_edges <= m <= max_edges:
        raise ValueError(
            f"m must satisfy {min_edges} <= m <= {max_edges}"
        )

    tree_edges = random_tree(rng, n, one_indexed=False)
    edge_set = {tuple(sorted(edge)) for edge in tree_edges}

    candidates = [
        edge
        for edge in combinations(range(n), 2)
        if edge not in edge_set
    ]
    extra_edges = rng.sample(candidates, m - min_edges)
    edges = tree_edges + extra_edges
    rng.shuffle(edges)

    if one_indexed:
        return [(u + 1, v + 1) for u, v in edges]
    return edges


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="ランダムテストケースを1個生成する"
    )
    parser.add_argument(
        "--seed",
        type=int,
        default=None,
        help="同じケースを再生成するための乱数 seed",
    )
    return parser.parse_args()


def main() -> None:
    args = parse_args()
    rng = random.Random(args.seed)

    # 出力例:
    # N
    # A_1 A_2 ... A_N
    #
    # 問題の入力形式に合わせて、ここを書き換える。
    n = rng.randint(1, 10)
    a = [rng.randint(-10, 10) for _ in range(n)]

    print(n)
    print(*a)


if __name__ == "__main__":
    main()
