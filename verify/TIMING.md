# Library Checker 執行時間

- 每題所有測資中最慢的一筆（含程序啟動），`verify/run.sh` 量測；比例 = 最慢 / 時限
- 環境：AMD Ryzen 5 7535HS、`g++ -std=c++20 -O2`、單執行緒依序跑；2026-12-11
- 比賽機器通常比這台慢，比例高的題目（MCMF、Dinic）要留意
- Dinic 在 bipartitematching 的 augmented_cycle 測資：180 個 phase、約 1.4e8 次操作卻要 4s，主要是 cache miss 和深遞迴；二分匹配用 Hopcroft Karp（0.59s）
- 重新量測：`./run.sh | tee log; ./timing.py log > TIMING.md`（數字會因機器負載浮動約 ±10%）

| 題目 | 模版 | 範圍 | 最慢 | 時限 | 比例 |
|---|---|---|---:|---:|---:|
| `convolution/convolution_mod` | Poly | N_AND_M ≤ 2^19 | 0.18s | 5s | 4% |
| `convolution/convolution_mod_1000000007` | Poly + MulAnyMod | N_AND_M ≤ 2^19 | 0.32s | 10s | 3% |
| `convolution/min_plus_convolution_convex_arbitrary` | Smawk + MinPlusConvolution | N ≤ 2^19, A ≤ 1e9 | 0.16s | 5s | 3% |
| `data_structure/associative_array` | Treap | Q ≤ 1e6, K_AND_V ≤ 1e18 | 1.57s | 5s | 31% |
| `data_structure/line_add_get_min` | LineContainer | N_AND_Q ≤ 2e5, A_ABS ≤ 1e9, B_ABS ≤ 1e18 | 0.19s | 5s | 4% |
| `data_structure/ordered_set` | Treap | N ≤ 5e5, Q ≤ 5e5, A ≤ 1e9 | 0.90s | 10s | 9% |
| `data_structure/predecessor_problem` | FastSet | N ≤ 1e7, Q ≤ 1e6 | 0.18s | 10s | 2% |
| `data_structure/range_reverse_range_sum` | Treap | N ≤ 2e5, Q ≤ 2e5, A ≤ 1e9 | 0.33s | 5s | 7% |
| `geo/minimum_enclosing_circle` | Basic + Heart + Minimum_Enclosing_Circle | N ≤ 1e5, X_AND_Y_ABS ≤ 1e4 | 0.02s | 5s | 0% |
| `geo/sort_points_by_argument` | Basic | N ≤ 2e5, X_AND_Y_ABS ≤ 1e9 | 0.09s | 5s | 2% |
| `geo/static_convex_hull` | Basic + ConvexHull | T ≤ 1e5, SUM_N ≤ 5e5, X_AND_Y_ABS ≤ 1e9 | 0.15s | 5s | 3% |
| `graph/assignment` | KM | N ≤ 500, A_ABS ≤ 1e9 | 0.11s | 5s | 2% |
| `graph/assignment（mcmf）` | MCMF | N ≤ 500, A_ABS ≤ 1e9 | 4.65s | 5s | 93% |
| `graph/biconnected_components` | RoundSquareTree | N ≤ 5e5, M ≤ 5e5 | 0.55s | 5s | 11% |
| `graph/bipartite_edge_coloring` | BipartiteEdgeColoring | L ≤ 1e5, R ≤ 1e5, M ≤ 1e5 | 0.05s | 10s | 0% |
| `graph/bipartitematching` | HopcroftKarp | L ≤ 1e5, R ≤ 1e5, M ≤ 2e5 | 0.59s | 5s | 12% |
| `graph/bipartitematching（dinic）` | Dinic | L ≤ 1e5, R ≤ 1e5, M ≤ 2e5 | 4.46s | 5s | 89% |
| `graph/directedmst` | DirectedMST | N ≤ 2e5, C ≤ 1e9 | 0.10s | 5s | 2% |
| `graph/dominatortree` | DominatorTree | N ≤ 2e5, M ≤ 2e5 | 0.12s | 5s | 2% |
| `graph/general_matching` | GeneralGraphMatching | N ≤ 500, M ≤ N(N-1)/2 | 0.01s | 5s | 0% |
| `graph/general_weighted_matching` | WeightGeneralGraphMatching | N ≤ 500, W ≤ 1e6 | 0.34s | 5s | 7% |
| `graph/incremental_minimum_spanning_forest` | AM_Tree | N ≤ 5e5, M ≤ 1e6, W ≤ 1e9 | 0.37s | 10s | 4% |
| `graph/k_shortest_walk` | LeftistTree + KShortestWalk | N, M ≤ 3e5, K ≤ 3e5 | 0.22s | 5s | 4% |
| `graph/maximum_independent_set` | MaxCliqueDyn | N ≤ 40 | 0.01s | 5s | 0% |
| `graph/min_cost_b_flow` | MinCostCirculation | N ≤ 100, M ≤ 1000, U ≤ 1e9, C ≤ 1e9, P ≤ 1e15 | 0.13s | 10s | 1% |
| `graph/scc` | SCC | N ≤ 5e5, M ≤ 5e5 | 0.29s | 5s | 6% |
| `graph/two_edge_connected_components` | EdgeBCC | N ≤ 2e5, M ≤ 2e5 | 0.12s | 5s | 2% |
| `linear_algebra/matrix_det` | Gauss | N ≤ 500 | 0.10s | 5s | 2% |
| `linear_algebra/system_of_linear_equations` | Gauss | N, M ≤ 500 | 0.10s | 5s | 2% |
| `number_theory/counting_primes` | PiCount | N ≤ 1e11 | 0.02s | 5s | 0% |
| `number_theory/discrete_logarithm_mod` | DiscreteLog | T ≤ 100, M ≤ 1e9 | 0.24s | 10s | 2% |
| `number_theory/factorize` | MillerRabinPollardRho | Q ≤ 100, A ≤ 1e18 | 0.05s | 10s | 0% |
| `number_theory/gcd_of_gaussian_integers` | MillerRabinPollardRho + GaussianInteger | T ≤ 1e5, |a|, |b| ≤ 1e9 | 0.09s | 5s | 2% |
| `number_theory/min_of_mod_of_linear` | LinearFuncModMin | T ≤ 1e5, N, M ≤ 1e9 | 0.06s | 10s | 1% |
| `number_theory/primality_test` | MillerRabinPollardRho | Q ≤ 1e5, N ≤ 1e18 | 0.28s | 5s | 6% |
| `number_theory/sqrt_mod` | QuadraticResidue | T ≤ 1e5, P ≤ 1e9 | 0.05s | 10s | 0% |
| `number_theory/sum_of_floor_of_linear` | FloorSum | T ≤ 1e5, N, M ≤ 1e9 | 0.04s | 5s | 1% |
| `number_theory/two_square_sum` | MillerRabinPollardRho + GaussianInteger | Q ≤ 100, A ≤ 1e18 | 0.07s | 5s | 1% |
| `other/find_linear_recurrence` | BerlekampMassey | N ≤ 1e4 | 0.17s | 5s | 3% |
| `other/kth_term_of_linearly_recurrent_sequence` | Poly | D ≤ 1e5, K ≤ 1e18 | 0.55s | 10s | 6% |
| `polynomial/composition_of_formal_power_series` | Poly | N ≤ 8000 | 0.04s | 10s | 0% |
| `polynomial/composition_of_formal_power_series_large` | Poly | N ≤ 2^17 | 0.69s | 10s | 7% |
| `polynomial/compositional_inverse_of_formal_power_series` | Poly | N ≤ 8000 | 0.04s | 10s | 0% |
| `polynomial/compositional_inverse_of_formal_power_series_large` | Poly | N ≤ 2^17 | 0.76s | 10s | 8% |
| `polynomial/division_of_polynomials` | Poly | N ≤ 5e5 | 0.25s | 10s | 2% |
| `polynomial/exp_of_formal_power_series` | Poly | N ≤ 5e5 | 0.28s | 10s | 3% |
| `polynomial/inv_of_formal_power_series` | Poly | N ≤ 5e5 | 0.18s | 10s | 2% |
| `polynomial/log_of_formal_power_series` | Poly | N ≤ 5e5 | 0.26s | 10s | 3% |
| `polynomial/multipoint_evaluation` | Poly | N, M ≤ 2^17 | 0.51s | 10s | 5% |
| `polynomial/polynomial_interpolation` | Poly | N ≤ 2^17 | 0.67s | 10s | 7% |
| `polynomial/polynomial_taylor_shift` | Poly | N ≤ 2^19 | 0.15s | 5s | 3% |
| `polynomial/pow_of_formal_power_series` | Poly | N ≤ 5e5, M ≤ 1e18 | 0.47s | 10s | 5% |
| `polynomial/shift_of_sampling_points_of_polynomial` | Poly | N ≤ 2^19 | 0.26s | 5s | 5% |
| `polynomial/sqrt_of_formal_power_series` | Poly | N ≤ 5e5 | 0.39s | 10s | 4% |
| `string/eertree` | PalindromeTree | N ≤ 1e6 | 0.29s | 5s | 6% |
| `string/enumerate_palindromes` | Manacher | N ≤ 5e5 | 0.07s | 5s | 1% |
| `string/longest_common_substring` | SAIS-C++20 | N ≤ 5e5 | 0.10s | 5s | 2% |
| `string/longest_common_substring（sam）` | SAM | N ≤ 5e5 | 0.31s | 5s | 6% |
| `string/lyndon_factorization` | LyndonFactorization | N ≤ 5e5 | 0.06s | 5s | 1% |
| `string/number_of_substrings` | SAIS-C++20 | N ≤ 5e5 | 0.05s | 5s | 1% |
| `string/prefix_substring_lcs` | All_LCS | M ≤ 1000, N ≤ 1000, Q ≤ 5e5 | 0.15s | 5s | 3% |
| `string/runenumerate` | Z + MainLorentz | N ≤ 2e5 | 0.33s | 5s | 7% |
| `string/suffixarray` | SAIS-C++20 | N ≤ 5e5 | 0.07s | 5s | 1% |
| `string/zalgorithm` | Z | N ≤ 5e5 | 0.03s | 5s | 1% |
| `tree/dynamic_tree_vertex_add_path_sum` | LinkCutTree | N_AND_Q ≤ 2e5, A_AND_X ≤ 1e9 | 0.60s | 5s | 12% |
| `tree/dynamic_tree_vertex_add_subtree_sum` | LinkCutTree | N_AND_Q ≤ 2e5, A_AND_X ≤ 1e9 | 0.49s | 5s | 10% |
| `tree/frequency_table_of_tree_distance` | Poly + MulAnyMod + CentroidDecomp | N ≤ 2e5 | 1.74s | 10s | 17% |
| `tree/frequency_table_of_tree_distance（lpd）` | Poly + MulAnyMod + TreeDistFreq | N ≤ 2e5 | 0.34s | 10s | 3% |
| `tree/point_set_tree_path_composite_sum` | StaticTopTree | N ≤ 2e5, Q ≤ 2e5 | 0.84s | 10s | 8% |
| `tree/point_set_tree_path_composite_sum_fixed_root` | StaticTopTree | N ≤ 2e5, Q ≤ 2e5 | 0.67s | 10s | 7% |
| `tree/tree_path_composite_sum` | StaticTopTree | N ≤ 2e5 | 0.53s | 5s | 11% |
