# EDPC-U Grouping

## 遷移

>`dp[S]`: 集合 $S$ に属するウサギのグループ分けの最高得点

$Score(S)$ を集合 $S$ が $1$ つのグループに属するときの得点とする。

$$
dp[S] = \max_{T \subsetneq S}(dp[T] + Score(S \setminus T))
$$

部分集合の列挙は $O(3^N)$ になるので間に合う。

```cpp
vector<ll> dp(1 << N);
for (int s = 0; s < (1 << N); s++) {
    for (int t = s - 1; t >= 0; t--) {
        t &= s;
        chmax(dp[s], dp[t] + Score[s ^ t]);
    }
}
```