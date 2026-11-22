#!/usr/bin/env python3
"""Organizer only. Recreate the public spool deterministically."""
from pathlib import Path
import math
import struct

FLAG = 'vka{c4rb0n_c0p135_h4v3_4_m3m0ry_7d2b}'
ROOT = Path(__file__).resolve().parents[1]

def xs(x):
    x ^= (x << 13) & 0xffffffff
    x ^= x >> 17
    return (x ^ (x << 5)) & 0xffffffff

def rol(x, r):
    return ((x << r) | (x >> (8-r))) & 255

def main():
    flag = FLAG.encode('ascii')
    n = len(flag)
    assert 16 <= n <= 96 and FLAG.startswith('vka{') and FLAG.endswith('}')
    step = next(i for i in range(7, n) if math.gcd(i,n) == 1)
    offset, seed, carry = 11 % n, 0xc2b7a519, 0x63
    out = bytearray(struct.pack('<4sBBBBII', b'CCP2', 1,n,step,offset,seed,carry))
    wheel=list(range(256))
    wheel_seed=seed^0x70617072
    for i in range(255,0,-1):
        wheel_seed=xs(wheel_seed)
        j=wheel_seed%(i+1)
        wheel[i],wheel[j]=wheel[j],wheel[i]
    for k in range(n):
        seed = xs(seed)
        x = flag[(offset + step*k) % n]
        y = rol(wheel[(x + carry + 13*k) & 255], k%7+1) ^ (seed & 255)
        out.append(y)
        u,v=(carry+k)&255,(y+x)&255
        wheel[u],wheel[v]=wheel[v],wheel[u]
        carry = (y+x+7*k) & 255
    (ROOT/'give'/'last.spool').write_bytes(out)
    print('Wrote last.spool')

if __name__ == '__main__':
    main()
