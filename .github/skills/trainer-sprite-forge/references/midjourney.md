# Midjourney guide for trainer sprites

Checked against docs.midjourney.com (Style Reference, Omni Reference, Version pages) in December
2026. Midjourney changes often: when a parameter errors out, record it with
`sprite_tool.py rule note "..."` and update this file.

## Parameters this skill uses

| Parameter | Value here | What it does / why |
|---|---|---|
| `--ar 2:3` | default | Portrait canvas: a standing full body fills it with little empty space. |
| `--stylize N` (`--s`) | **50** (range 0-1000, MJ default 100) | Low = follows the prompt literally, less painterly "concept art". Stay at 25-100. |
| `--raw` | on | Turns off Midjourney's default beautifying. V7+ shorthand for `--style raw`; use `--style raw` on V6. |
| `--sref URL [URL ...]` | house set + per character | **Style reference**: copies look (palette feel, line weight, shading) from images, *not* the subject. Works on V6, V7, V8. |
| `--sw N` | **150** (range 0-1000, default 100) | Style weight. 100-300 for sprites. Higher = closer to the reference look but more likely to copy its pose and colors too. |
| `--sv N` | leave unset | Style reference algorithm version. V7 default `--sv 6`; `--sv 4` is the older V7 model. Only try it if the sref stops working. |
| `--oref URL` | optional, **V7 only** | **Omni reference**: carries a specific *character/object* (face, outfit) into the image. One image only. Not available on V8; there you use the Edit model with up to 4 reference images. |
| `--ow N` | 100 (1-1000) | Omni weight. 100-400 to keep an outfit; very high values also copy the reference's style and pose. |
| `--no a, b, c` | from `prompt_rules.json` | Negative words. Never put a word that appears in your prose into `--no`. |
| `--v N` | unset (account default) | Set in `brief.json mj.version` only if a feature needs a specific version. |
| `--seed N` | optional, in `mj.extra` | Same seed + same prompt = similar composition; useful for small A/B tests. |
| `--chaos N` | optional, in `mj.extra` | Variety across the 4 grid images. Use 0-15 for sprites. |

Do not use: `--tile`, `--weird`, `--q` above default, `--cref` (V6-only predecessor of `--oref`).
V7 and V8 do not support `::` multi-prompt weights, so per-image sref weights (`URL::2`) do not work.

## Style reference strategy (`--sref` and `--sw`)

1. **Bootstrap (no house style yet):** generate from the template alone. Do 4-8 runs, pick the result
   that survives `fit` best (cleanest at 1x, best silhouette), not the one that looks prettiest at
   full size.
2. **Approve it:** `sprite_tool.py approve <slug> --url <Midjourney image URL>`. The URL goes into
   `sprite_spike/house_style.json`; every later `prompt` adds it as `--sref`. Keep 2-4 house images
   with different body types/genders (`--keep 4`) so the style carries over without cloning one
   character.
3. **Per character:** user reference images (step 1) can go in `brief.json mj.sref` to steer
   palette/mood, or in `mj.oref` (V7) when the *character itself* must be reproduced (for example an
   existing NPC getting a new sprite). Upload the image to Midjourney first and use its URL.
4. **Tuning:** result ignores the house look -> raise `--sw` to 250-400. Result copies the
   reference's pose or colors -> lower `--sw` to 75-125 or remove one house image.
5. Prefer the hack's own approved generations as `--sref`. Using official sprites as references makes
   copies, not new trainers.

## What to send back to the agent (the format the tool processes)

1. In Midjourney, **upscale one image** (U1-U4 / "Upscale (Subtle)") and download it as PNG or WEBP.
   If you only have the 2x2 grid, save it anyway and tell the agent which quadrant (1 = top-left,
   2 = top-right, 3 = bottom-left, 4 = bottom-right) -> `fit --pick N`.
2. Save it into `Command Center\sprite_spike\<slug>\raw\` (any filename; the newest file is used).
3. Paste the image URL (right-click > copy image address) into the chat if you like it, so it can be
   approved into the house `--sref`.
4. Say whether Midjourney **blocked** the prompt and which word you suspect; the agent logs it with
   `sprite_tool.py log <slug> --result blocked --term "<word>" --replace-with "<safe word>"`.

The image must show **one character, the whole body including shoes, on a flat light gray
background, no ground shadow**. Anything else costs cleanup time; regenerate rather than repair.

## Prompt anatomy (template in `prompt_rules.json`)

1. **Medium and era**: "full-body RPG trainer character sprite ... Game Boy Advance-era
   monster-catching RPG ... early 2000s handheld pixel-art games".
2. **The character** (from `brief.json design`): subject, age/build, hair, outfit, key accessory,
   silhouette hook, expression, 3-hue color scheme.
3. **Sprite rules**: proportions, compact readable silhouette, clustered pixels, limited palette,
   strong dark pixel outlines, cel shading, clean color separation.
4. **Pose**: upright, neutral battle-ready, facing forward, whole body, limbs separated.
5. **Readability**: recognizable small, simple clothing shapes, minimal detail, crisp edges.
6. **Isolation**: one character, centered, plain flat light gray background, no scenery/text/UI.
7. **Parameters**.

Keep the description concrete and visual (colors, shapes, garments). Leave out backstory words
("haunted by", "secretly"): Midjourney draws them as clutter.

## Blocked and risky words

Midjourney moderates some brand/IP names and refuses or derails prompts with them. The current list,
with each term's tested status, is `prompt_rules.json` (`terms`). `prompt` replaces them
automatically and prints `[scrubbed]` lines. Known risky groups:

- Franchise/brand names: Pokemon/Pokémon, Poke Ball, Nintendo, Game Freak, the game titles.
- Living artist names (Ken Sugimori): describe the style instead.
- Species names: describe the creature ("a small yellow electric mouse") or leave it out; held monsters
  add clutter anyway.

When a word is confirmed safe or unsafe, record it: `rule ok "<term>" --status confirmed-ok` or
`log ... --result blocked --term ...`. These rules are meant to grow as testing goes on.
