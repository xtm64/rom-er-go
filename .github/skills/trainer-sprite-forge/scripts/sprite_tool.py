#!/usr/bin/env python3
# /// script
# requires-python = ">=3.10"
# dependencies = ["pillow>=10", "numpy", "scipy"]
# ///
"""Trainer Sprite Forge: Midjourney art -> 64x64 16-color Emerald trainer front pic.

Run from the repo root:  uv run .github/skills/trainer-sprite-forge/scripts/sprite_tool.py <command> ...
Commands: init, lookup, prompt, log, rule, approve, fit, check, insert  (use -h on any of them)
"""
import argparse
import colorsys
import datetime
import json
import os
import re
import shutil
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

SKILL = Path(__file__).resolve().parents[1]
REPO = SKILL.parents[2]
SPIKE = Path(os.environ.get("SPRITE_SPIKE", r"C:\Users\Rapheal\Documents\PokeRedDe\Command Center\sprite_spike"))
COMMAND_CENTER = SPIKE.parent
RULES = SKILL / "references" / "prompt_rules.json"
HOUSE = SPIKE / "house_style.json"
FRONT_PICS = REPO / "graphics" / "trainers" / "front_pics"

TRANSPARENT = (115, 197, 164)  # palette slot 0 of every Emerald trainer pic (#73c5a4)
CANVAS = 64
FEET_Y = 62  # median bottom row of Emerald trainer pics
EMERALD = {"height": 58, "width": 41, "top": 4, "feet": 62, "colors": 15, "edge_dark": 0.61}
REFS = ["youngster", "lass", "hiker", "cooltrainer_f"]
IMG_EXT = {".png", ".jpg", ".jpeg", ".webp"}

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")


def now():
    return datetime.datetime.now().isoformat(timespec="seconds")


def lum(c):
    return 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]


def snap5(c):
    """GBA 5-bit level the way gbagfx converts it (c >> 3), expressed back in 8-bit like Emerald's palettes."""
    return int((int(c) >> 3) * 255 / 31)


def pic_names(pic_name):
    """'Ranger Tanglewood' -> (TRAINER_PIC_RANGER_TANGLEWOOD, RangerTanglewood, ranger_tanglewood)."""
    clean = pic_name.replace("'", "")
    const = "TRAINER_PIC_" + "".join(ch.upper() if ch.isalnum() else "_" for ch in clean)
    words = [w for w in re.split(r"[^A-Za-z0-9]+", clean) if w]
    camel = "".join(w[0].upper() + w[1:] for w in words)
    snake = "_".join(w.lower() for w in words)
    return const, camel, snake


def spike_dir(slug):
    d = SPIKE / slug
    if not d.exists():
        sys.exit(f"No folder {d}. Run: init {slug} --name \"...\"")
    return d


def load_json(path, default):
    if path.exists():
        return json.loads(path.read_text(encoding="utf-8-sig"))
    return default


def save_json(path, data):
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")


# --------------------------------------------------------------------------- init
BRIEF_TEMPLATE = {
    "name": "",
    "pic_name": "",
    "status": "new | existing",
    "story": "",
    "in_rom_now": "",
    "user_images": [],
    "design": {
        "subject": "",
        "age_build": "",
        "hair": "",
        "outfit": "",
        "palette": [],
        "signature": "",
        "silhouette_hook": "",
        "expression": "",
        "pose": "neutral battle-ready pose",
    },
    "mj": {"version": "", "stylize": 50, "raw": True, "ar": "2:3", "sref": [], "sw": 150,
           "oref": "", "ow": 100, "no": [], "extra": ""},
}


def cmd_init(a):
    d = SPIKE / a.slug
    for sub in ("raw", "refs", "out"):
        (d / sub).mkdir(parents=True, exist_ok=True)
    brief = d / "brief.json"
    if not brief.exists():
        b = json.loads(json.dumps(BRIEF_TEMPLATE))
        b["name"] = a.name or a.slug
        b["pic_name"] = a.name or a.slug
        save_json(brief, b)
    print(f"folder : {d}")
    print(f"brief  : {brief}")
    print(f"drop Midjourney results in : {d / 'raw'}")
    print(f"drop user reference images in : {d / 'refs'}")


# --------------------------------------------------------------------------- lookup
def _walk(obj, path=""):
    if isinstance(obj, dict):
        for k, v in obj.items():
            yield from _walk(v, f"{path}.{k}" if path else k)
    elif isinstance(obj, list):
        for i, v in enumerate(obj):
            yield from _walk(v, f"{path}[{i}]")
    else:
        yield path, str(obj)


def _party_blocks(path):
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    comment, block = [], None
    in_comment = False
    for line in lines + ["=== END ==="]:
        s = line.strip()
        if s.startswith("==="):
            if block:
                yield block
            block = {"header": s, "comment": " ".join(comment)[:300], "fields": {}}
            comment = []
            continue
        if s.startswith("/*"):
            in_comment = True
            comment = []
        if in_comment:
            comment.append(s.strip("/* "))
            if s.endswith("*/"):
                in_comment = False
            continue
        if block and ":" in s and not s.startswith("-"):
            k, v = s.split(":", 1)
            block["fields"].setdefault(k.strip(), v.strip())


