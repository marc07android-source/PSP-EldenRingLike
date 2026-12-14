#!/usr/bin/env python3
"""OBJ -> .pmesh (formato en docs/CONTRACT.md). Uso: obj2pmesh.py in.obj out.pmesh [--auto-outward]"""
import argparse, struct, sys

def abgr(r, g, b):
    c = lambda v: max(0, min(255, int(round(v * 255.0))))
    return (255 << 24) | (c(b) << 16) | (c(g) << 8) | c(r)

def oidx(tok, n):
    i = int(tok)
    if i == 0: raise ValueError("indice OBJ 0")
    return i - 1 if i > 0 else n + i

def convert(src, dst, auto_outward):
    pos, col, uvs, tris = [], [], [], []
    for line in open(src, encoding="utf-8", errors="replace"):
        p = line.split()
        if not p or p[0].startswith("#"): continue
        if p[0] == "v" and len(p) >= 4:
            pos.append(tuple(float(t) for t in p[1:4]))
            col.append(abgr(*(float(t) for t in p[4:7])) if len(p) >= 7 else 0xFFFFFFFF)
        elif p[0] == "vt" and len(p) >= 3:
            uvs.append((float(p[1]), 1.0 - float(p[2])))  # OBJ: v hacia arriba; PSP: v hacia abajo
        elif p[0] == "f" and len(p) >= 4:
            fv = []
            for t in p[1:]:
                s = t.split("/")
                fv.append((oidx(s[0], len(pos)), oidx(s[1], len(uvs)) if len(s) > 1 and s[1] else None))
            for k in range(1, len(fv) - 1):
                tris.append((fv[0], fv[k], fv[k + 1]))
    if not pos or not tris: raise ValueError("OBJ sin vertices o caras")
    if auto_outward:  # solo para objetos cerrados y convexos
        c = [sum(q[i] for q in pos) / len(pos) for i in range(3)]
        for n, (a, b, d) in enumerate(tris):
            A, B, D = pos[a[0]], pos[b[0]], pos[d[0]]
            e1 = [B[i] - A[i] for i in range(3)]; e2 = [D[i] - A[i] for i in range(3)]
            nrm = (e1[1]*e2[2]-e1[2]*e2[1], e1[2]*e2[0]-e1[0]*e2[2], e1[0]*e2[1]-e1[1]*e2[0])
            ctr = [(A[i] + B[i] + D[i]) / 3 - c[i] for i in range(3)]
            if sum(nrm[i] * ctr[i] for i in range(3)) < 0: tris[n] = (a, d, b)
    vmap, vtx, idx = {}, [], []
    for tri in tris:
        for pi, ti in tri:
            key = (pi, ti)
            if key not in vmap:
                if len(vtx) >= 65535: raise ValueError("mas de 65535 vertices")
                u, v = uvs[ti] if ti is not None and 0 <= ti < len(uvs) else (0.0, 0.0)
                x, y, z = pos[pi]
                vmap[key] = len(vtx)
                vtx.append(struct.pack("<ffIfff", u, v, col[pi], x, y, z))
            idx.append(vmap[key])
    with open(dst, "wb") as f:
        f.write(struct.pack("<4sIII", b"PMSH", len(vtx), len(idx), 0))
        f.write(b"".join(vtx))
        f.write(b"\0" * ((-len(vtx) * 24) % 16))
        f.write(struct.pack("<%dH" % len(idx), *idx))

if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("input_obj"); ap.add_argument("output_pmesh")
    ap.add_argument("--auto-outward", action="store_true")
    a = ap.parse_args()
    try: convert(a.input_obj, a.output_pmesh, a.auto_outward)
    except Exception as e:
        print("error:", e, file=sys.stderr); sys.exit(1)
