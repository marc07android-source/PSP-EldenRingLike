#!/usr/bin/env python3
"""PNG (potencia de 2, <=256x256) -> .ptex CLUT8 swizzled. Requiere Pillow. Uso: png2ptex.py in.png out.ptex
Cabecera 16B: "PTEX",u16 w,u16 h,u8 fmt(0=CLUT8),u8 swizzled(1),u16 stride,u32 0; luego 256*u32 ABGR; luego datos."""
import argparse, struct, sys

def pot(n): return n > 0 and (n & (n - 1)) == 0

def swizzle(px, w, h, stride):
    ph = (h + 7) & ~7
    out = bytearray(stride * ph)
    bpr = stride >> 4
    for y in range(ph):
        by, ry = y >> 3, y & 7
        for x in range(stride):
            s = px[y * w + x] if (x < w and y < h) else 0
            out[(by * bpr + (x >> 4)) * 128 + ry * 16 + (x & 15)] = s
    return bytes(out)

def convert(src, dst):
    from PIL import Image
    im = Image.open(src); w, h = im.size
    if w > 256 or h > 256 or not pot(w) or not pot(h):
        raise ValueError("tamano %dx%d: debe ser potencia de 2 y <=256" % (w, h))
    rgba = im.convert("RGBA")
    alpha = rgba.getchannel("A").tobytes()
    has_a = min(alpha) < 255
    off = 1 if has_a else 0
    q = rgba.convert("RGB").quantize(colors=256 - off, method=Image.Quantize.MEDIANCUT)
    pal = q.getpalette() or []
    clut = [0] * 256
    for i in range(256 - off):
        if i * 3 + 2 < len(pal):
            r, g, b = pal[i * 3:i * 3 + 3]
            clut[i + off] = 0xFF000000 | (b << 16) | (g << 8) | r
    idx = q.tobytes()
    px = [0 if (has_a and alpha[i] < 128) else idx[i] + off for i in range(w * h)]
    stride = max(16, w)
    with open(dst, "wb") as f:
        f.write(struct.pack("<4sHHBBHI", b"PTEX", w, h, 0, 1, stride, 0))
        f.write(struct.pack("<256I", *clut))
        f.write(swizzle(px, w, h, stride))

if __name__ == "__main__":
    ap = argparse.ArgumentParser(); ap.add_argument("input_png"); ap.add_argument("output_ptex")
    a = ap.parse_args()
    try: convert(a.input_png, a.output_ptex)
    except Exception as e:
        print("error:", e, file=sys.stderr); sys.exit(1)
