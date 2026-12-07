# Enclosure

The printed open cage for the komorebi box: the YG300 projector, the Pico with its DVI sock, the controls and the light sensor.

Start with [CAGE.md](CAGE.md). It says where the work stands. How to build the cage is in [ASSEMBLY.md](ASSEMBLY.md).

```text
enclosure/
├── README.md
├── ASSEMBLY.md
├── CAGE.md
├── DESIGN_LANGUAGE.md
├── assets/
│   ├── assembly/
│   ├── parts/
│   ├── cage-01-front-right.png
│   ├── cage-02-rear-left.png
│   ├── cage-03-underside.png
│   ├── cage-04-top.png
│   ├── cage-05-bay-without-top-plate.png
│   ├── cage-06-port-end.png
│   ├── cage-07-buck-tray.png
│   ├── cage-08-front-grill.png
│   ├── cage-09-blower.png
│   ├── cage-10-wago-holder.png
│   ├── cage-11-front-grill-slots.png
│   ├── cage-12-ir-holder-outside.png
│   ├── cage-13-ir-holder-inside.png
│   └── doscher/
└── cad/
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

> [!Important]
> **`assets/doscher` is private.** It holds 32 reference images by Jay Doscher for [DESIGN_LANGUAGE.md](DESIGN_LANGUAGE.md). It is in `.gitignore` and must not be published.

## Follow in this order

1. **[CAGE.md](CAGE.md), [Steps](CAGE.md#steps):** where the work stands and what comes next.
2. **[CAGE.md](CAGE.md), [Rules for this cage](CAGE.md#rules-for-this-cage):** what Saurabh asked for.
3. **[DESIGN_LANGUAGE.md](DESIGN_LANGUAGE.md), [Our rules](DESIGN_LANGUAGE.md#our-rules):** how a part has to look and print. Read it before changing a part.
4. **[CAGE.md](CAGE.md), [Numbers](CAGE.md#numbers) and [Printed parts](CAGE.md#printed-parts):** the sizes, the seams, the front grill, the side panels, the blower, the Wago holder, the IR holder.
5. **[cad/build_cage.py](cad/build_cage.py):** do not run it now. It is behind the cage since `2026-11-25`, see [Fusion traps](CAGE.md#fusion-traps). Changes go onto the bodies in `komorebi-cage`, then save.
6. **`komorebi-box` in Fusion:** get the latest version of `komorebi-cage`.
7. **[cad/fasteners.json](cad/fasteners.json), then [cad/place_fasteners.py](cad/place_fasteners.py):** add the rows for new fasteners, run the script in the tab of `komorebi-box`, save.
8. **[CAGE.md](CAGE.md), [Checks](CAGE.md#checks) and [Fusion traps](CAGE.md#fusion-traps):** run the interference check, mind the traps.
9. **[CAGE.md](CAGE.md), [Fasteners](CAGE.md#fasteners):** the counts for the shopping list. They come from [cad/fasteners.json](cad/fasteners.json).
10. **[assets](assets), then the docs:** take the thirteen pictures again, update the numbers and the log in [CAGE.md](CAGE.md).
11. **[ASSEMBLY.md](ASSEMBLY.md):** after a change of the cage, redo its pictures as [cad/README.md](cad/README.md#redo-the-pictures) says, then its counts.

## Documents

| File Name | Highlights | Why it matters |
| --- | --- | --- |
| [CAGE.md](CAGE.md) | **Steps**, the rules for this cage, the numbers, what goes inside, the printed parts with their **seams**, the **front grill**, the **side panels** and the **blower**, **fasteners** with the total count, the four reviews, open points, what to **print again**, the log | The resume point. *Read it first* |
| [ASSEMBLY.md](ASSEMBLY.md) | **The build guide:** what to print, the fasteners per step, the tools, the **insert maps**, nine steps with three pictures each, notes on the order | *The order is a proposal, not tried on the real parts yet* |
| [DESIGN_LANGUAGE.md](DESIGN_LANGUAGE.md) | The design language of this cage, on its own: the **reference** with its images, where we differ, **our rules** for structure, the look, printed parts, fasteners and Fusion, the sources | Read it before modelling |

## CAD

| File Name | Highlights | Why it matters |
| --- | --- | --- |
| [cad/README.md](cad/README.md) | Index of the CAD folder, **how to redo the pictures** and the Fusion traps of the picture scripts | Read it before taking pictures |
| [cad/build_cage.py](cad/build_cage.py) | Builds the 13 printed parts of `2026-11-23` in the Fusion file `komorebi-cage`. All numbers in the **`P`** table at the top. The cage has 22 parts now | **Do not run it as it is.** It is behind the cage, see [Fusion traps](CAGE.md#fusion-traps). *A run would undo the work of `2026-11-25`* |
| [cad/place_fasteners.py](cad/place_fasteners.py) | Places the fastener models in `komorebi-box`, in the component **`Fasteners`**. 130 copies of six models | Run it in the tab of `komorebi-box` after the link to the cage is on its latest version. *It can run again and again* |
| [cad/assembly_steps.json](cad/assembly_steps.json) | **Step and sub-step** of every part and every fastener row, counts per step and inserts per part | The counts in [ASSEMBLY.md](ASSEMBLY.md) come from it |
| [cad/guide_model.json](cad/guide_model.json) | **Every occurrence of `komorebi-box`** with its box, 737 rows, version 65 | The cameras and arrows of the pictures are fitted to it |
| [cad/build_guide_shots.py](cad/build_guide_shots.py) | **The pictures as data:** steps, moves, labels, view angles. Writes [cad/guide_shots.json](cad/guide_shots.json) | The place to change a picture |
| [cad/fusion_guide_shots.py](cad/fusion_guide_shots.py) | Takes the raw pictures in the Fusion file `komorebi-assembly-guide` | Run it from Fusion, a few steps at a time |
| [cad/annotate_assembly.py](cad/annotate_assembly.py) | Cuts the pictures and draws the marks. Needs Pillow and numpy | Run it after the raw pictures |
| [cad/fasteners.json](cad/fasteners.json) | **131 fasteners.** One row each: kind, group, seat point, the direction it goes in. `counts` at the top | Written by the build script on `2026-11-23`, the rows since then added by hand. The fastener models get placed from it |

## Pictures

The pictures of [ASSEMBLY.md](ASSEMBLY.md) are in [assets/assembly](assets/assembly) and [assets/parts](assets/parts), from `2026-12-07`. Their raw screenshots are in `raw/` folders that are not in git.

Screenshots from `komorebi-box`, taken on `2026-11-25`. They get taken again when the cage changes.

Pictures 01 to 11 show the split cage with the front grill and the fasteners in place. For picture 05 the top plate and its screws are hidden, for pictures 07, 09 and 10 the projector too. Pictures 01, 03 and 08 hide the two Wagos, their clear housing shows through other parts in a saved picture. Picture 11 shows the slot style of the front grill in place of the truss one. Pictures 12 and 13 are from `2026-11-29` and show the IR holder, which the older ones do not have yet. Picture 07 also hides the blower and the two plugs.
