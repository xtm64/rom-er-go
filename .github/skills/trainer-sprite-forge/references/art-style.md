# Art style and technical constraints: Emerald trainer sprites

Research index for the trainer-sprite-forge skill. Section numbers are referenced from `SKILL.md`.
Measured numbers come from the 92 Emerald front pics in `graphics/trainers/front_pics/` (FRLG and
RS copies excluded), measured with `sprite_tool.py check`.

| # | Topic | Use it in |
|---|---|---|
| 1 | Hard technical limits | step 3 (fit/check), insert |
| 2 | Measured Emerald numbers | step 3 targets, reviewing a preview |
| 3 | The palette layout every Emerald trainer shares | step 2 color choice, step 3 |
| 4 | Look and feel of the battle art | step 1 design, step 2 prompt |
| 5 | Silhouette and readability rules | step 1 design, reviewing a preview |
| 6 | Color discipline (GBA color separation) | step 1 palette, step 2 |
| 7 | Outlines | step 2, step 3 `--outline` |
| 8 | Consistency: making trainers belong to one game | every step |
| 9 | Occupation cues | step 1 |
| 10 | Overworld sprite aesthetic (reference only) | design hand-off |
| 11 | Midjourney failure modes and the fix | step 3 |

## 1. Hard technical limits (the build rejects or breaks on these)

- **Canvas 64x64 px**, one frame. Front pics only; back pics exist only for player-type characters.
- **4bpp indexed PNG: 16 palette slots.** Slot 0 is transparent and is never drawn, so a sprite has
  **at most 15 visible colors**.
- **Slot 0 color = `#73c5a4` (115,197,164)** in every Emerald pic. Only its index matters to the
  hardware, but keep it so the files match the rest of the folder and editors show the same mint.
- **15-bit color (5 bits per channel).** gbagfx keeps `value >> 3`, so 8-bit values closer than 8
  apart merge into one in game. `sprite_tool.py` snaps colors the same way and `check` flags others.
- **No partial transparency, no anti-aliasing to the background.** A pixel is either a palette color
  or transparent. Soft edges from Midjourney turn into a halo of muddy colors unless removed.
- **The palette is embedded in the PNG** for new pics. The build reads it with
  `INCGFX_U16("graphics/trainers/front_pics/<name>.png", ".gbapal")`. FRLG pics use a separate
  `.pal`; new pics do not need one.
- **Registration** (done by `insert`): `TRAINER_PIC_<NAME>` before `TRAINER_PIC_COUNT` in
  `include/constants/trainers.h`, a pic + palette declaration and a `gTrainerPicInfo` entry in
  `src/data/graphics/trainers.h`. `trainers.party` then uses `Pic: <Name>`; trainerproc upper-cases
  it and turns spaces into `_`.
- **Mugshot** (Elite Four style transition) is optional: `TRAINER_FRONT_PIC(pic, pal, x, y, rotation)`;
  `insert --mugshot "0, 7, 0x188"`.

## 2. Measured Emerald numbers

| Measure | min | median | max | Notes |
|---|---|---|---|---|
| Body height (px) | 40 | **58** | 64 | 90% are 45-63. `fit --height` defaults to 56. |
| Body width (px) | 23 | **41** | 62 | Wide only for big builds, props or poses. |
| Top of head (y) | 0 | 4 | 21 | Hats and hair may touch y=0. |
| Feet (bottom row, y) | 51 | **62** | 63 | Feet on y=62 lines trainers up on the battle platform. `fit` does this. |
| Left / right margin | 1 / 1 | 12 / 11 | | Leave 1 px free at the sides. |
| Visible colors | 4 | **15** | 15 | Emerald uses the full budget. |
| Silhouette edge that is dark | | **61%** | | 95% of pics are >= 35%. The rest is selective outlining (section 7). |
| Darkest color | | `#000000` | | Slot 15 is pure black in almost every pic. |

Hand-checkable references: `youngster.png`, `lass.png`, `hiker.png`, `cooltrainer_f.png` (these four
appear in every `fit` preview).

## 3. The palette layout every Emerald trainer shares

Emerald trainer palettes are laid out the same way. Keeping it makes sprites feel like one set and
makes later hand edits in a palette editor predictable:

