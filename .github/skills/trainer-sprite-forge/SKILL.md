---
name: trainer-sprite-forge
description: Create new trainer battle sprites (front pics) for this rom hack with Midjourney. Builds a character brief from the story files and the ROM, writes the Midjourney prompt (house --sref style, blocked-word rules), then turns the Midjourney image into a 64x64 16-color Emerald trainer pic, previews it next to real Emerald trainers and inserts it into the build. Use for any request to design, generate, redo, clean up, fit or insert a trainer sprite / trainer pic / character portrait, or to write or fix a Midjourney prompt for a character.
---

# Trainer Sprite Forge (Midjourney -> Emerald trainer pic)

Midjourney makes the art. Midjourney ignores sprite size, transparency and palette limits, so
`scripts/sprite_tool.py` (step 3) makes the image legal for the game. Do the steps in order.
Do not skip the user check-ins.

**Paths**
- Tool (run from the repo root): `uv run .github/skills/trainer-sprite-forge/scripts/sprite_tool.py <cmd>`
  (call it `$T` below; `uv` installs Pillow/numpy/scipy on first run. Python is
  `C:\Users\Rapheal\.local\bin\python3.14.exe`, managed by uv. Plain `python` is not on PATH.)
- Work folder for anything not in the repo yet: `C:\Users\Rapheal\Documents\PokeRedDe\Command Center\sprite_spike\<slug>\`
  (`brief.json`, `raw\` Midjourney images, `refs\` user images, `out\` results, `prompts.jsonl` log).
- Story sources: `Command Center\story.json`, `Command Center\ontology.json`.

**References (open only the section you need)**
- `references/art-style.md`: Emerald trainer art style, measured limits, palette layout, silhouette,
  outline and consistency rules, overworld notes, Midjourney failure fixes. Has a section index.
- `references/midjourney.md`: parameters (`--sref`, `--sw`, `--oref`, `--raw`, `--stylize`), the house
  style workflow, the return format, blocked words.
- `references/prompt_rules.json`: prompt template, default params, word replacement rules (the tool reads it).

## Hard limits (memorize)

64x64 indexed PNG, 16 slots: slot 0 transparent `#73c5a4`, at most 15 visible colors, slot 14 white,
slot 15 black outline, 5-bit color. Feet on y=62, body ~52-60 px tall, 1 px side margin. Compact
silhouette, 1 px black outer outline, at most 3 main hues besides skin, cel shading, no gradients.

## Step 1: Character brief

1. `$T init <slug> --name "<Pic name>"`: slug = lowercase_snake (`mira`, `ranger_tanglewood`).
   The Pic name becomes `TRAINER_PIC_<NAME>` and `Pic: <Pic name>` in `trainers.party`.
2. `$T lookup "<Name>"`: prints what `story.json`/`ontology.json` say, every trainer/partner entry
   (with the **Pic it borrows today**), map scripts that mention them, and existing graphics.
   Search for related names too (rival, team, gym).
