# CAD data and picture scripts

Data read from the Fusion files, the scripts that build the cage and place the fasteners, and the scripts that make the pictures of [ASSEMBLY.md](../ASSEMBLY.md).

```text
cad/
├── README.md
├── annotate_assembly.py
├── assembly_steps.json
├── build_cage.py
├── build_guide_shots.py
├── fasteners.json
├── fusion_guide_shots.py
├── guide_model.json
├── guide_shots.json
└── place_fasteners.py
```

## Data

| File Name | Highlights | Why it matters |
| --- | --- | --- |
| [fasteners.json](fasteners.json) | **131 fasteners.** One row each: kind, group, seat point, the direction it goes in. `counts` at the top | The fastener models get placed from it. *The arrows in the pictures too* |
| [assembly_steps.json](assembly_steps.json) | **`steps`** with their sub-steps, **`parts`**: the sub-step of every part, **`fasteners`**: the sub-step of every row of the list, **`per_step`** and **`inserts_per_part`**: the counts | Says which part and which screw belongs to which step. Written from `komorebi-box` version 65 on `2026-12-07` |
| [guide_model.json](guide_model.json) | **Every occurrence of `komorebi-box`** with its path, its component, its box in mm and whether it is switched on, 737 rows | The cameras and the arrows are fitted to these boxes |
| [guide_shots.json](guide_shots.json) | **One entry per picture:** what is visible, the camera, what is pulled apart, the marks. Written by `build_guide_shots.py` | *Do not edit by hand* |

## Scripts

| File Name | Highlights | Why it matters |
| --- | --- | --- |
| [build_cage.py](build_cage.py) | Builds the printed parts of `2026-11-23` in `komorebi-cage` | **Do not run it.** It is behind the cage, see [Fusion traps](../CAGE.md#fusion-traps) |
| [place_fasteners.py](place_fasteners.py) | Places the fastener models in `komorebi-box`, in the component **`Fasteners`** | Run it in the tab of `komorebi-box` after the link to the cage is on its latest version |
| [build_guide_shots.py](build_guide_shots.py) | **The steps as pictures:** which parts a step adds, what is pulled apart and how far, the labels, the view angle. `GRILL_SHOWN` says which front grill is shown. Writes [guide_shots.json](guide_shots.json) and stops if a moved part would show twice | The place to change a step, a label or a view angle |
| [fusion_guide_shots.py](fusion_guide_shots.py) | Fusion script for `komorebi-assembly-guide`. Takes the raw pictures, for an exploded one also `raw/<name>.actors.png` with only the moved parts and the key | The moved parts and the key are copies made for one picture, *no linked file is changed* |
| [annotate_assembly.py](annotate_assembly.py) | Cuts the pictures to size and draws numbers, arrows, rings and labels. Places each label beside the parts, never on them. Prints what is hidden behind something, where the mouse veil is, a label line that crosses another tablet, and a tablet that lies on a moved part or on a bought part named in that step. Needs Pillow and numpy | Run it again when a mark changed |

## Fusion file

**`komorebi-assembly-guide`,** in `smartProjector / prototyping`. It links `komorebi-box` and `Alan Wrench`. The key is parked 5 m away and switched off. Never save `komorebi-box` or `komorebi-cage` from here.

## Redo the pictures

1. **Update the links.** Get the latest `komorebi-cage` in `komorebi-box`, then the latest `komorebi-box` in `komorebi-assembly-guide`. Save each.
2. **If parts were added, moved or renamed,** write [guide_model.json](guide_model.json) again from `komorebi-box` (every `root.allOccurrences` with its box) and give the new parts a step in [assembly_steps.json](assembly_steps.json).
3. **Build the scenes.**

```bash
python3 build_guide_shots.py
```

4. **Take the pictures.** Open `komorebi-assembly-guide` and keep `komorebi-box` open in a second tab. Run `main()` of [fusion_guide_shots.py](fusion_guide_shots.py), a few steps at a time with `only`, for example `only=['assembly/s1-']`. The raw pictures land in `../assets/assembly/raw` and `../assets/parts/raw`.
5. **Draw the marks.** Pillow and numpy go into a venv, not into the system Python.

```bash
uv venv ~/guide-venv
uv pip install --python ~/guide-venv/bin/python pillow numpy
~/guide-venv/bin/python annotate_assembly.py --font-dir ~/fonts
```

6. **Read what it printed.** A line like `100 % 1 of 4 of "4x M2.5x5" hidden in ...` means a screw or a part is behind something in that view. Change the view angle in [build_guide_shots.py](build_guide_shots.py) and take that step again. A label anchored on a bought part can show up here even when it is in view, look at the picture.
7. **Look at every picture** before the commit.

> [!Note]
> **Font.** The script looks for CommitMono by name in `~/Library/Fonts`, `/Library/Fonts`, `~/.local/share/fonts`, `~/.fonts`, `~/fonts` and `/usr/share/fonts`, and in the folder given with `--font-dir`. Without it, it uses Menlo or DejaVu Sans Mono and prints a line saying so.

> [!Note]
> **Texts.** Every text sits on a white tablet with round ends. Two switches at the top of [annotate_assembly.py](annotate_assembly.py) change that: `TABLET = False` gives plain white letters, `TABLET_ROUND = False` gives sharp corners.

> [!Note]
> **Bought parts are never copied.** A moved copy loses the colours set on single faces, and putting them back is slow. So a bought part stays in place with an arrow, and the printed part it sits on is pulled away instead, like the floor in step 3.

## Traps

> [!Warning]
> **The file stays in perspective.** An orthographic camera set by script comes back as a perspective one, and the extents are ignored. So the pictures use a narrow perspective camera, `FOV` in [build_guide_shots.py](build_guide_shots.py), 0.15 rad from top to bottom. Set the angle first, then the eye: Fusion moves the eye when the angle changes. [annotate_assembly.py](annotate_assembly.py) projects with the same camera.

> [!Warning]
> **Heavy geometry tests freeze Fusion.** A sweep of about 200 boolean tests on temporary bodies hung Fusion on `2026-12-07` for minutes. Check an order from the boxes in [guide_model.json](guide_model.json) instead, and keep every script call short, a few steps at a time.

> [!Warning]
> **Glyphs.** A joint of the encoder drew a teal flag into the pictures. [fusion_guide_shots.py](fusion_guide_shots.py) switches off joints, joint origins, sketches, construction geometry and canvases in this file before the pictures. The linked files keep theirs.

> [!Warning]
> **The parked key.** With the perspective camera the key showed as a tiny key in the distance. It is switched off now, its copies are made from its bodies.

> [!Warning]
> **Mouse veil.** Keep the mouse off the Fusion browser while the pictures are taken. Fusion lights up the part under the mouse, and that veil lands in the picture. The script goes to the other open file and back before every picture, which clears it. `annotate_assembly.py` prints a line for a picture that still has it.

> [!Tip]
> **Hiding a part in this file marks the linked `komorebi-box` and `komorebi-cage` as changed.** If Fusion asks to save them when closing, discard.