| Slot | Contents | Typical Emerald values |
|---|---|---|
| 0 | transparent | `#73c5a4` |
| 1-4 | skin ramp, light to dark (4th is the warm dark used for skin outlines and nostrils) | `#ffdecd #e6b494 #d59473 #7b5a52` |
| 5-13 | 2-3 materials, 2-4 tones each (hair, top, bottom, accent) | |
| 14 | white: eye shine, highlights, white cloth | `#ffffff` |
| 15 | black: outline, pupils, darkest folds | `#000000` |

`fit` writes this order: skin-like colors first (light to dark), then hue groups (light to dark),
greys, lightest color in 14, black in 15. `fit --palette <existing.png|.pal>` maps onto an existing
palette instead (shared skin ramp, or a matching duo like a Team grunt pair).

## 4. Look and feel of the battle art

Gen III trainer pics are pixel translations of the official illustrations (Ken Sugimori's art
direction): clean lines, flat colors and simple shading. Never put the artist's name in a prompt;
describe the qualities instead:

- **Full body, standing, 3/4 to frontal view**, often a slight turn toward the player's side. The
  pose shows personality (pointing, throwing a ball, hands on hips, holding a prop) but stays compact.
- **Proportions:** about 4.5-5.5 heads tall for adults, 3.5-4.5 for kids. The head, hands and feet are
  slightly enlarged so the face and gesture read at 64 px.
- **Faces are minimal:** eyes 2-3 px tall with a white shine pixel, a 1-2 px mouth, eyebrows only
  when they carry the expression.
- **Cel shading:** each material gets base + shadow + (sometimes) highlight + dark. Light comes from the
  upper left/front, so shadows fall on the right and under the chin, arms and hem.
- **Almost no dithering, no gradients, no texture noise.** Pattern detail (plaid, logos) is suggested
  with 2-3 pixels, not drawn.