def cmd_lookup(a):
    needle = a.name.lower()
    word = re.compile(r"\b" + re.escape(a.name) + r"\b", re.I)
    print(f"== Story sources ({COMMAND_CENTER})")
    for fname in ("story.json", "ontology.json"):
        p = COMMAND_CENTER / fname
        if not p.exists():
            continue
        hits = [(k, v) for k, v in _walk(json.loads(p.read_text(encoding="utf-8-sig")))
                if needle in k.lower() or needle in v.lower()]
        for k, v in hits[:15]:
            print(f"  {fname}:{k} = {v[:200]}")
        if len(hits) > 15:
            print(f"  ... {len(hits) - 15} more in {fname}")

    print("== Trainers / battle partners in the ROM")
    found = 0
    for p in sorted((REPO / "src" / "data").glob("*.party")):
        for b in _party_blocks(p):
            if needle in b["header"].lower() or needle == b["fields"].get("Name", "").lower():
                f = b["fields"]
                print(f"  {p.name}: {b['header']}  Name={f.get('Name')} Class={f.get('Class')} Pic={f.get('Pic')}")
                if b["comment"]:
                    print(f"      note: {b['comment']}")
                found += 1
    if not found:
        print("  (none)")

    print("== Map scripts that mention the name (dialogue, labels)")
    maps = []
    for p in sorted((REPO / "data" / "maps").glob("*/scripts.*")):
        if p.suffix not in (".inc", ".pory"):
            continue
        lines = [ln.strip() for ln in p.read_text(encoding="utf-8", errors="replace").splitlines() if word.search(ln)]
        if lines:
            maps.append((p.parent.name, lines))
    for m, lines in maps[:15]:
        print(f"  {m} ({len(lines)} lines)")
        for ln in lines[:3]:
            print(f"      {ln[:160]}")
    if len(maps) > 15:
        print(f"  ... {len(maps) - 15} more maps")
    if not maps:
        print("  (none)")

    print("== Existing graphics")
    pics = [p.name for p in FRONT_PICS.glob(f"*{needle.replace(' ', '_')}*.png")]
    print("  front pics : " + (", ".join(pics) if pics else "(none)"))
    ev = REPO / "include" / "constants" / "event_objects.h"
    gfx = [ln.split()[1] for ln in ev.read_text(encoding="utf-8").splitlines()
           if ln.startswith("#define OBJ_EVENT_GFX_") and needle.replace(" ", "_") in ln.lower()] if ev.exists() else []
    print("  overworld  : " + (", ".join(gfx) if gfx else "(none)"))


# --------------------------------------------------------------------------- prompt rules
def load_rules():
    return load_json(RULES, {"terms": [], "notes": []})


def scrub(text, rules, warnings):
    for t in rules["terms"]:
        if t["action"] == "ok":
            continue
        pat = re.compile(re.escape(t["term"]), re.I)
        if pat.search(text):
            rep = t.get("with", "") if t["action"] == "replace" else ""
            text = pat.sub(rep, text)
            warnings.append(f"'{t['term']}' -> '{rep}' ({t.get('status', '?')}: {t.get('note', '')})")
    return re.sub(r"\s{2,}", " ", text).replace(" ,", ",").replace(" .", ".").strip()


def build_description(d):
    parts = []
    if d.get("age_build"):
        parts.append(f"The character is {d['age_build']}")
    if d.get("hair"):
        parts.append(f"with {d['hair']}")
    if d.get("outfit"):
        parts.append(f"wearing {d['outfit']}")
    s = ", ".join(parts) + "." if parts else ""
    if d.get("signature"):
        s += f" Key accessory: {d['signature']}."
    if d.get("silhouette_hook"):
        s += f" Instantly recognizable silhouette feature: {d['silhouette_hook']}."
    if d.get("expression"):
        s += f" {d['expression'][0].upper() + d['expression'][1:]} expression."
    if d.get("palette"):
        s += " Color scheme limited to " + ", ".join(d["palette"]) + ", plus skin tones, black outlines and white highlights."
    return s.strip()


