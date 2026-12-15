# Codebook Note — National Taiwan University boss_ez

- 編號對應 codebook PDF 的章節編號
- 「本地對拍」指 repo 裡的 `stress/<分類>/<模版>.cpp`：直接 include 目前的模版，和暴力解或其他實作比對；`stress/run.sh` 全部跑一次（預設開 ASan / UBSan，`FAST=1` 關掉）。原有測試曾做過 mutation test（故意改壞模版，確認測試會失敗）。
- 「Library Checker」指 `verify/` 用本地架的 Library Checker 測資跑（`verify/run.sh`），共 79 個驗證程式；附連結的是另外在 judge.yosupo.jp 上交過的
- 其他 OJ 的題目放在 `verify/external/`：`check.py` 和暴力解對拍，`bundle.sh` 把 include 展開成單一檔案方便上傳
- 2026-12-11 原有 77 個 Library Checker 驗證程式全部 AC；2026-12-15 重跑本次更新涉及的 11 個（含 2 個新增），278 筆測資全部 AC。
- 本次模板參考：[Astra 的算法竞赛模板合集](https://qoj.ac/blog/milmon/blog/9836)、[baluteshih 的 Weighted Blossom](https://gist.github.com/baluteshih/f6b16294dd3fa44a2eadbbab505e27cf)。

## 1. Basic

### 1-1. Shell Script

- 簡略概要：計算程式碼 hash（去空白後 md5），用來檢查抄寫有沒有抄錯；`setarch -R` 關掉 ASLR 跑程式，避免 ASan 隨機出現 DEADLYSIGNAL
- 測試狀態：沒什麼好測的

### 1-2. Increase Stack Size

- 簡略概要：開一個 512MB stack 的 thread 跑 `solve()`，避免深遞迴爆 stack
- 測試狀態：手動測過（30 萬層遞迴，-O0）

### 1-3. Pragma

- 簡略概要：GCC 最佳化與 target pragma
- 測試狀態：沒什麼好測的
- 備註：`#pragma target` 前記得先 `#include <bits/allocator.h>`

### 1-4. Divide

- 簡略概要：負數也正確的 floor / ceil 整數除法
- 測試狀態：本地對拍

## 2. Data Structure

### 2-1. Leftist Tree

- 簡略概要：可合併 max heap，可選持久化（K Shortest Walk 會用到）
- 測試狀態：本地對拍；Library Checker `k_shortest_walk`（透過 4-8）

### 2-2. Link Cut Tree

- 簡略概要：LCT，支援路徑 fold、子樹和（virtual subtree）、link / cut / 換根 / LCA
- 測試狀態：本地對拍；Library Checker `dynamic_tree_vertex_add_path_sum`、`dynamic_tree_vertex_add_subtree_sum`；`path_fold` : https://judge.yosupo.jp/submission/421922

### 2-3. Static Top Tree

- 簡略概要：Static top tree，用來做樹上動態 DP（介面照 ABC351G 題解的 add_vertex / compress / rake / add_edge）
- 測試狀態：本地對拍；Library Checker `point_set_tree_path_composite_sum_fixed_root`（動態定根 DP，`all()`）、`point_set_tree_path_composite_sum`（動態換根 DP，`query(r)`）、`tree_path_composite_sum`（全方位木 DP）
- 備註：邊上有資訊時把邊細分成點（edge e -> vertex n + e），寫法見 `verify/point_set_tree_path_composite_sum.test.cpp`

### 2-4. AM Tree

- 簡略概要：只加邊的動態最小生成森林，支援插入邊（回傳被換掉的邊權）與路徑最大值查詢
- 測試狀態：本地對拍；Library Checker `incremental_minimum_spanning_forest`；https://judge.yosupo.jp/submission/421926

### 2-5. Treap

- 簡略概要：Treap（insert / erase / kth / split）；可改成持久化或做複製貼上，但要讓 merge 依 size 隨機選根
- 測試狀態：本地對拍；Library Checker `associative_array`、`ordered_set`、`range_reverse_range_sum`
- 備註：range reverse 是把 lazy tag placeholder 和 `// operate` 填上 rev / sum，寫法見 `verify/range_reverse_range_sum.test.cpp`

### 2-6. Fast Set

- 簡略概要：64 元 bitset 樹，$O(\log_{64} n)$ 的 insert / erase / next / prev
- 測試狀態：本地對拍；Library Checker `predecessor_problem`；https://judge.yosupo.jp/submission/422278

### 2-7. Static RMQ

- 簡略概要：`RMQ q(a)`，`q.query(l, r)` 回傳非空半開區間 `[l,r)` 的最小值，不是下標。32 位元單調棧搭配每 16 個元素一塊的 sparse table，查詢 $O(1)$。
- 測試狀態：本地對拍（含 suffix LCP）；Library Checker `staticrmq`

### 2-8. Permutation Tree

- 簡略概要：非空排列 `[0,n)` 的析合樹。`auto [root, t] = permutation_tree(a)`，節點區間 `[l,r)`，`ch` 依位置排序；`d` 為 1 / -1 表示遞增 / 遞減，0 表示 prime 或葉子。根不一定是最後建立的節點。
- 測試狀態：窮舉 $n \le 8$；Library Checker `common_interval_decomposition_tree`

## 3. Flow / Matching

### 3-1. Dinic

- 簡略概要：最大流
- 測試狀態：本地對拍；Library Checker `bipartitematching`（最慢 3.79s / 5s）

### 3-2. Min Cost Max Flow

- 簡略概要：最小費用最大流（不能有負環）
- 測試狀態：本地對拍；Library Checker `assignment`（最慢 4.60s / 5s）
- 備註：稠密圖換成 $O(n^2)$ Dijkstra

### 3-3. Kuhn Munkres

- 簡略概要：二分圖最大權匹配，$O(n^2m)$
- 測試狀態：本地對拍；Library Checker `assignment`

### 3-4. Hopcroft Karp

- 簡略概要：二分圖最大匹配，$O(m \sqrt n)$
- 測試狀態：本地對拍；Library Checker `bipartitematching`；https://judge.yosupo.jp/submission/423037

### 3-5. SW Min Cut

- 簡略概要：Stoer–Wagner 全域最小割，$O(n^3)$
- 測試狀態：本地對拍（Library Checker 沒有對應題）

### 3-6. Gomory Hu Tree

- 簡略概要：Gomory–Hu tree，任兩點最小割 = 樹上路徑最小邊
- 測試狀態：本地對拍（Library Checker 沒有對應題）

### 3-7. Blossom

- 簡略概要：一般圖最大匹配，greedy 預配後用 DSU 縮花。0-based，`solve()` 回傳配對數，`match[u] == -1` 表示未匹配。
- 測試狀態：本地對拍；Library Checker `general_matching`

### 3-8. Min Cost Circulation

- 簡略概要：最小費用循環流
- 測試狀態：本地對拍；Library Checker `min_cost_b_flow`（下界轉供需、T -> S 負大成本邊；對偶解用殘量圖 Bellman-Ford）

### 3-9. Weighted Blossom

- 簡略概要：一般圖最大權匹配（不需完美匹配），正整數邊權，重邊取最大。`solve()` 回傳 `{總權重, 配對數}`。
- 備註：`WeightGraph<i64>` 的 `add_edge` 和 `match` 已從 1-based 改為 0-based，未匹配從 0 改為 -1。兩份 Blossom 都用 `u < match[u]` 列舉配對。
- 測試狀態：本地對拍；Library Checker `general_weighted_matching`

### 3-10. Flow Model

- 簡略概要：常見建圖模型筆記（上下界流、循環流、最小割模型等）
- 測試狀態：筆記，不需要測

## 4. Graph

### 4-1. Centroid Decomposition

- 簡略概要：重心剖分，建 centroid tree 並記錄到各層重心的距離
- 測試狀態：本地對拍；Library Checker `frequency_table_of_tree_distance`（搭配 7-2 任意模數卷積直接拿精確值）

### 4-2. Edge BCC

- 簡略概要：邊雙連通分量、橋
- 測試狀態：本地對拍；Library Checker `two_edge_connected_components`

### 4-3. Vertex BCC / Round Square Tree

- 簡略概要：一次 DFS 建圓方樹，`pa2` 是圓方樹父親，不再存 `dep2`。`bcc_id(u,v)` 僅用於非自環的原圖邊。孤立點沒有方點，也不是割點。
- 測試狀態：本地對拍；Library Checker `biconnected_components`

### 4-4. SCC

- 簡略概要：Tarjan 強連通分量
- 測試狀態：本地對拍；Library Checker `scc`

### 4-5. 2SAT

- 簡略概要：2-SAT（需要 SCC）
- 測試狀態：本地對拍

### 4-6. Virtual Tree

- 簡略概要：虛樹
- 測試狀態：本地對拍

### 4-7. Directed MST

- 簡略概要：最小樹形圖，回傳選到的邊，$O(m (\log m)^2)$
- 測試狀態：本地對拍；Library Checker `directedmst`；https://judge.yosupo.jp/submission/422165
- 備註：binary heap 很快

### 4-8. K Shortest Walk

- 簡略概要：Eppstein 演算法，s→t 前 k 短 walk 長度，$O((m + k) \log)$
- 測試狀態：本地對拍；Library Checker `k_shortest_walk`

### 4-9. Dominator Tree

- 簡略概要：支配樹
- 測試狀態：本地對拍；Library Checker `dominatortree`

### 4-10. Bipartite Edge Coloring

- 簡略概要：二分圖邊著色，用 $\Delta$ 種顏色（可有重邊）
- 測試狀態：本地對拍；Library Checker `bipartite_edge_coloring`

### 4-11. Edge Coloring

- 簡略概要：Vizing 定理，一般簡單圖用 $\Delta+1$ 種顏色邊著色，$O(nm)$
- 測試狀態：本地對拍

### 4-12. Maximum Clique

- 簡略概要：最大團（MaxCliqueDyn，bitset）
- 測試狀態：本地對拍；Library Checker `maximum_independent_set`


### 4-x. Planarity Test（未收進 PDF，`codebook/Graph/Planar.cpp`）

- 簡略概要：`planar(g)` 判斷無向圖是否可平面嵌入，不還原 embedding。遞迴深度最壞 $O(n)$。
- 測試狀態：本地與 Boost Graph 的 Boyer–Myrvold 對拍（只有測試需要 Boost）。

### 4-x. Tree Distance Frequency（未收進 PDF，`codebook/Graph/TreeDistFreq.cpp`）

- 簡略概要：樹上每個距離的點對數，長鏈剖分 + 卷積 + Fenwick 修正項，$O(n \log n)$，75 行；需要自己提供精確的 `conv`（例如 7-2 MulAnyMod）
- 測試狀態：本地對拍；Library Checker `frequency_table_of_tree_distance`（0.34s，重心分解 + MulAnyMod 版 1.72s）
- 備註：太長（約一欄半）且 PDF 已滿 25 頁，所以沒放進 content.tex；一般題目用 4-1 重心分解就夠

## 5. String

### 5-1. Aho-Corasick Automaton

- 簡略概要：AC 自動機
- 測試狀態：本地對拍

### 5-2. KMP Algorithm

- 簡略概要：KMP 失配函數
- 測試狀態：本地對拍

### 5-3. Z Algorithm

- 簡略概要：Z function
- 測試狀態：本地對拍；Library Checker `zalgorithm`

### 5-4. Manacher

- 簡略概要：最長回文（奇偶中心一起處理）
- 測試狀態：本地對拍；Library Checker `enumerate_palindromes`

### 5-5. Suffix Array

- 簡略概要：SA-IS，稠密非負整數字母表，$O(n)$。令 `RMQ q(sf.lcp)`，兩個 suffix 的排名為 `l < r` 時查 `q.query(l+1,r+1)`，排名相同時回傳該 suffix 長度。
- 測試狀態：本地對拍；Library Checker `suffixarray`、`number_of_substrings`、`longest_common_substring`

### 5-6. Suffix Automaton

- 簡略概要：廣義後綴自動機。每個小寫字串各呼叫一次 `build(s)`，全部加入後再呼叫一次 `build_count()` 統計出現次數。
- 測試狀態：本地對拍；Library Checker `longest_common_substring`
- 備註：clone 節點的 `pos` 是 0，要位置時先沿 link 樹把 pos 往上推

### 5-7. Minimum Rotation

- 簡略概要：字串最小表示法
- 測試狀態：本地對拍

### 5-8. Palindrome Tree

- 簡略概要：回文樹
- 測試狀態：本地對拍；Library Checker `eertree`

### 5-9. Lyndon Factorization

- 簡略概要：Duval 演算法，Lyndon 分解
- 測試狀態：本地對拍；Library Checker `lyndon_factorization`

### 5-10. Main Lorentz

- 簡略概要：找出所有 tandem repeat（平方串），$O(n \log n)$ 組
- 測試狀態：本地對拍；Library Checker `runenumerate`
- 備註：需要先 include 5-3 Z Algorithm

## 6. Math

### 6-1. Mod Int / Binomial

- 簡略概要：通用快速冪 `Pow`、編譯期 / 執行期模數的 modint、組合數
- 測試狀態：本地對拍；Library Checker 的多項式、線代題都用它；執行期模數透過 `discrete_logarithm_fixed_mod` 測過

### 6-2. Miller Rabin / Pollard Rho

- 簡略概要：u64 確定性質數判定、質因數分解
- 測試狀態：本地對拍；Library Checker `primality_test`、`factorize`

### 6-3. Gaussian Integer

- 簡略概要：高斯整數運算、gcd，以及把質數 $p \equiv 1 \pmod 4$ 拆成兩平方和
- 測試狀態：本地對拍；Library Checker `gcd_of_gaussian_integers`、`two_square_sum`
- 備註：`norm_eq` 需要 $n \ge 1$（$n = 0$ 自己特判）

### 6-4. Ext GCD

- 簡略概要：擴展歐幾里得
- 測試狀態：本地對拍（和 6-5 一起測）

### 6-5. Chinese Remainder Theorem

- 簡略概要：合併兩個同餘式（模數不需互質）
- 測試狀態：本地對拍
- 備註：`p.first * (x2 - x1) * m1` 可能溢位，大約要 $m_1 m_2^2 < 9 \times 10^{18}$

### 6-6. PiCount

- 簡略概要：質數計數 $\pi (n)$，$O(n^{3/4} / \log n)$
- 測試狀態：本地對拍；Library Checker `counting_primes`；https://judge.yosupo.jp/submission/422180

### 6-7. Linear Function Mod Min

- 簡略概要：$f(x) = (ax + b) \text{ mod } m$ 的前綴最小值更新位置
- 測試狀態：本地對拍；Library Checker `min_of_mod_of_linear`

### 6-8. Gauss Elimination / Determinant

- 簡略概要：高斯消去解線性方程組（回傳特解、解空間基底、行列式）
- 測試狀態：本地對拍；Library Checker `system_of_linear_equations`、`matrix_det`

### 6-9. Floor Sum

- 簡略概要：$\sum \lfloor (ai+b)/m \rfloor$，$a$、$b$ 可為負
- 測試狀態：本地對拍；Library Checker `sum_of_floor_of_linear`；AtCoder ABC372 G AC（`verify/external/abc372g.cpp`）

### 6-10. Quadratic Residue

- 簡略概要：模質數開根號（Cipolla）
- 測試狀態：本地對拍；Library Checker `sqrt_mod`

### 6-11. Discrete Log

- 簡略概要：BSGS，求最小 $x$ 使 $a^x ≡ b \pmod m$，$m$ 不需是質數
- 測試狀態：本地對拍；Library Checker `discrete_logarithm_mod`

### 6-12. Factorial without Prime Factor

- 簡略概要：$n!$ 去掉所有 $p$ 因子後模 $p^k$ 的值，以及 $p$ 的次數
- 測試狀態：本地對拍

### 6-13. Berlekamp Massey

- 簡略概要：求數列的最短線性遞迴式
- 測試狀態：本地對拍；Library Checker `find_linear_recurrence`

### 6-14. Simplex

- 簡略概要：單純形法解線性規劃（KACTL）
- 測試狀態：本地對拍

### 6-15. Euclidean

- 簡略概要：類歐幾里得的公式筆記
- 測試狀態：筆記，不需要測

### 6-16. Linear Programming Construction

- 簡略概要：LP 標準型、對偶、互補鬆弛等筆記
- 測試狀態：筆記，不需要測

### 6-17. Theorem

- 簡略概要：常用定理（Kirchhoff 等）
- 測試狀態：筆記，不需要測

### 6-18. Estimation

- 簡略概要：常用數量估計（因數個數、分拆數等）
- 測試狀態：筆記，不需要測

### 6-19. General Purpose Numbers

- 簡略概要：Bernoulli、Stirling、Catalan 等特殊數
- 測試狀態：筆記，不需要測

### 6-20. Calculus

- 簡略概要：常用微積分公式
- 測試狀態：筆記，不需要測

## 7. Polynomial

### 7-1. Polynomial (NTT, Inv, Log, Exp, Pow, Sqrt, DivMod)

- 簡略概要：NTT 與形式冪級數全家桶
- 測試狀態：本地對拍；Library Checker `convolution_mod`、`inv_of_formal_power_series`、`log_of_formal_power_series`、`exp_of_formal_power_series`、`pow_of_formal_power_series`、`sqrt_of_formal_power_series`、`division_of_polynomials`
- 備註：Sqrt 需要先 include 6-10 Quadratic Residue

### 7-2. Arbitrary Mod Convolution

- 簡略概要：任意模數卷積（三模 NTT + Garner）
- 測試狀態：本地對拍（含 $m = 0$ 精確值，係數到 $9.2 \times 10^{22}$）；Library Checker `convolution_mod_1000000007`、`frequency_table_of_tree_distance`
- 備註：2026-12-11 改成回傳 `vec<u128>` 精確值（係數 $< 7.8 \times 10^{25}$ 時），$m > 0$ 才取模；需要大數精確卷積時不用再做兩個模數 + CRT（6 次 NTT 乘法 $\to$ 3 次）

### 7-3. Multipoint Evaluation / Interpolation

- 簡略概要：多點求值、插值
- 測試狀態：本地對拍；Library Checker `multipoint_evaluation`、`polynomial_interpolation`

### 7-4. Linear Recurrence

- 簡略概要：線性遞迴第 k 項（Bostan–Mori）
- 測試狀態：本地對拍；Library Checker `kth_term_of_linearly_recurrent_sequence`

### 7-5. Taylor Shift / Sampling Point Shift

- 簡略概要：多項式平移 p(x + c)、點值平移
- 測試狀態：本地對拍；Library Checker `polynomial_taylor_shift`、`shift_of_sampling_points_of_polynomial`

### 7-6. Power Projection / Composition / Inverse

- 簡略概要：Power projection、多項式複合、複合逆
- 測試狀態：本地對拍；Library Checker `composition_of_formal_power_series(_large)`、`compositional_inverse_of_formal_power_series(_large)`（large：$N \le 131072$，0.7s / 10s）

### 7-7. Fast Fourier Transform

- 簡略概要：FFT、整數卷積（結果小於約 $5 \times 10^{14}$ 時精確）
- 測試狀態：本地對拍

### 7-8. Primes

- 簡略概要：NTT 常用質數與原根表
- 測試狀態：表格，不需要測

### 7-9. Fast Walsh Transform

- 簡略概要：and / or / xor 卷積
- 測試狀態：本地對拍（`stress/gen.sh` 把 `// do something` 換成 `FWT_OP`，照註解補 and / or / xor，用模版的 x, y 寫回；subs_conv 照註解用 or 版 + popcount 分層寫）；Library Checker `bitwise_and_convolution`、`bitwise_xor_convolution`、`subset_convolution`（1.93s / 10s）
- 備註：測試用的補法在 `stress/Polynomial/fwt_op.h`；照骨架寫 subset convolution 在 $N = 20$ 約 1.7s，or 變換不用 `%`（加完減一次 $P$）、點乘只算 $k, l \le \operatorname{popcount}(i)$ 可到約 1s；要更快用 7-x

### 7-x. Subset Convolution（未收進 PDF，`codebook/Polynomial/SubsetConv.cpp`）

- 簡略概要：$c_i = \sum_{j \mid k = i,\ j \,\&\, k = 0} a_j b_k \bmod 998244353$，$O(n^2 2^n)$，39 行；同一個 index 的 $n + 1$ 層存在一起（`array<U, 21>`，$n \le 20$）
- 測試狀態：本地對拍（$n \le 10$ 對 $O(4^n)$ 暴力，含全部 $P - 1$）；Library Checker `subset_convolution`（$N = 20$ 卷積本身 0.37s，含 I/O 0.56s / 10s）
- 備註：三個加速：(1) 層放內層，zeta 的最內圈是連續的加法，用 `min(t, t - P)` 取代 `%`；(2) zeta 寫成遞迴（先做小區塊，cache 友善，一次 zeta 0.12s $\to$ 0.07s）；(3) Möbius 在 rank $s$ 的 $i$ 只會讀到 $j \subseteq i$，所以 $h_s[j]$ 只需要 $s \ge \operatorname{popcount}(j)$，配合 $k, s - k \le p$ 只算 $s \in [p, \min(n, 2p)]$。點乘累加用 $16P^2$ 當減法門檻，21 項不會溢位

## 8. Geometry

### 8-1. Basic

- 簡略概要：點、線、圓的基本結構與運算
- 測試狀態：完整版 Geometry/Basic.cpp 被所有幾何對拍使用；`cmp` 通過 Library Checker `sort_points_by_argument`

### 8-2. SVG Writer

- 簡略概要：把幾何物件輸出成 SVG，debug 用
- 測試狀態：debug 工具；對拍只確認能編譯、能輸出

### 8-3. Sort

- 簡略概要：極角排序、共線點排序、圓弧排序
- 測試狀態：本地對拍（五個部分都有）；Library Checker 只有 `sort_points_by_argument`，測的是 8-1 的 `cmp`，Sort.cpp 裡的東西沒有對應題

### 8-4. Intersections

- 簡略概要：線段 / 射線 / 直線相交判斷與交點、圓與直線 / 圓與圓交點、凸包與直線交點
- 測試狀態：本地對拍
- 備註：需要 9-15 Cyclic Ternary Search（凸包與直線交點）；`lines_intersect_check` 在 s = 1 時，端點重合的共線重疊（例如兩條一樣的線段）會回傳 false

### 8-5. Point Inside Check

- 簡略概要：點是否在凸多邊形 / 一般多邊形內
- 測試狀態：本地對拍
- 備註：`point_in_poly` 原本有 bug（從 std_abs 就有），已在 cc5485f 修好；`point_in_cc` 的三角形要是 CCW

### 8-6. Convex Hull

- 簡略概要：凸包（Andrew monotone chain）
- 測試狀態：本地對拍；Library Checker `static_convex_hull`
- 備註：不能傳空的點集；所有點都相同時會回傳同一點兩次

### 8-7. Point Segment Distance

- 簡略概要：點到線段距離
- 測試狀態：本地對拍

### 8-8. Vector In Polygon

- 簡略概要：判斷向量是否指向多邊形內部（角度區間判斷）
- 測試狀態：本地對拍

### 8-9. Minkowski Sum

- 簡略概要：凸多邊形 Minkowski 和，線性時間
- 測試狀態：本地對拍；Library Checker `min_plus_convolution_convex_convex`（凸序列 $a$ 當成 $(i, a_i)$ 加上方兩點 $(n-1, H), (0, H)$ 的凸多邊形，和的下鏈就是 $c$；$n = m = 1$ 時和是垂直線段，要另外取頂點）
- 備註：輸入不能是單點

### 8-10. Rotating SweepLine

- 簡略概要：旋轉掃描線。`rotating_events` 建好並排序 $O(n^2)$ 個事件（可重複使用），`rotating_sweepline` 依序交換相鄰的 u, v 並呼叫 callback；共線點靠投影 tie-break 拆成相鄰交換
- 測試狀態：本地對拍；TIOJ 2386 AC（`verify/external/tioj2386.cpp`，最慢 0.35s / 3s；純二分搜版最慢接近 3s，改成抽樣框區間 + 掃一次）
- 備註：2026-12-11 改寫成事件 / 掃描分開、callback 傳入（舊版每次呼叫都重排事件、每組事件配置 vector，二分搜套掃描線在 $n = 800$ 要 3.6s）；點不能重複

### 8-11. Half Plane Intersection

- 簡略概要：半平面交
- 測試狀態：本地對拍；AtCoder ABC372 G AC（`verify/external/abc372g.cpp`）
- 備註：只能用整數座標（`isin` 會把面積 cast 成 i128，P<double> 會截掉小數），座標要在約 $10^9$ 內；$Ax + By \le C$ 這種線要先把 $C$ 收緊到 $\gcd(A, B)$ 的倍數再用 extgcd 找整數點

### 8-12. Minimum Enclosing Circle

- 簡略概要：最小覆蓋圓（隨機增量法）
- 測試狀態：本地對拍；Library Checker `minimum_enclosing_circle`（模版求圓，再用 i128 精確判斷哪些點在圓周上）
- 備註：原本沒有 eps，重複點或共圓點會算出 NaN 或錯的圓，已在 cc5485f 改成 `abs2(...) <= r * E`（$E = 1 + \varepsilon$）；要精確判斷「在圓上」不能只靠 double

### 8-13. Point Inside Triangle

- 簡略概要：計算三角形內點數的框架（under / edge）
- 測試狀態：本地對拍（自己補 under / edge / check 的暴力版）

### 8-14. Heart

- 簡略概要：三角形外心、內心、重心、垂心
- 測試狀態：本地對拍

### 8-15. Tangents

- 簡略概要：點對圓、圓對圓的切線
- 測試狀態：本地對拍
- 備註：需要 9-15 Cyclic Ternary Search

### 8-16. Convex Cut

- 簡略概要：用直線切凸多邊形，保留一側
- 測試狀態：本地對拍

### 8-17. Union of Circles

- 簡略概要：圓的聯集面積
- 測試狀態：本地對拍
- 備註：輸入不能有完全相同的圓（先去重）

### 8-18. Union of Polygons

- 簡略概要：多邊形的聯集面積
- 測試狀態：本地對拍

### 8-19. Delaunay Triangulation

- 簡略概要：Delaunay 三角剖分，$O(n \log n)$（KACTL）
- 測試狀態：本地對拍

### 8-20. Triangulation Vonoroi

- 簡略概要：由 Delaunay 三角剖分建 Voronoi 圖
- 測試狀態：本地對拍

### 8-21. External Bisector

- 簡略概要：外角平分線方向
- 測試狀態：本地對拍

### 8-22. Intersection Area of Polygon and Circle

- 簡略概要：多邊形與圓的交集面積
- 測試狀態：本地對拍

### 8-23. 3D Point

- 簡略概要：三維點與向量運算
- 測試狀態：本地對拍（和 8-24 一起測）
- 備註：原本沒有 `operator==`（8-24 會用到 `!=`），已在 cc5485f 補上

### 8-24. 3D Convex Hull

- 簡略概要：三維凸包
- 測試狀態：本地對拍

## 9. Else

### 9-1. Pbds

- 簡略概要：pb_ds 的 heap、tree、hash table 與 rope 用法
- 測試狀態：沒什麼好測的

### 9-2. Bit Hack

- 簡略概要：下一個 popcount 相同的數
- 測試狀態：本地對拍

### 9-3. Monotone Minima / SMAWK

- 簡略概要：單調矩陣每列最小值位置，分治 $O((n + m) \log n)$ 版與 SMAWK $O(n + m)$ 版
- 測試狀態：本地對拍；Library Checker `min_plus_convolution_convex_arbitrary`（透過 9-4）

### 9-4. Min Plus Convolution

- 簡略概要：凸序列和任意序列的 (min, +) 卷積
- 測試狀態：本地對拍；Library Checker `min_plus_convolution_convex_arbitrary`

### 9-5. LARSCH

- 簡略概要：Monge 權重的 1D/1D DP 最佳化，$O(n \log n)$，來源：https://noshi91.hatenablog.com/entry/2023/02/18/005856
- 測試狀態：本地對拍；AtCoder ABC355 G AC（`verify/external/abc355g.cpp`）（Aliens trick + LARSCH）

### 9-6. Slope Trick

- 簡略概要：維護凸分段線性函數（兩個 heap + offset）
- 測試狀態：本地對拍

### 9-7. ALL LCS

- 簡略概要：s 和 t 的所有子字串 LCS（seaweed）
- 測試狀態：本地對拍；Library Checker `prefix_substring_lcs`

### 9-8. Hilbert Curve

- 簡略概要：Hilbert curve 編號，用在莫隊排序
- 測試狀態：本地對拍

### 9-9. Mo's Algorithm on Tree

- 簡略概要：樹上路徑莫隊
- 測試狀態：本地對拍

### 9-10. Line Container

- 簡略概要：動態插入直線、查詢最大值（整數座標）
- 測試狀態：本地對拍；Library Checker `line_add_get_min`

### 9-11. Matroid Intersection

- 簡略概要：擬陣交演算法筆記（含帶權版本）
- 測試狀態：筆記，不需要測

### 9-12. Simulated Annealing

- 簡略概要：模擬退火框架
- 測試狀態：沒什麼好測的

### 9-13. Bitset LCS

- 簡略概要：bitset 加速的 LCS，$O(nm / w)$；只有主程式片段，第一行註解列出 bitset 要支援的操作（set、`|=`、`^=`、`&=`、`-`、`shl`（左移一格）、`count`），`std::bitset` 沒有 `-` 和 `shl`，場上要自己寫
- 測試狀態：本地對拍（`stress/Else/bitset_bits.h` 是測試用的 19 行 Bits，片段原封不動 include 進函式，對 $O(nm)$ DP；Bits 的 `-` / `shl` / `|` `^` `&` / `count` 另外對 3 個 word 的參考實作測）
- 備註：$n = m = 10^5$、字元集 26 跑約 0.4s；自己寫減法時借位要處理「這格全 1 又有借位進來」，用 `u128 d = u128(x) - y - c; c = d >> 127` 最省事

### 9-14. Binary Search On Fraction

- 簡略概要：在 Stern–Brocot tree 上二分搜，找滿足條件的最小分數
- 測試狀態：本地對拍

### 9-15. Cyclic Ternary Search

- 簡略概要：循環位移後為 U 形函數的三分搜
- 測試狀態：本地對拍

### 9-16. Tree Hash

- 簡略概要：有根樹同構 hash
- 測試狀態：本地對拍

### 9-17. Python Misc

- 簡略概要：Python 的 Decimal、Fraction、set / dict、random 等常用語法
- 測試狀態：沒什麼好測的
- 備註：為了放 9-19，14 行精簡成 11 行（短的合併成一行，拿掉 `if not (a, b) in S:` 和 `for (a, b) in D.items():`）

### 9-18. Heap Meld

- 簡略概要：合併兩個 binary heap（`vector` + `push_heap` / `pop_heap`），大小 $A \le B$ 時 $O(A(\log B - \log A + 1))$，所以任意合併順序總共 $O(n \log n)$（啟發式合併 push 是 $O(n \log^2 n)$）；出處 https://yosupo.hatenablog.com/entry/2023/11/30/013808
- 測試狀態：本地對拍（隨機合併森林對 multiset、和 std heap 函式混用；計比較次數：平衡合併 $27n$、單點併入大 heap $30n$，$n = 2^{18}$ / $2^{16}$）
- 備註：小 heap 接在大 heap 尾端（一定都是葉子），再由下往上一層一層對祖先區間做 down_heap

### 9-19. Chordal Graph

- 簡略概要：MCS + 驗證，判斷弦圖，是的話回傳 perfect elimination ordering，不是的話回傳 $\{v, p, w\}$（$p, w$ 是 $v$ 後面的鄰居且不相鄰），$O((n + m) \log n)$，20 行（含 4 行註解）；induced cycle 的找法和 PEO 的應用寫在註解：在 $G - (N[v] \setminus \{p, w\})$ 上 BFS $p \to w$ 的最短路，$v, w, \dots, p$ 就是長度 $\ge 4$ 的 induced cycle
- 測試狀態：本地對拍（照註解在 `stress/Graph/chordal_cycle.h` 補找環，直接驗證輸出：PEO 性質 / 環長 $\ge 4$、相鄰有邊、沒有弦；YES/NO 對貪心刪 simplicial 點的暴力；區間圖、k-tree、隨機圖、長環；$n \le 12$ 的弦圖另外驗證註解寫的應用：最大 clique、著色數（獨立集覆蓋 DP）、倒序 PEO 貪心著色、PEO 順序貪心最大獨立集都和暴力一樣）；Library Checker `chordal_graph_recognition`（0.19s / 5s）
- 備註：本來應該放在 Graph，但我們太早印模版了，印完又抓到其他地方的 bug，所以決定只重印壞掉的幾頁。這本來也不在 codebook 裡面，因為要重印乾脆把他放進去了。MCS 用 lazy bucket：拜訪時不 pop，之後當成過期項目跳過；`par[u]` 在 MCS 時記「最後一個拜訪到的鄰居」，就是比 $u$ 晚、位置最小的鄰居 $p$。驗證時每個 $v$ 只要檢查 $p$ 和其他比 $v$ 晚的鄰居都相鄰（從後往前歸納）。最短路沒有弦、內部點不和 $v$ 相鄰、$p, w$ 不相鄰，所以是 induced cycle；路徑一定存在來自 MCS 的性質（Tarjan–Yannakakis），沒有自己證，對拍和 Library Checker 都沒遇過找不到。拿到 PEO 後：最大 clique $= \max_v (1 + |N^+(v)|)$、照 MCS 順序貪心著色是最佳、照 PEO 順序貪心取點是最大獨立集