- **Clusters, not single pixels:** color areas are solid clusters; stray single pixels ("pillow
  shading", "jaggies") are what amateur sprites look like. `fit` removes orphan pixels.

## 5. Silhouette and readability rules (the 1x and black-silhouette rows of the preview)

1. **The black silhouette alone must tell you the role.** Hiker = round body + backpack + stick;
   Lass = skirt flare + pointing arm. Pick one **silhouette hook** per character (hat brim, backpack,
   long coat, staff, big hair, a held Pokemon) and put it in the brief.
2. **Negative space:** arms and legs are separated from the torso by background or a gap of at least
   1 px. A sprite with arms glued to the body reads as a blob.
3. **No thin protrusions under 2 px** (straps, antennae, thin weapons) unless they are the hook; they
   vanish or turn into a broken black line at 64 px.
4. **Fewer, bigger shapes:** at most 3 clothing pieces plus 1 accessory. Drop belts, pockets, zips,
   jewelry, text, emblems and layered collars unless one of them is the hook.
5. **Read it at 1x.** If you cannot tell gender, age and job from the 1x row next to the Emerald
   references, simplify the design and generate again. Do not try to fix detail by hand.
6. **Value contrast between neighboring areas** (hair vs face, top vs bottom): if two areas merge in
   greyscale, change one hue's lightness in the brief.

## 6. Color discipline (GBA-like color separation)

- Budget: **skin 3-4 + 2-3 materials x 3 tones + white + black = 15.** In the brief choose **at
  most 3 main hues** besides skin; that is what `design.palette` is for.
- **Ramps:** each material gets base, shadow, (highlight) shades. Shift hue slightly: shadows cooler and more
  saturated, highlights warmer. Never use grey to darken a color.
- **Saturated but not neon.** Emerald colors are bright, mid-saturation hues that sit well on the battle
  backgrounds. Avoid pastel washes and photo-real browns.
- **Reuse ramps across materials** when colors are close (boots and belt share brown), which frees slots.
- **No two colors within ~8 of each other per channel**; they become the same GBA color.

## 7. Outlines

- Emerald uses a **black outer outline** on most of the silhouette (median 61% of edge pixels) and
  **selective outlining** (a darker shade of the area color instead of black) on lit edges, skin and
  hair. Interior lines (between arm and torso, folds) are dark shades, often black.
- `fit --outline black` (default) draws a 1 px black outline on the whole outer edge, inside the
  silhouette. That is the bold classic look the project wants. Selective outlines are a hand-polish
  step afterwards, not something to ask Midjourney for.
- Outline thickness is **1 px**, never 2. Midjourney's thick lines get thinned by the downscale.

## 8. Consistency: making trainers belong to one game

Trainers with completely different jobs still look like one cast when these are the same:

| Keep identical | How the skill enforces it |
|---|---|
| Framing: feet on y=62, height ~52-60, centered | `fit` places every sprite the same way |
| Palette budget and slot layout | `fit` writes the section 3 layout; `check` |
| Outline rule (1 px black outer) | `fit --outline black` |
| Lighting from the upper left/front, cel shading, no gradients | prompt template |
| Detail density (3 clothing pieces + 1 accessory) | brief + section 5 |
| Pose energy: neutral battle-ready, facing the player | `design.pose` default |
| Rendering style between generations | house `--sref` set (`approve`), see midjourney.md |
| Shared skin ramp for the same skin tone | `fit --palette` onto an approved sprite |

Region flavor for this hack (story.json): US-inspired region, national parks, Appalachian mountains,
modern towns next to protected wilderness. Trainer wardrobe should come from that world: rangers, park
volunteers, hikers, anglers, lumber workers, ranch hands, campus students, small-town professionals.

## 9. Occupation cues (one prop + one clothing signal)

| Role | Clothing signal | Prop / hook |
|---|---|---|
| Ranger / scout | field vest, campaign hat | binoculars, radio, capture styler |
| Hiker | heavy boots, rolled sleeves | big backpack, walking stick |
| Lumberjack / pioneer | flannel, suspenders | axe on shoulder, hard hat |
| Angler | waders, bucket hat | rod over shoulder |
| Scientist / lab | lab coat | clipboard, goggles on forehead |
| Contest / performer | bold single-color outfit | ribbon, baton, microphone |
| Rich kid | blazer, shorts | ball held up, smug pose |
| Grunt / villain | uniform with one strong color block | hood or cap, mask |

## 10. Overworld sprite aesthetic (reference only; `fit` does not make these)

- Overworld NPCs are **16x32 frames, 9 per sheet (144x32)**: face down, up, left x (stand, step 1,
  step 2); right is the left frames mirrored. Files: `graphics/object_events/pics/people/*.png`.
- They are about 2 heads tall (chibi), use **shared NPC palettes** (`graphics/object_events/palettes/`),
  so their colors must come from an existing NPC palette, and use 1-2 px features only.
- Midjourney cannot keep 9 frames consistent at this size. Draw the overworld by hand (or adapt an
  existing NPC) using the approved battle sprite's hair/outfit colors as the reference. Battle and
  overworld must agree on hair color, outfit main color and the silhouette hook.

## 11. Midjourney failure modes and the fix

| Midjourney does | Why it breaks the sprite | Fix |
|---|---|---|
| Fake pixels of uneven size, not on a grid | Jaggies and doubled lines after downscale | `fit` mode-downscale; try `--height 52/56/60` and keep the cleanest |
| Hundreds of colors, gradients | Over the 15-color budget | `fit` Ward merge to `--colors` (max 14 + black) |
| Soft/anti-aliased edges, halo | Muddy fringe | Background flood fill + `--alpha-cut`, black outline pass |
| Cast shadow, ground, scenery | Shadow becomes part of the body | `--no cast shadow, scenery`; raise `--tol`; `--crop` |
| 2x2 grid saved instead of one image | Four characters | Save the upscaled single image, or `fit --pick 1-4` |
| Cropped feet or head | Can't stand on y=62 | Generate again; prompt says "entire body visible from head to shoes" |
| White clothing on a white background | Body gets eaten by the flood fill | Background must be light **gray**; `--bg r,g,b`, `--no-pockets` |
| Painterly concept-art look | Not a sprite | lower `--stylize`, `--raw`, add/raise house `--sref`; never go above `--stylize 100` |
| Too much detail | Unreadable at 1x | Simplify the brief (section 5), not the pixels |