def cmd_prompt(a):
    d = spike_dir(a.slug)
    brief = load_json(d / "brief.json", None)
    rules = load_rules()
    house = load_json(HOUSE, {"sref": [], "sw": 150})
    des = brief["design"]
    mj = {**BRIEF_TEMPLATE["mj"], **rules.get("defaults", {}), **{k: v for k, v in brief.get("mj", {}).items() if v not in ("", None, [])}}
    subject = des.get("subject") or brief["name"]
    body = " ".join(rules["template"]).format(
        subject=subject, description=build_description(des), pose=des.get("pose") or "neutral battle-ready pose")
    warnings = []
    body = scrub(body, rules, warnings)

    params = [f"--ar {mj['ar']}", f"--stylize {mj['stylize']}"]
    if mj.get("raw"):
        params.append("--raw")
    if mj.get("version"):
        params.append(f"--v {mj['version']}")
    sref = list(dict.fromkeys(list(brief.get("mj", {}).get("sref", [])) + ([] if a.no_house else house.get("sref", []))))
    if sref:
        params.append("--sref " + " ".join(sref))
        params.append(f"--sw {brief.get('mj', {}).get('sw') or house.get('sw', 150)}")
    if mj.get("oref"):
        if str(mj.get("version", "")).startswith("8"):
            warnings.append("--oref does not exist on V8; use the Edit model with the reference image instead")
        else:
            params += [f"--oref {mj['oref']}", f"--ow {mj['ow']}"]
    no = list(dict.fromkeys(rules.get("defaults", {}).get("no", []) + list(brief.get("mj", {}).get("no", []))))
    if no:
        params.append("--no " + ", ".join(no))
    if mj.get("extra"):
        params.append(mj["extra"])
    prompt = body + " " + " ".join(params)

    with open(d / "prompts.jsonl", "a", encoding="utf-8") as f:
        f.write(json.dumps({"time": now(), "type": "prompt", "prompt": prompt}) + "\n")
    print(prompt)
    for w in warnings:
        print(f"[scrubbed] {w}", file=sys.stderr)
    print(f"\n[saved to {d / 'prompts.jsonl'}]", file=sys.stderr)


def cmd_log(a):
    d = spike_dir(a.slug)
    with open(d / "prompts.jsonl", "a", encoding="utf-8") as f:
        f.write(json.dumps({"time": now(), "type": "result", "result": a.result, "note": a.note, "term": a.term}) + "\n")
    if a.result == "blocked" and a.term:
        _set_rule(a.term, "replace" if a.replace_with else "remove", a.replace_with, "confirmed-fail", a.note)
    print("logged")


def _set_rule(term, action, with_, status, note):
    rules = load_rules()
    for t in rules["terms"]:
        if t["term"].lower() == term.lower():
            t.update({"action": action, "with": with_ or "", "status": status, "note": note or t.get("note", "")})
            break
    else:
        rules["terms"].append({"term": term, "action": action, "with": with_ or "", "status": status, "note": note or ""})
    rules["terms"].sort(key=lambda t: -len(t["term"]))  # longest first so phrases win over single words
    save_json(RULES, rules)
    print(f"rule: {term} -> {action} {with_ or ''} [{status}]")


def cmd_rule(a):
    if a.action == "note":
        rules = load_rules()
        rules["notes"].append({"date": now()[:10], "note": a.term})
        save_json(RULES, rules)
        print("note added")
    else:
        _set_rule(a.term, a.action, a.with_, a.status, a.note)


def cmd_approve(a):
    d = spike_dir(a.slug)
    house = load_json(HOUSE, {"sref": [], "sw": 150, "approved": []})
    if a.url and a.url not in house["sref"]:
        house["sref"] = (house["sref"] + [a.url])[-a.keep:]
    house.setdefault("approved", []).append({"slug": a.slug, "url": a.url, "time": now()})
    save_json(HOUSE, house)
    with open(d / "prompts.jsonl", "a", encoding="utf-8") as f:
        f.write(json.dumps({"time": now(), "type": "approved", "url": a.url}) + "\n")
    print(f"house --sref now: {' '.join(house['sref']) or '(none)'}")


# --------------------------------------------------------------------------- fit
def newest_image(folder):
    imgs = [p for p in folder.iterdir() if p.suffix.lower() in IMG_EXT]
    if not imgs:
        sys.exit(f"No image in {folder}. Save the upscaled Midjourney image there first.")
    return max(imgs, key=lambda p: p.stat().st_mtime)


