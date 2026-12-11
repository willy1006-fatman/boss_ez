#!/usr/bin/env python3
# random small cases vs brute force for the external-judge solutions; usage: check.py <bin dir> [iters]
import random, subprocess, sys, itertools
B = sys.argv[1]; it = int(sys.argv[2]) if len(sys.argv) > 2 else 300
run = lambda p, s: subprocess.run([f'{B}/{p}'], input=s, capture_output=True, text=True, check=True).stdout.split()
random.seed(7122)
for t in range(it):
    # tioj2386: no three collinear
    n = random.randint(3, 9); C = random.choice([3, 10, 10**6]); P = []
    while len(P) < n:
        q = (random.randint(-C, C), random.randint(-C, C))
        if q in P or any((b[0]-a[0])*(q[1]-a[1]) == (b[1]-a[1])*(q[0]-a[0]) for a, b in itertools.combinations(P, 2)): continue
        P.append(q)
    ar = sorted(abs((b[0]-a[0])*(c[1]-a[1]) - (b[1]-a[1])*(c[0]-a[0])) for a, b, c in itertools.combinations(P, 3))
    k = random.randint(1, len(ar))
    got = run('tioj2386', f'{n} {k}\n' + ''.join(f'{x} {y}\n' for x, y in P))
    assert int(got[0]) == ar[k-1], ('tioj2386', P, k, got, ar[k-1])
    # abc372g
    T = random.randint(1, 5); s = f'{T}\n'; exp = []
    for _ in range(T):
        n = random.randint(1, 5); M = random.choice([5, 30, 300]); L = [(random.randint(1, M), random.randint(1, M), random.randint(1, 6 * M)) for _ in range(n)]
        s += f'{n}\n' + ''.join(f'{a} {b} {c}\n' for a, b, c in L)
        exp.append(sum(1 for x in range(1, 6 * M) for y in range(1, 6 * M) if all(a*x + b*y < c for a, b, c in L)))
    assert list(map(int, run('abc372g', s))) == exp, ('abc372g', s, exp)
    # abc355g
    n = random.randint(1, 8); K = random.randint(1, n); Pp = [random.choice([0, random.randint(0, 9)]) for _ in range(n)]
    if sum(Pp) == 0: Pp[0] = 1
    best = min(sum(p * min(abs(x - y) for x in X) for y, p in enumerate(Pp, 1)) for X in itertools.combinations(range(1, n + 1), K))
    assert int(run('abc355g', f'{n} {K}\n' + ' '.join(map(str, Pp)) + '\n')[0]) == best, ('abc355g', n, K, Pp, best)
print('OK', it)