3. If the user attached images, copy them to `refs\` and look at them (`view`). Note hair, outfit,
   colors and pose. They describe the character; they are not pixel sources.
4. Fill `brief.json`:
   - `story`, `in_rom_now` (from lookup: role, where they appear, current Pic), `status` new/existing.
   - `design.subject` ("a teenage girl wilderness scout"), `age_build`, `hair`, `outfit`
     (at most 3 garments), `palette` (at most 3 main hues), `signature` (one key accessory),
     `silhouette_hook` (the one shape that tells you who they are in black silhouette),
     `expression`, `pose` (default neutral battle-ready).
   - Check it against `art-style.md` sections 5, 6, 8 and 9. Cut extra detail now.
5. **Ask the user to confirm the brief.** Use one `ask_user` form for missing story facts and design
   choices. If the character already exists in the ROM, the design must match what the scripts say.

## Step 2: Midjourney prompt

1. `$T prompt <slug>` prints one line ready to paste into Midjourney and appends it to
   `prompts.jsonl`. `[scrubbed]` lines on stderr show blocked words it replaced. Use `--no-house` to
   leave out the house `--sref`.
2. Give the user the prompt in a code block, plus the return format from `midjourney.md` (upscale
   one image, save it in `raw\`, paste the image URL, report blocks).
3. Record each result:
   - blocked: `$T log <slug> --result blocked --term "<word>" --replace-with "<safe>"` (adds a rule).
   - wrong look: `$T log <slug> --result bad --note "<what went wrong>"`. Then change the brief or
     `mj` fields (`sw`, `stylize`, `no`, `extra`) and run `prompt` again.
   - a new finding about prompts: `$T rule note "<finding>"`; a word confirmed fine: `$T rule ok "<word>" --status confirmed-ok`.
4. Tuning: painterly/concept-art -> lower `mj.stylize` (25), raise `mj.sw`; wrong character ->
   simplify the description; cropped feet or scenery -> regenerate (never repair).

## Step 3: Fit to the game, check, insert

1. `$T fit <slug>` uses the newest image in `raw\`. Writes `out\<slug>.png` (final 64x64 pic) and
   `out\<slug>_preview.png`, and prints a check report.
   Options: `--pick 1-4` (2x2 grid), `--crop x,y,w,h`, `--height 52..60`, `--colors N` (max 14),
   `--tol` / `--bg r,g,b` (background), `--palette <png|pal>` (reuse an approved palette),
   `--outline none`, `--tag h52` (keep variants side by side).
2. **View the preview** (`view` the PNG). Row 1: 4x next to Emerald youngster/lass/hiker/cooltrainer_f;
   row 2: black silhouettes; row 3: real size. Judge:
   - silhouette readable and the hook visible at 1x; size and feet line match the references;
   - no holes in the body, no leftover background/shadow, face readable (eyes, skin separate from hair).
3. Fixes:

   | Problem | Fix |
   |---|---|
   | background pieces left / shadow under feet | raise `--tol` (60-80) or `--crop` |
   | holes in white/light clothing | lower `--tol` (25), `--no-pockets`, or `--bg` with the exact bg color |
   | too small / too big vs references | `--height` (Emerald median 58) |
   | mushy, too many tiny clusters | `--height` a few px lower, or `--colors 12` |
   | two areas merged into one color | `--colors 14`; else regenerate with more contrast |
   | prop or hair tip cut off | `--keep-all` |
   | design itself unreadable at 1x | back to step 1/2; do not hand-fix |

   Try 2-3 variants with `--tag`, show the user the best preview, and ask which one to keep.
4. Optional polish: the user may hand-edit `out\<slug>.png` (Aseprite/GraphicsGale, keep indexed
   mode). Then `$T check <png>` must print no ERROR.
5. **Insert (only after the user approves):** commit or stash first, then
   `$T insert <png> "<Pic name>"` (dry run, shows the 4 changes), then the same with `--write`.
   Redoing an existing custom pic: `--replace --write` overwrites the PNG only.
   Never overwrite a vanilla Emerald/FRLG pic.
6. Use it: set `Pic: <Pic name>` on the trainer/partner entries the user names (lookup listed them).
   Build from WSL: `wsl --cd /mnt/c/Users/Rapheal/Documents/PokeRedDe/rom-er-go -e bash -lc 'make -j4 > /tmp/log 2>&1; echo EXIT=$?; tail -n 20 /tmp/log'`.
   Report the build result. The user checks it in mGBA.
7. House style: if the user likes the Midjourney image, `$T approve <slug> --url <image URL>`. Later
   prompts then carry the look via `--sref`.

## Rules

- Keep unapproved art in `sprite_spike`; the repo only gets approved, `check`-clean pics.
- Front pics only. Overworld sprites are drawn by hand (`art-style.md` section 10); give the user
  the approved colors and silhouette hook for that.
- Never put franchise, company, game-title or artist names in a prompt; `prompt_rules.json` is the
  source of truth and grows with testing.
- If a `sprite_tool.py` anchor error appears in `insert`, the header layout changed: show the user
  and edit by hand following `art-style.md` section 1.

## When finished (sessions started from Command Center)

If `Command Center\skill-switch-log.json` has an open session (`ended: null`) for this skill, fill in
`ended`, `summary`, `filesCreated`, `filesModified`, then run
`uv run "C:\Users\Rapheal\Documents\PokeRedDe\Command Center\sync_dashboard.py"`.
