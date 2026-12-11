#!/usr/bin/env python3
# usage: ./run.sh | tee log; ./timing.py log > TIMING.md   (LCP: library-checker-problems clone, as in run.sh)
import re, sys, os, glob
V = os.path.dirname(os.path.abspath(__file__))
LCP = os.environ.get('LCP', os.path.realpath(os.path.join(V, '../../../library-checker-problems')))
HEADER = '''# Library Checker 執行時間

- 每題所有測資中最慢的一筆（含程序啟動），`verify/run.sh` 量測；比例 = 最慢 / 時限
- 環境：AMD Ryzen 5 7535HS、`g++ -std=c++20 -O2`、單執行緒依序跑；2026-12-11
- 比賽機器通常比這台慢，比例高的題目（MCMF、Dinic）要留意
- Dinic 在 bipartitematching 的 augmented_cycle 測資：180 個 phase、約 1.4e8 次操作卻要 4s，主要是 cache miss 和深遞迴；二分匹配用 Hopcroft Karp（0.59s）
- 重新量測：`./run.sh | tee log; ./timing.py log > TIMING.md`（數字會因機器負載浮動約 ±10%）
'''
print(HEADER)
res={}
for l in open(sys.argv[1]):
    m=re.match(r'(\S+)\s+(\S+\.test\.cpp)\s+(\d+)/(\d+)\s+max ([\d.]+)s',l)
    if m: res[m.group(2)]=(m.group(1),float(m.group(5)))
MAN={'graph/dominatortree':'N ≤ 2e5, M ≤ 2e5','graph/general_matching':'N ≤ 500, M ≤ N(N-1)/2','graph/scc':'N ≤ 5e5, M ≤ 5e5',
 'linear_algebra/matrix_det':'N ≤ 500','linear_algebra/system_of_linear_equations':'N, M ≤ 500','number_theory/discrete_logarithm_mod':'T ≤ 100, M ≤ 1e9',
 'number_theory/sqrt_mod':'T ≤ 1e5, P ≤ 1e9','number_theory/sum_of_floor_of_linear':'T ≤ 1e5, N, M ≤ 1e9','polynomial/multipoint_evaluation':'N, M ≤ 2^17',
 'polynomial/polynomial_interpolation':'N ≤ 2^17','string/number_of_substrings':'N ≤ 5e5','string/runenumerate':'N ≤ 2e5',
 'graph/k_shortest_walk':'N, M ≤ 3e5, K ≤ 3e5','graph/maximum_independent_set':'N ≤ 40','number_theory/gcd_of_gaussian_integers':'T ≤ 1e5, |a|, |b| ≤ 1e9',
 'number_theory/min_of_mod_of_linear':'T ≤ 1e5, N, M ≤ 1e9',
 'polynomial/composition_of_formal_power_series_large':'N ≤ 2^17','polynomial/compositional_inverse_of_formal_power_series_large':'N ≤ 2^17'}
rows=[]
for f in sorted(glob.glob(V+'/*.test.cpp')):
    b=os.path.basename(f); src=open(f).read()
    prob=re.match(r'// verify: (\S+)',src).group(1)
    inc=[os.path.splitext(os.path.basename(x))[0] for x in re.findall(r'#include "\.\./(?:codebook|stress/build)/([^"]+)"',src)]
    drop={'DefaultCode','ModInt','QuadraticResidue','Extgcd'} - ({'QuadraticResidue'} if b.startswith('sqrt_mod') else set())
    inc=[x for x in inc if x not in drop]
    inc=[{'Poly_full':'Poly','Treap_hook':'Treap','All_LCS_hook':'All_LCS'}.get(x,x) for x in inc]
    toml=open(f'{LCP}/{prob}/info.toml').read()
    tl=re.search(r'timelimit\s*=\s*([\d.]+)',toml).group(1)
    params=re.search(r'\[params\](.*)',toml,re.S).group(1) if '[params]' in toml else ''
    ps=[(k,v.replace('_','')) for k,v in re.findall(r'^\s*(\w*MAX\w*)\s*=\s*([\d_]+)',params,re.M)]
    def fmt(v):
        v=int(v)
        if v>=10**4:
            e=len(str(v))-1; m=v/10**e
            return (f'{m:g}e{e}' if m!=1 else f'1e{e}')
        return str(v)
    ps=', '.join(f'{k.replace("_MAX","").replace("MAX_","")} ≤ {fmt(v)}' for k,v in ps if 'SMALL' not in k)
    ps=MAN.get(prob, ps).replace('5.24288e5','2^19')
    st,t=res.get(b,('?',float('nan')))
    rows.append((prob.split('/')[0],prob.split('/')[1],b,' + '.join(dict.fromkeys(inc)),ps,t,float(tl),st))
rows.sort()
print('| 題目 | 模版 | 範圍 | 最慢 | 時限 | 比例 |'); print('|---|---|---|---:|---:|---:|')
for cat,p,b,inc,ps,t,tl,st in rows:
    name=p+('（'+b.replace('.test.cpp','').replace(p+'_','')+'）' if b.replace('.test.cpp','')!=p else '')
    print(f'| `{cat}/{name}` | {inc} | {ps} | {t:.2f}s | {tl:g}s | {t/tl*100:.0f}% |' + ('' if st=='AC' else f' {st}'))