def remove_background(rgb, alpha, tol, bg_override, keep_all, pockets):
    from scipy import ndimage
    h, w, _ = rgb.shape
    bgc = None
    if alpha is not None and (alpha < 128).mean() > 0.02:
        fg = alpha >= 128
    else:
        if bg_override:
            bgc = np.array(bg_override, float)
        else:
            border = np.concatenate([rgb[0], rgb[-1], rgb[:, 0], rgb[:, -1]])
            bgc = np.median(border, axis=0)
        dist = np.sqrt(((rgb - bgc) ** 2).sum(-1))
        lab, n = ndimage.label(dist <= tol)
        edge = set(np.unique(np.concatenate([lab[0], lab[-1], lab[:, 0], lab[:, -1]]))) - {0}
        bg = np.isin(lab, list(edge))
        if n and pockets:
            # Enclosed background (e.g. gap between arm and body) that is nearly the exact bg color.
            ids = np.arange(1, n + 1)
            sizes = ndimage.sum(np.ones_like(dist), lab, ids)
            means = ndimage.mean(dist, lab, ids)
            min_px = max(20, h * w // 5000)
            pocket = [i for i, s, m in zip(ids, sizes, means) if i not in edge and s >= min_px and m <= tol * 0.35]
            bg |= np.isin(lab, pocket)
        fg = ~bg
    lab, n = ndimage.label(fg, structure=np.ones((3, 3)))
    if n > 1 and not keep_all:
        sizes = ndimage.sum(fg, lab, np.arange(1, n + 1))
        fg = np.isin(lab, [i + 1 for i, s in enumerate(sizes) if s >= sizes.max() * 0.05])
    return fg, bgc


def quantize_pixels(pix, k):
    """Median-cut a (N,3) uint8 array to <= k colors. Returns (palette (m,3), index per pixel)."""
    img = Image.fromarray(pix.reshape(-1, 1, 3).astype(np.uint8), "RGB")
    q = img.quantize(colors=k, method=Image.Quantize.MEDIANCUT, kmeans=3, dither=Image.Dither.NONE)
    idx = np.array(q).ravel()
    pal = np.array(q.getpalette()[: 3 * (idx.max() + 1)]).reshape(-1, 3)
    return pal, idx


def _lab(rgb):
    c = np.asarray(rgb, float) / 255
    c = np.where(c > 0.04045, ((c + 0.055) / 1.055) ** 2.4, c / 12.92)
    xyz = c @ np.array([[0.4124, 0.2126, 0.0193], [0.3576, 0.7152, 0.1192], [0.1805, 0.0722, 0.9505]])
    xyz /= [0.9505, 1.0, 1.089]
    f = np.where(xyz > 0.008856, np.cbrt(xyz), 7.787 * xyz + 16 / 116)
    return np.stack([116 * f[..., 1] - 16, 500 * (f[..., 0] - f[..., 1]), 200 * (f[..., 1] - f[..., 2])], -1)


def merge_colors(pal, idx, k):
    """Ward merge in Lab space: repeatedly fuse the two colors whose merge costs the least.
    Unlike median cut it keeps small but distinct hues (eyes, a red scarf next to skin)."""
    used, counts = np.unique(idx, return_counts=True)
    cols = [pal[u].astype(float) for u in used]
    n = [float(c) for c in counts]
    groups = [[int(u)] for u in used]
    while len(cols) > k:
        lab = _lab(np.array(cols))
        best, bi, bj = None, 0, 1
        for i in range(len(cols)):
            for j in range(i + 1, len(cols)):
                cost = n[i] * n[j] / (n[i] + n[j]) * ((lab[i] - lab[j]) ** 2).sum()
                if best is None or cost < best:
                    best, bi, bj = cost, i, j
        cols[bi] = (cols[bi] * n[bi] + cols[bj] * n[bj]) / (n[bi] + n[bj])
        n[bi] += n[bj]
        groups[bi] += groups[bj]
        del cols[bj], n[bj], groups[bj]
    remap = np.zeros(len(pal), int)
    for gi, g in enumerate(groups):
        remap[g] = gi
    return np.array(cols).round().astype(int), remap[idx]


def mode_downscale(idx, fg, th, tw, ncol, alpha_cut):
    """Each output pixel = the most common color of its source block (no blending, keeps pixel-art edges)."""
    H, W = idx.shape
    cell = (((np.arange(H) * th) // H)[:, None] * tw + ((np.arange(W) * tw) // W)[None, :]).ravel()
    fgf = fg.ravel()
    ncell = th * tw
    cover = np.bincount(cell, weights=fgf.astype(float), minlength=ncell) / np.maximum(np.bincount(cell, minlength=ncell), 1)
    counts = np.bincount(cell[fgf] * ncol + idx.ravel()[fgf], minlength=ncell * ncol).reshape(ncell, ncol)
    return np.where(cover >= alpha_cut, counts.argmax(1), -1).reshape(th, tw)


def edge_mask(opaque):
    p = np.pad(opaque, 1, constant_values=False)
    inner = p[:-2, 1:-1] & p[2:, 1:-1] & p[1:-1, :-2] & p[1:-1, 2:]
    return opaque & ~inner


def clean_orphans(ci):
    """Replace single pixels that differ from all 4 neighbours when 3+ neighbours agree."""
    out = ci.copy()
    h, w = ci.shape
    for y in range(1, h - 1):
        for x in range(1, w - 1):
            c = ci[y, x]
            if c < 0:
                continue
            nb = [ci[y - 1, x], ci[y + 1, x], ci[y, x - 1], ci[y, x + 1]]
            if -1 in nb or c in nb:
                continue
            vals, cnt = np.unique(nb, return_counts=True)
            if cnt.max() >= 3:
                out[y, x] = vals[cnt.argmax()]
    return out


def drop_islands(ci, min_px=3):
    from scipy import ndimage
    lab, n = ndimage.label(ci != -1, structure=np.ones((3, 3)))
    for i in range(1, n + 1):
        if (lab == i).sum() < min_px:
            ci[lab == i] = -1
    return ci


def order_palette(cols):
    """Emerald slot layout: skin ramp first (light->dark), then hue groups (light->dark), greys last."""
    def key(c):
        h, s, v = colorsys.rgb_to_hsv(*(x / 255 for x in c))
        skin = (h * 360 <= 45 or h * 360 >= 345) and 0.12 <= s <= 0.65 and v > 0.35
        if skin:
            return (0, 0, -lum(c))
        if s < 0.12:
            return (2, 0, -lum(c))
        return (1, int(h * 12), -lum(c))
    return sorted(cols, key=key)


def read_palette(path):
    p = Path(path)
    if p.suffix.lower() == ".pal":
        lines = p.read_text().split()
        n = int(lines[2])
        vals = list(map(int, lines[3:3 + 3 * n]))
        return [tuple(vals[i:i + 3]) for i in range(0, len(vals), 3)]
    im = Image.open(p)
    if im.mode != "P":
        sys.exit(f"{p} is not an indexed PNG")
    pal = im.getpalette()[:48]
    return [tuple(pal[i:i + 3]) for i in range(0, 48, 3)]


def build_sprite(src, a):
    im = Image.open(src).convert("RGBA")
    if a.pick:
        w, h = im.size
        i = a.pick - 1
        im = im.crop(((i % 2) * w // 2, (i // 2) * h // 2, (i % 2 + 1) * w // 2, (i // 2 + 1) * h // 2))
    if a.crop:
        x, y, w, h = map(int, a.crop.split(","))
        im = im.crop((x, y, x + w, y + h))
    if im.height > 1024:
        im = im.resize((round(im.width * 1024 / im.height), 1024), Image.Resampling.BOX)
    arr = np.array(im)
    rgb = arr[..., :3].astype(float)
    bg_override = tuple(map(int, a.bg.split(","))) if a.bg else None
    fg, bgc = remove_background(rgb, arr[..., 3], a.tol, bg_override, a.keep_all, not a.no_pockets)
    if not fg.any():
        sys.exit("Background removal left nothing. Lower --tol or pass --bg r,g,b.")
    ys, xs = np.nonzero(fg)
    y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    rgb, fg = rgb[y0:y1, x0:x1], fg[y0:y1, x0:x1]
    ch, cw = fg.shape

    scale = a.height / ch
    th, tw = a.height, max(1, round(cw * scale))
    if tw > CANVAS - 2:
        tw = CANVAS - 2
        th = max(1, round(ch * tw / cw))

    pal1, qi = quantize_pixels(rgb[fg], 48)
    idx = np.zeros(fg.shape, int)
    idx[fg] = qi
    small = mode_downscale(idx, fg, th, tw, len(pal1), a.alpha_cut)
    opaque = small >= 0
    small_rgb = pal1[np.clip(small, 0, None)]

    OUT = -2
    if a.palette:
        ref = read_palette(a.palette)
        refc = np.array(ref[1:16], float)
        d = ((small_rgb[opaque][:, None, :] - refc[None]) ** 2 * [0.3, 0.59, 0.11]).sum(-1)
        ci = np.full((th, tw), -1)
        ci[opaque] = d.argmin(1)
        cols = [tuple(c) for c in refc.astype(int)]
        outline_i = int(np.argmin([lum(c) for c in cols]))
        if a.outline == "black":
            ci[edge_mask(ci != -1)] = outline_i
        ci = drop_islands(ci if a.no_clean else clean_orphans(ci))
        return ci, [tuple(c) for c in ref[1:16]], (cw, ch, bgc), True

    pal2, qi2 = merge_colors(pal1, small[opaque], a.colors)
    snapped = [tuple(snap5(v) for v in c) for c in pal2]
    uniq = list(dict.fromkeys(snapped))
    remap = np.array([uniq.index(c) for c in snapped])
    ci = np.full((th, tw), -1)
    ci[opaque] = remap[qi2]
    for i, c in enumerate(uniq):
        if lum(c) < a.black_cut:
            ci[ci == i] = OUT
    if a.outline == "black":
        ci[edge_mask(ci != -1)] = OUT
    if not a.no_clean:
        ci = clean_orphans(ci)
    ci = drop_islands(ci)

    # Emerald layout (0-based here, +1 on write): 0-12 skin/material ramps, 13 white highlight, 14 outline black.
    used = sorted(set(ci[ci >= 0].tolist()))
    cols = [uniq[i] for i in used]
    lightest = max(cols, key=lum) if cols else None
    white = lightest if lightest is not None and lum(lightest) >= 215 else None
    others = order_palette([c for c in cols if c != white])
    if white is not None:
        slots = others[:13] + [(0, 0, 0)] * (13 - len(others[:13])) + [white]
    else:
        slots = others[:14] + [(0, 0, 0)] * (14 - len(others[:14]))
    slots.append((0, 0, 0))
    final = np.full((th, tw), -1)
    for i in used:
        c = uniq[i]
        s = slots.index(c) if c in slots[:14] else min(range(14), key=lambda k: sum((np.array(slots[k]) - c) ** 2))
        final[ci == i] = s
    final[ci == OUT] = 14
    return final, slots, (cw, ch, bgc), False


def place(ci, slots):
    th, tw = ci.shape
    canvas = np.zeros((CANVAS, CANVAS), np.uint8)
    x0 = (CANVAS - tw) // 2
    y0 = max(0, FEET_Y + 1 - th)
    region = canvas[y0:y0 + th, x0:x0 + tw]
    region[:] = np.where(ci[: region.shape[0]] >= 0, ci[: region.shape[0]] + 1, 0)
    img = Image.fromarray(canvas, "P")
    pal = [TRANSPARENT] + list(slots)[:15]
    pal += [(0, 0, 0)] * (16 - len(pal))
    img.putpalette([v for c in pal for v in c])
    return img


def to_rgba(p_img):
    a = np.array(p_img)
    pal = np.array(p_img.getpalette()[:48]).reshape(-1, 3)
    rgba = np.zeros(a.shape + (4,), np.uint8)
    rgba[..., :3] = pal[a]
    rgba[..., 3] = np.where(a == 0, 0, 255)
    return Image.fromarray(rgba, "RGBA")


def silhouette(rgba):
    a = np.array(rgba)
    a[..., :3] = 24
    return Image.fromarray(a, "RGBA")


def make_preview(sprite, path, label):
    cells = [(label, sprite)] + [(n, Image.open(FRONT_PICS / f"{n}.png")) for n in REFS if (FRONT_PICS / f"{n}.png").exists()]
    pad, lab_h = 12, 14
    col_w = CANVAS * 4 + pad
    rows = [4, 2, 1]
    height = sum(CANVAS * s + lab_h + pad for s in rows) + pad
    sheet = Image.new("RGBA", (pad + col_w * len(cells), height), (232, 240, 224, 255))
    draw = ImageDraw.Draw(sheet)
    y = pad
    for s in rows:
        for i, (name, img) in enumerate(cells):
            rgba = to_rgba(img)
            if s == 2:
                rgba = silhouette(rgba)
            x = pad + i * col_w
            draw.text((x, y), f"{name} {'silhouette ' if s == 2 else ''}{s}x".replace("  ", " "), fill=(40, 40, 40, 255))
            sheet.alpha_composite(rgba.resize((CANVAS * s, CANVAS * s), Image.Resampling.NEAREST), (x, y + lab_h))
            draw.line([(x, y + lab_h + (FEET_Y + 1) * s), (x + CANVAS * s, y + lab_h + (FEET_Y + 1) * s)], fill=(180, 120, 120, 255))
        y += CANVAS * s + lab_h + pad
    sheet.convert("RGB").save(path)


def sprite_stats(img):
    a = np.array(img)
    st = {"size": img.size, "mode": img.mode}
    if img.mode != "P":
        return st
    op = a != 0
    if not op.any():
        return st
    ys, xs = np.nonzero(op)
    pal = np.array(img.getpalette()[:48]).reshape(-1, 3)
    edge = edge_mask(op)
    st.update({
        "top": int(ys.min()), "feet": int(ys.max()), "left": int(xs.min()), "right": int(xs.max()),
        "height": int(ys.max() - ys.min() + 1), "width": int(xs.max() - xs.min() + 1),
        "colors": len(set(a[op].tolist())),
        "edge_dark": float(np.mean([lum(pal[v]) < 70 for v in a[edge]])),
        "max_index": int(a.max()),
        "slot0": tuple(int(v) for v in pal[0]),
        "non_5bit": sum(1 for c in pal for v in c if snap5(v) != v),
    })
    return st


def report(img):
    st = sprite_stats(img)
    errs, warns = [], []
    if st["size"] != (CANVAS, CANVAS):
        errs.append(f"size {st['size']} must be 64x64")
    if st["mode"] != "P":
        errs.append("must be an indexed (P mode) PNG")
        return st, errs, warns
    if "height" not in st:
        errs.append("sprite is empty")
        return st, errs, warns
    if st["max_index"] > 15:
        errs.append(f"uses palette index {st['max_index']}; only 0-15 exist in 4bpp")
    if st["slot0"] != TRANSPARENT:
        warns.append(f"slot 0 is {st['slot0']}, Emerald pics use {TRANSPARENT} (#73c5a4) as the transparent color")
    if st["non_5bit"]:
        warns.append(f"{st['non_5bit']} palette channels are not GBA 5-bit values (the build will round them)")
    if not 60 <= st["feet"] <= 63:
        warns.append(f"feet at y={st['feet']}; Emerald trainers stand on y=62 (range 60-63)")
    if not 45 <= st["height"] <= 63:
        warns.append(f"character height {st['height']}px; Emerald median 58 (90% are 45-63)")
    if st["left"] == 0 or st["right"] == CANVAS - 1:
        warns.append("touches the left/right edge; leave at least 1px margin")
    if st["edge_dark"] < 0.35:
        warns.append(f"only {st['edge_dark']:.0%} of the silhouette edge is dark; Emerald median {EMERALD['edge_dark']:.0%}, 95% are >=35% (add outline)")
    return st, errs, warns


def print_report(img, title):
    st, errs, warns = report(img)
    print(f"== {title}")
    if "height" in st:
        print(f"  body {st['width']}x{st['height']}px (Emerald median {EMERALD['width']}x{EMERALD['height']}), "
              f"top y={st['top']}, feet y={st['feet']}, colors {st['colors']}/15, dark edge {st['edge_dark']:.0%}")
    for e in errs:
        print(f"  ERROR: {e}")
    for w in warns:
        print(f"  warn : {w}")
    if not errs and not warns:
        print("  OK: fits Emerald trainer pic rules")
    return not errs


def cmd_fit(a):
    d = spike_dir(a.slug)
    src = Path(a.src) if a.src else newest_image(d / "raw")
    ci, slots, (cw, ch, bgc), ref = build_sprite(src, a)
    img = place(ci, slots)
    name = a.slug + (f"_{a.tag}" if a.tag else "")
    out = d / "out" / f"{name}.png"
    img.save(out)
    make_preview(img, d / "out" / f"{name}_preview.png", name)
    print(f"source : {src.name} -> character {cw}x{ch}px" + (f", background {tuple(int(v) for v in bgc)}" if bgc is not None else ", used alpha"))
    print(f"sprite : {out}")
    print(f"preview: {d / 'out' / (name + '_preview.png')}")
    print_report(img, "check")


def cmd_check(a):
    ok = True
    for p in a.png:
        ok &= print_report(Image.open(p), p)
    sys.exit(0 if ok else 1)


# --------------------------------------------------------------------------- insert
def cmd_insert(a):
    src = Path(a.png)
    img = Image.open(src)
    if not print_report(img, str(src)):
        sys.exit("Fix the errors above before inserting.")
    const, camel, snake = pic_names(a.pic_name)
    dest = FRONT_PICS / f"{snake}.png"
    h_const = REPO / "include" / "constants" / "trainers.h"
    h_gfx = REPO / "src" / "data" / "graphics" / "trainers.h"
    t_const = h_const.read_text(encoding="utf-8")
    t_gfx = h_gfx.read_text(encoding="utf-8")
    exists = re.search(rf"\b{const}\b", t_const) is not None

    if exists:
        if not a.replace:
            sys.exit(f"{const} already exists. Use --replace to overwrite only {dest.relative_to(REPO)}.")
        print(f"replace image only: {dest.relative_to(REPO)}")
        if a.write:
            shutil.copyfile(src, dest)
            print("written")
        else:
            print("(dry run; add --write)")
        return

    anchor_enum = "    TRAINER_PIC_COUNT,"
    anchor_decl = "static const u8 gTrainerBackPic_None[]"
    table = "const struct TrainerPicInfo gTrainerPicInfo[TRAINER_PIC_COUNT] ="
    for text, anchor, f in ((t_const, anchor_enum, h_const), (t_gfx, anchor_decl, h_gfx), (t_gfx, table, h_gfx)):
        if anchor not in text:
            sys.exit(f"Anchor not found in {f}: {anchor!r}. The file layout changed; edit by hand.")
    rel = f"graphics/trainers/front_pics/{snake}.png"
    decl = (f'const u32 gTrainerFrontPic_{camel}[] = INCGFX_U32("{rel}", ".4bpp.smol");\n'
            f'const u16 gTrainerPalette_{camel}[] = INCGFX_U16("{rel}", ".gbapal");\n\n')
    mug = f", {a.mugshot}" if a.mugshot else ""
    entry = (f"    [{const}] =\n    {{\n"
             f"        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{camel}, gTrainerPalette_{camel}{mug}),\n    }},\n")
    t_const2 = t_const.replace(anchor_enum, f"    {const},\n{anchor_enum}", 1)
    t_gfx2 = t_gfx.replace(anchor_decl, decl + anchor_decl, 1)
    start = t_gfx2.index(table)
    end = t_gfx2.index("\n};", start) + 1
    t_gfx2 = t_gfx2[:end] + entry + t_gfx2[end:]

    print(f"copy    {src} -> {dest.relative_to(REPO)}")
    print(f"enum    include/constants/trainers.h: + {const} (before TRAINER_PIC_COUNT)")
    print(f"decl    src/data/graphics/trainers.h: + gTrainerFrontPic_{camel}, gTrainerPalette_{camel}")
    print(f"table   src/data/graphics/trainers.h: + gTrainerPicInfo[{const}]")
    print(f"use in  src/data/trainers.party ->  Pic: {a.pic_name}")
    if not a.write:
        print("(dry run; add --write)")
        return
    if dest.exists() and not a.replace:
        sys.exit(f"{dest} exists; pass --replace to overwrite it.")
    shutil.copyfile(src, dest)
    h_const.write_text(t_const2, encoding="utf-8", newline="\n")
    h_gfx.write_text(t_gfx2, encoding="utf-8", newline="\n")
    print("written")


# --------------------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = ap.add_subparsers(dest="cmd", required=True)

    p = sp.add_parser("init", help="create sprite_spike/<slug>/ with brief.json, raw/, refs/, out/")
    p.add_argument("slug")
    p.add_argument("--name", help="display / Pic name, e.g. \"Mira\"")
    p.set_defaults(fn=cmd_init)

    p = sp.add_parser("lookup", help="what the story files and the ROM already say about a character")
    p.add_argument("name")
    p.set_defaults(fn=cmd_lookup)

    p = sp.add_parser("prompt", help="build the Midjourney prompt from brief.json + prompt_rules.json")
    p.add_argument("slug")
    p.add_argument("--no-house", action="store_true", help="skip the house --sref images")
    p.set_defaults(fn=cmd_prompt)

    p = sp.add_parser("log", help="record what Midjourney did with the last prompt")
    p.add_argument("slug")
    p.add_argument("--result", required=True, choices=["ok", "bad", "blocked"])
    p.add_argument("--note", default="")
    p.add_argument("--term", help="word that got the prompt blocked (adds a rule)")
    p.add_argument("--replace-with", help="safe replacement for --term")
    p.set_defaults(fn=cmd_log)

    p = sp.add_parser("rule", help="edit prompt_rules.json (term actions: replace/remove/ok, or 'note')")
    p.add_argument("action", choices=["replace", "remove", "ok", "note"])
    p.add_argument("term", help="the word/phrase (or the note text for 'note')")
    p.add_argument("--with", dest="with_", default="")
    p.add_argument("--status", default="confirmed-fail", choices=["suspected", "confirmed-fail", "confirmed-ok"])
    p.add_argument("--note", default="")
    p.set_defaults(fn=cmd_rule)

    p = sp.add_parser("approve", help="add an approved Midjourney image URL to the house --sref set")
    p.add_argument("slug")
    p.add_argument("--url", required=True)
    p.add_argument("--keep", type=int, default=4, help="max house sref images (default 4)")
    p.set_defaults(fn=cmd_approve)

    p = sp.add_parser("fit", help="Midjourney image -> 64x64 16-color trainer pic + preview")
    p.add_argument("slug")
    p.add_argument("--src", help="image path (default: newest file in raw/)")
    p.add_argument("--pick", type=int, choices=[1, 2, 3, 4], help="take one quadrant of a 2x2 grid image")
    p.add_argument("--crop", help="x,y,w,h crop before processing")
    p.add_argument("--height", type=int, default=56, help="character height in px (Emerald median 58)")
    p.add_argument("--colors", type=int, default=14, help="non-outline colors (max 14; slot 15 is black)")
    p.add_argument("--tol", type=float, default=40, help="background color tolerance")
    p.add_argument("--bg", help="background color r,g,b if auto-detect is wrong")
    p.add_argument("--alpha-cut", type=float, default=0.5, help="cell coverage needed to be opaque")
    p.add_argument("--black-cut", type=float, default=45, help="colors darker than this merge into outline black")
    p.add_argument("--outline", choices=["black", "none"], default="black")
    p.add_argument("--palette", help="map onto an existing palette (.png or .pal) for shared colors")
    p.add_argument("--keep-all", action="store_true", help="keep detached pieces, not just the main body")
    p.add_argument("--no-pockets", action="store_true", help="do not clear enclosed background pockets")
    p.add_argument("--no-clean", action="store_true", help="skip stray-pixel cleanup")
    p.add_argument("--tag", help="suffix for the output name, e.g. h52")
    p.set_defaults(fn=cmd_fit)

    p = sp.add_parser("check", help="validate PNG(s) against the Emerald trainer pic rules")
    p.add_argument("png", nargs="+")
    p.set_defaults(fn=cmd_check)

    p = sp.add_parser("insert", help="add the pic to the ROM (dry run unless --write)")
    p.add_argument("png")
    p.add_argument("pic_name", help="name used as 'Pic: <name>' in trainers.party, e.g. \"Mira\"")
    p.add_argument("--mugshot", help="x, y, rotation for the mugshot transition, e.g. \"0, 7, 0x188\"")
    p.add_argument("--replace", action="store_true", help="overwrite an existing pic's PNG")
    p.add_argument("--write", action="store_true")
    p.set_defaults(fn=cmd_insert)

    a = ap.parse_args()
    if getattr(a, "colors", 14) > 14:
        sys.exit("--colors max is 14 (16 slots = transparent + 14 + outline black)")
    a.fn(a)


if __name__ == "__main__":
    main()
