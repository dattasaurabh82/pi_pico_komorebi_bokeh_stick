# Enclosure

The printed open cage for the komorebi box: the YG300 projector, the Pico with its DVI sock, the controls and the light sensor.

Start with [CAGE.md](CAGE.md). It says where the work stands. How to build the cage is in [ASSEMBLY.md](ASSEMBLY.md).

```text
enclosure/
├── README.md
├── ASSEMBLY.md
├── CAGE.md
├── DESIGN_LANGUAGE.md
├── 3d-printing/
│   ├── 01 Cage floor plate.gcode
│   ├── 01 Cage floor plate.pdf
│   └── ...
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

## Print files

Ready to print G-code for the cage parts, and one plate sheet per file. They are in [3d-printing](3d-printing), made on `2026-12-08`.

- **One part per file,** flat on the bed, in the middle of it.
- **The numbers** are the ones of [What to print](ASSEMBLY.md#what-to-print).
- **Sliced with PrusaSlicer 2.9.7:** printer `Original Prusa MINI & MINI+ - Copy`, print `0.15mm QUALITY @MINI`, 25 % gyroid infill, 5 mm brim, filament `Prusament PLA`, nozzle 215, bed 60.
- **The plate sheets** are PDFs from [Plate Sheet](https://github.com/dattasaurabh82/plate_sheet): the whole bed, all details on. Supports show as dashed boxes, and the side column states how much filament they take.
- **No. 10 has no file.** `Cage: front grill`, the truss one, was hidden in `komorebi-cage` that day and could not be exported.

> [!Important]
> **Eight files have supports on.** PrusaSlicer added them with its automatic supports. The rule of this cage is flat on the bed with no supports, see [4. Print flat, no supports](DESIGN_LANGUAGE.md#4-print-flat-no-supports). The same parts were printed before with supports off.
>
> **Look at such a file in the G-code viewer before it goes to the printer.**

| No. | File Name | Highlights | Why it matters |
| :---: | --- | --- | --- |
| 01 | [01 Cage floor plate.gcode](3d-printing/01%20Cage%20floor%20plate.gcode)<br>[01 Cage floor plate.pdf](3d-printing/01%20Cage%20floor%20plate.pdf) | **On the bed:** underside, `-Y` in Fusion. **Height:** 12 mm. **Time:** 3h 46m. **Filament:** 37.69 g |  |
| 02 | [02 Cage floor plate port.gcode](3d-printing/02%20Cage%20floor%20plate%20port.gcode)<br>[02 Cage floor plate port.pdf](3d-printing/02%20Cage%20floor%20plate%20port.pdf) | **On the bed:** underside, `-Y` in Fusion. **Height:** 12 mm. **Time:** 2h 20m. **Filament:** 22.31 g |  |
| 03 | [03 Cage top plate.gcode](3d-printing/03%20Cage%20top%20plate.gcode)<br>[03 Cage top plate.pdf](3d-printing/03%20Cage%20top%20plate.pdf) | **On the bed:** top face, so upside down, `+Y` in Fusion. **Height:** 5 mm. **Time:** 3h 12m. **Filament:** 30.36 g |  |
| 04 | [04 Cage top plate port.gcode](3d-printing/04%20Cage%20top%20plate%20port.gcode)<br>[04 Cage top plate port.pdf](3d-printing/04%20Cage%20top%20plate%20port.pdf) | **On the bed:** top face, so upside down, `+Y` in Fusion. **Height:** 5 mm. **Time:** 1h 44m. **Filament:** 15.53 g |  |
| 05 | [05 Cage end frame.gcode](3d-printing/05%20Cage%20end%20frame.gcode)<br>[05 Cage end frame.pdf](3d-printing/05%20Cage%20end%20frame.pdf) | **On the bed:** outer face, `+X` in Fusion. **Height:** 14 mm. **Time:** 2h 48m. **Filament:** 24.59 g | *Supports on,* 159 mm of support filament |
| 06 | [06 Cage end frame port.gcode](3d-printing/06%20Cage%20end%20frame%20port.gcode)<br>[06 Cage end frame port.pdf](3d-printing/06%20Cage%20end%20frame%20port.pdf) | **On the bed:** outer face, `-X` in Fusion. **Height:** 14 mm. **Time:** 2h 57m. **Filament:** 24.61 g | *Supports on,* 289 mm of support filament |
| 07 | [07 Cage rear frame.gcode](3d-printing/07%20Cage%20rear%20frame.gcode)<br>[07 Cage rear frame.pdf](3d-printing/07%20Cage%20rear%20frame.pdf) | **On the bed:** outer face, `-Z` in Fusion. **Height:** 17 mm. **Time:** 2h 6m. **Filament:** 17.63 g | *Supports on,* 190 mm of support filament |
| 08 | [08 Cage rear frame port.gcode](3d-printing/08%20Cage%20rear%20frame%20port.gcode)<br>[08 Cage rear frame port.pdf](3d-printing/08%20Cage%20rear%20frame%20port.pdf) | **On the bed:** outer face, `-Z` in Fusion. **Height:** 17 mm. **Time:** 2h 47m. **Filament:** 23.91 g | *Supports on,* 277 mm of support filament |
| 09 | [09 Cage seam strap x2.gcode](3d-printing/09%20Cage%20seam%20strap%20x2.gcode)<br>[09 Cage seam strap x2.pdf](3d-printing/09%20Cage%20seam%20strap%20x2.pdf) | **On the bed:** `+Y` in Fusion. **Height:** 3 mm. **Time:** 6m. **Filament:** 0.61 g | *Print it twice* |
| 11 | [11 Cage front grill slots.gcode](3d-printing/11%20Cage%20front%20grill%20slots.gcode)<br>[11 Cage front grill slots.pdf](3d-printing/11%20Cage%20front%20grill%20slots.pdf) | **On the bed:** outer face, `+Z` in Fusion. **Height:** 13.2 mm. **Time:** 2h 49m. **Filament:** 24.62 g | *Supports on,* 128 mm of support filament |
| 12 | [12 Pico holder base.gcode](3d-printing/12%20Pico%20holder%20base.gcode)<br>[12 Pico holder base.pdf](3d-printing/12%20Pico%20holder%20base.pdf) | **On the bed:** `-Z` in Fusion. **Height:** 7.9 mm. **Time:** 35m. **Filament:** 4.37 g |  |
| 13 | [13 Buck converter holder tray.gcode](3d-printing/13%20Buck%20converter%20holder%20tray.gcode)<br>[13 Buck converter holder tray.pdf](3d-printing/13%20Buck%20converter%20holder%20tray.pdf) | **On the bed:** `-Y` in Fusion. **Height:** 11 mm. **Time:** 29m. **Filament:** 3.41 g |  |
| 14 | [14 Buck converter holder clamp bar.gcode](3d-printing/14%20Buck%20converter%20holder%20clamp%20bar.gcode)<br>[14 Buck converter holder clamp bar.pdf](3d-printing/14%20Buck%20converter%20holder%20clamp%20bar.pdf) | **On the bed:** `+Y` in Fusion. **Height:** 2.4 mm. **Time:** 4m. **Filament:** 0.44 g |  |
| 15 | [15 Terminal block holder clamp bar.gcode](3d-printing/15%20Terminal%20block%20holder%20clamp%20bar.gcode)<br>[15 Terminal block holder clamp bar.pdf](3d-printing/15%20Terminal%20block%20holder%20clamp%20bar.pdf) | **On the bed:** `+Y` in Fusion. **Height:** 6 mm. **Time:** 6m. **Filament:** 0.54 g |  |
| 16 | [16 Blower holder bracket.gcode](3d-printing/16%20Blower%20holder%20bracket.gcode)<br>[16 Blower holder bracket.pdf](3d-printing/16%20Blower%20holder%20bracket.pdf) | **On the bed:** wall face, `-X` in Fusion. **Height:** 32.2 mm. **Time:** 51m. **Filament:** 4.24 g | *Supports on,* 28 mm of support filament |
| 17 | [17 Blower holder clamp bar.gcode](3d-printing/17%20Blower%20holder%20clamp%20bar.gcode)<br>[17 Blower holder clamp bar.pdf](3d-printing/17%20Blower%20holder%20clamp%20bar.pdf) | **On the bed:** `+Y` in Fusion. **Height:** 5.4 mm. **Time:** 5m. **Filament:** 0.50 g |  |
| 18 | [18 Wago holder bracket.gcode](3d-printing/18%20Wago%20holder%20bracket.gcode)<br>[18 Wago holder bracket.pdf](3d-printing/18%20Wago%20holder%20bracket.pdf) | **On the bed:** wall face, `-X` in Fusion. **Height:** 9.4 mm. **Time:** 38m. **Filament:** 4.07 g | *Supports on,* 35 mm of support filament |
| 19 | [19 Wago holder clamp bar.gcode](3d-printing/19%20Wago%20holder%20clamp%20bar.gcode)<br>[19 Wago holder clamp bar.pdf](3d-printing/19%20Wago%20holder%20clamp%20bar.pdf) | **On the bed:** `+X` in Fusion. **Height:** 2.4 mm. **Time:** 4m. **Filament:** 0.46 g |  |
| 20 | [20 IR holder inner block.gcode](3d-printing/20%20IR%20holder%20inner%20block.gcode)<br>[20 IR holder inner block.pdf](3d-printing/20%20IR%20holder%20inner%20block.pdf) | **On the bed:** inner face, `+Z` in Fusion. **Height:** 7.8 mm. **Time:** 14m. **Filament:** 1.40 g |  |
| 21 | [21 IR holder outer cap.gcode](3d-printing/21%20IR%20holder%20outer%20cap.gcode)<br>[21 IR holder outer cap.pdf](3d-printing/21%20IR%20holder%20outer%20cap.pdf) | **On the bed:** wall face, `+Z` in Fusion. **Height:** 6.6 mm. **Time:** 12m. **Filament:** 1.08 g | *Supports on,* 32 mm of support filament |
| 22 | [22 Light sensor module plate.gcode](3d-printing/22%20Light%20sensor%20module%20plate.gcode)<br>[22 Light sensor module plate.pdf](3d-printing/22%20Light%20sensor%20module%20plate.pdf) | **On the bed:** `-Y` in Fusion. **Height:** 4 mm. **Time:** 31m. **Filament:** 4.78 g |  |

## Pictures

The pictures of [ASSEMBLY.md](ASSEMBLY.md) are in [assets/assembly](assets/assembly) and [assets/parts](assets/parts), from `2026-12-07`. Their raw screenshots are in `raw/` folders that are not in git.

Screenshots from `komorebi-box`, taken on `2026-11-25`. They get taken again when the cage changes.

Pictures 01 to 11 show the split cage with the front grill and the fasteners in place. For picture 05 the top plate and its screws are hidden, for pictures 07, 09 and 10 the projector too. Pictures 01, 03 and 08 hide the two Wagos, their clear housing shows through other parts in a saved picture. Picture 11 shows the slot style of the front grill in place of the truss one. Pictures 12 and 13 are from `2026-11-29` and show the IR holder, which the older ones do not have yet. Picture 07 also hides the blower and the two plugs.
