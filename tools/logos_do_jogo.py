# Logos das radios tiradas dos proprios arquivos do jogo (sem print).
# radiostationmetadata.zmt liga cada estacao (hash do nome) a uma textura de 64 bits do ttdb_ui.ttpf.
# Uso: python logos_do_jogo.py <radiostationmetadata.zmt.xml> <pasta com os PNG do ttdb_ui> <mods\RodaDeRadio>
import os, re, sys
from PIL import Image, ImageDraw

meta, texdir, dst = sys.argv[1], sys.argv[2], sys.argv[3]
xml = open(meta, encoding="utf-8").read()
pares = re.findall(r"<_0x20B11317>0x([0-9A-F]{8})</_0x20B11317>.*?<_0xC458D70E hex=\"1\">([0-9a-f]{16})</_0xC458D70E>", xml, re.S)
idx = {os.path.splitext(f)[0].lower(): os.path.join(texdir, f) for f in os.listdir(texdir) if f.endswith(".png")}
for sub in ("round", "square", "round_bw", "square_bw"):
    os.makedirs(os.path.join(dst, "logos", sub), exist_ok=True)
feitos = 0
for st, tex in pares:
    cand = [tex, bytes.fromhex(tex)[::-1].hex()]
    src = next((idx[c] for c in cand if c in idx), None)
    if not src:
        print("sem textura", st, tex); continue
    im = Image.open(src).convert("RGBA")
    s = max(im.size)
    sq = Image.new("RGBA", (s, s), (0, 0, 0, 0)); sq.paste(im, ((s - im.width) // 2, (s - im.height) // 2))
    sq = sq.resize((256, 256), Image.LANCZOS)
    mask = Image.new("L", (256, 256), 0); ImageDraw.Draw(mask).ellipse((0, 0, 255, 255), fill=255)
    rd = sq.copy(); rd.putalpha(Image.composite(sq.getchannel("A"), Image.new("L", (256, 256), 0), mask))
    name = st.lower() + ".png"
    sq.save(os.path.join(dst, "logos", "square", name)); rd.save(os.path.join(dst, "logos", "round", name))
    for im2, sub in ((sq, "square_bw"), (rd, "round_bw")):
        g = im2.convert("LA").convert("RGBA"); g.putalpha(im2.getchannel("A")); g.save(os.path.join(dst, "logos", sub, name))
    feitos += 1
print("logos", feitos, "de", len(pares))
