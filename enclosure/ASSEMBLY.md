# Building the cage

Everything needed to build the komorebi box in one place: what to print, which fasteners and tools, where the inserts go, and every step up to the closed cage. Wiring is not in it.

Read from the Fusion files `komorebi-box` version 65 and `komorebi-cage` version 30 on `2026-12-07`. The order is a proposal, checked in the model only, not tried on the real parts yet.

<img src="assets/assembly/hero.png" alt="The finished cage with the projector, seen from the front and the port end" width="720">

- [What to print](#what-to-print): 22 shapes, 23 pieces
- [Fasteners](#fasteners): 7 types, 131 pieces
- [Tools](#tools): what the pictures show and what else is needed
- [How to read the pictures](#how-to-read-the-pictures): before, exploded, after, and the rings
- [Inserts](#inserts): where the 68 inserts go
- [The steps](#the-steps): nine steps, from the bench to the modules
- [Notes on the order](#notes-on-the-order)
- [Open](#open)

How the cage was designed is in [CAGE.md](CAGE.md). How the pictures are made is in [cad/README.md](cad/README.md).

Directions as in the model: +Z is the lens side, the front. -Z is the rear, where the controls are. -X is the port end, where the plugs go into the projector.

---

## What to print

**22 shapes, 23 pieces.** The seam strap is printed twice. Only one of the two front grills goes on. All of them are printed, as of `2026-12-07`.

| No. | Picture | Part | Fusion component | Pieces | Size | Printed |
| :---: | :---: | --- | --- | :---: | --- | :---: |
| 1 | <img src="assets/parts/p01-floor-plate.png" alt="Floor plate" width="240"> | Floor plate | `Cage: floor plate` | 1 | 110.1 x 119.8 x 12 | ✅ |
| 2 | <img src="assets/parts/p02-floor-plate-port.png" alt="Floor plate, port" width="240"> | Floor plate, port | `Cage: floor plate, port` | 1 | 59.8 x 119.8 x 12 | ✅ |
| 3 | <img src="assets/parts/p03-top-plate.png" alt="Top plate" width="240"> | Top plate | `Cage: top plate` | 1 | 110.1 x 119.8 x 5 | ✅ |
| 4 | <img src="assets/parts/p04-top-plate-port.png" alt="Top plate, port" width="240"> | Top plate, port | `Cage: top plate, port` | 1 | 59.8 x 119.8 x 5 | ✅ |
| 5 | <img src="assets/parts/p05-end-frame.png" alt="End frame" width="240"> | End frame | `Cage: end frame` | 1 | 120 x 61 x 14 | ✅ |
| 6 | <img src="assets/parts/p06-end-frame-port.png" alt="End frame, port" width="240"> | End frame, port | `Cage: end frame, port` | 1 | 120 x 61 x 14 | ✅ |
| 7 | <img src="assets/parts/p07-rear-frame.png" alt="Rear frame" width="240"> | Rear frame | `Cage: rear frame` | 1 | 77.4 x 61 x 17 | ✅ |
| 8 | <img src="assets/parts/p08-rear-frame-port.png" alt="Rear frame, port" width="240"> | Rear frame, port | `Cage: rear frame, port` | 1 | 100.9 x 61 x 17 | ✅ |
| 9 | <img src="assets/parts/p09-seam-strap.png" alt="Seam strap" width="240"> | Seam strap | `Cage: seam strap` | 2 | 19 x 8 x 3 | ✅ |
| 10 | <img src="assets/parts/p10-front-grill.png" alt="Front grill, truss bays" width="240"> | Front grill, truss bays | `Cage: front grill` | 1 | 113.1 x 67 x 13.2 | ✅ |
| 11 | <img src="assets/parts/p11-front-grill-slots.png" alt="Front grill, slots" width="240"> | Front grill, slots | `Cage: front grill, slots` | 1 | 113.1 x 67 x 13.2 | ✅ |
| 12 | <img src="assets/parts/p12-pico-holder.png" alt="Pico holder" width="240"> | Pico holder | `Pico holder: base` | 1 | 61.5 x 25.8 x 7.9 | ✅ |
| 13 | <img src="assets/parts/p13-buck-converter-tray.png" alt="Buck tray" width="240"> | Buck tray | `Buck converter holder: tray` | 1 | 43.8 x 21.1 x 11 | ✅ |
| 14 | <img src="assets/parts/p14-buck-converter-clamp-bar.png" alt="Buck clamp bar" width="240"> | Buck clamp bar | `Buck converter holder: clamp bar` | 1 | 22.7 x 7.1 x 2.4 | ✅ |
| 15 | <img src="assets/parts/p15-terminal-block-clamp-bar.png" alt="Terminal block clamp bar" width="240"> | Terminal block clamp bar | `Terminal block holder: clamp bar` | 1 | 14 x 8.2 x 6 | ✅ |
| 16 | <img src="assets/parts/p16-blower-bracket.png" alt="Blower bracket" width="240"> | Blower bracket | `Blower holder: bracket` | 1 | 39.7 x 29.8 x 32.2 | ✅ |
| 17 | <img src="assets/parts/p17-blower-clamp-bar.png" alt="Blower clamp bar" width="240"> | Blower clamp bar | `Blower holder: clamp bar` | 1 | 13.5 x 9 x 5.4 | ✅ |
| 18 | <img src="assets/parts/p18-wago-bracket.png" alt="Wago bracket" width="240"> | Wago bracket | `Wago holder: bracket` | 1 | 49.1 x 33.4 x 9.4 | ✅ |
| 19 | <img src="assets/parts/p19-wago-clamp-bar.png" alt="Wago clamp bar" width="240"> | Wago clamp bar | `Wago holder: clamp bar` | 1 | 20.2 x 7 x 2.4 | ✅ |
| 20 | <img src="assets/parts/p20-ir-inner-block.png" alt="IR inner block" width="240"> | IR inner block | `IR holder: inner block` | 1 | 31.4 x 8.2 x 7.8 | ✅ |
| 21 | <img src="assets/parts/p21-ir-outer-cap.png" alt="IR outer cap" width="240"> | IR outer cap | `IR holder: outer cap` | 1 | 24 x 13 x 6.6 | ✅ |
| 22 | <img src="assets/parts/p22-light-sensor-plate.png" alt="Sensor module plate" width="240"> | Sensor module plate | `Light sensor module: plate` | 1 | 44 x 44 x 4 | ✅ |

- **Sizes in mm,** from [CAGE.md](CAGE.md#printed-parts). How each part lies on the bed is there too.
- **Two front grills, one place.** Both mount the same way. The pictures show the slot style, the one switched on in `komorebi-box`.
- **The tripod adapter is not in the list.** It is the part `Bottom Adapter for Magic Arm Nut`, printed and tested before.
- **G-code and plate sheets** for these parts are in [3d-printing](3d-printing). The list is in [README.md](README.md#print-files), the file numbers are the numbers of this table.

---

## Fasteners

**7 types, 131 pieces: 63 screws and 68 inserts.** No nuts, except the ones that come with the encoder, the button and the DC socket.

| Picture | Fastener | All | Step 1 | Step 2 | Step 3 | Step 4 | Step 5 | Step 6 | Step 7 | Step 8 | Step 9 |
| :---: | --- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| <img src="assets/parts/f1-m3x8.png" alt="M3 x 8" width="90"> | M3 x 8, cap head | 48 | 5 | 2 | 8 | | 3 | 5 | 15 | 8 | 2 |
| <img src="assets/parts/f2-m3x12.png" alt="M3 x 12" width="90"> | M3 x 12, cap head | 4 | 2 | | | | | | | | 2 |
| <img src="assets/parts/f3-m3x6.png" alt="M3 x 6" width="90"> | M3 x 6, cap head | 6 | | 2 | | | | | | | 4 |
| <img src="assets/parts/f4-m2.5x5.png" alt="M2.5 x 5" width="90"> | M2.5 x 5, cap head | 4 | 4 | | | | | | | | |
| | 1/4-20 x 10, camera screw | 1 | | | | 1 | | | | | |
| <img src="assets/parts/f5-insert-m3.png" alt="M3 insert" width="90"> | Heat-set insert M3, 4.0 hole | 64 | | | | | | | | | |
| <img src="assets/parts/f6-insert-m2.5.png" alt="M2.5 insert" width="90"> | Heat-set insert M2.5, 4.0 hole | 4 | | | | | | | | | |
| | **Screws per step** | **63** | 11 | 4 | 8 | 1 | 3 | 5 | 15 | 8 | 8 |

- **The inserts have no step.** They all go in first, see [Inserts](#inserts).
- **The camera screw has no model.** It goes through the floor into the projector's own tripod thread.
- **Every single position** is in [cad/fasteners.json](cad/fasteners.json), and which one belongs to which step in [cad/assembly_steps.json](cad/assembly_steps.json).

---

## Tools

- **Hex key, 2.5 mm.** For all M3 cap head screws. The pictures show the model `Alan Wrench`, scaled down to look like this key.
- **Hex key, 2 mm.** For the four M2.5 screws of the Pico.
- **A tool for the camera screw,** to fit its head: a coin, a flat screwdriver or a hex key.
- **A spanner or pliers** for the nuts of the encoder, the button and the DC socket.
- **Soldering iron with insert tips** for the heat-set inserts. It is not in the pictures.

---

## How to read the pictures

Every step has three pictures from the same place.

- **Before.** How it looks when the step starts. Rings mark the inserts or holes that the screws of this step go into.
- **Exploded.** The parts of this step pulled apart, along the way they go in. A number in a circle with a name marks each thing in the order it goes on. The number stands beside the thing with a thin line to it, so it covers nothing. Thin dashed arrows show the way: for a part from the face that meets its seat to the seat, for a screw from its tip to its hole. The key is held off a screw, with a dashed line to it. It has no number.
- **After.** The step done.

Two more rules:

- **Bought parts stay in their place.** The projector, the Pico, the blower, the Wagos and the other bought parts are not pulled out. An arrow shows the way they go in. Where they sit on a printed part, the printed part is pulled away instead.
- **Rings come in two kinds.** A solid ring: the insert goes in from the face you see. A dashed ring: it goes in from the far side.

---

## Inserts

Put all 68 inserts in first. After that every step is only screws. 64 are M3, four are M2.5 in the posts of the Pico holder. The insert sits flush with the mouth of its hole.

<img src="assets/assembly/i-end-frames.png" alt="Inserts of the two end frames" width="440"> <img src="assets/assembly/i-rear.png" alt="Inserts of the two rear frames, the Pico holder and the IR block, seen from inside" width="440">

<img src="assets/assembly/i-floor-plates.png" alt="Inserts of the two floor plates" width="440"> <img src="assets/assembly/i-top-plates.png" alt="Inserts of the two top plates" width="440">

<img src="assets/assembly/i-holders.png" alt="Inserts of the buck tray, the blower bracket and the Wago bracket" width="440">

| Part | Inserts |
| --- | :---: |
| End frame | 6 |
| End frame, port | 11 |
| Rear frame | 6 |
| Rear frame, port | 8 |
| Floor plate | 9 |
| Floor plate, port | 5 |
| Top plate | 9 |
| Top plate, port | 3 |
| Pico holder | 2 M3, 4 M2.5 |
| IR inner block | 2 |
| Buck tray | 1 |
| Blower bracket | 1 |
| Wago bracket | 1 |
| **All** | **68** |

> [!Note]
> **The M2.5 insert hole is 4.0 mm in the model.** Try it on a test piece before the Pico holder gets its inserts, see [CAGE.md](CAGE.md#fasteners).

---

## The steps

The cage is built on the floor. The rear frames and the port end frame are made ready on the bench first.

### Step 1: On the bench

Make the two rear frames and the port end frame ready. They go into the cage in step 3 and step 5.

#### 1.1 Pico and rear frame

Screw the Pico onto the posts of the holder, then the holder onto the inside of the rear frame. The DVI sock goes through the window of the frame. Plug the hat onto the Pico after its screws, it covers two of them.

Screws: 4 x M2.5 x 5, 2 x M3 x 8

<img src="assets/assembly/s1-pico-before.png" alt="1.1 Pico and rear frame, before" width="290"> <img src="assets/assembly/s1-pico-exploded.png" alt="1.1 Pico and rear frame, exploded" width="290"> <img src="assets/assembly/s1-pico-after.png" alt="1.1 Pico and rear frame, after" width="290">

#### 1.2 Controls and IR holder

Put the encoder, the button and the DC socket into the port rear frame, each with its own nut. Then clamp the IR holder through its slot: the cap with the receiver outside, the block with the LED inside. Put the knob on last.

Screws: 2 x M3 x 12

<img src="assets/assembly/s1-controls-before.png" alt="1.2 controls and IR holder, before" width="290"> <img src="assets/assembly/s1-controls-exploded.png" alt="1.2 controls and IR holder, exploded" width="290"> <img src="assets/assembly/s1-controls-after.png" alt="1.2 controls and IR holder, after" width="290">

#### 1.3 Blower on the port end frame

Screw the blower bracket onto the bottom flange of the port end frame. Lay the blower on its rails, front edge under the lip, and hold it with the clamp bar.

Screws: 3 x M3 x 8

<img src="assets/assembly/s1-blower-before.png" alt="1.3 blower on the port end frame, before" width="290"> <img src="assets/assembly/s1-blower-exploded.png" alt="1.3 blower on the port end frame, exploded" width="290"> <img src="assets/assembly/s1-blower-after.png" alt="1.3 blower on the port end frame, after" width="290">

### Step 2: Floor

Lay the two floor plates side by side, inserts up. Join them with the seam strap from below. Screw the buck tray onto the port floor plate from above.

Screws: 2 x M3 x 8, 2 x M3 x 6

<img src="assets/assembly/s2-floor-before.png" alt="Step 2 floor, before" width="290"> <img src="assets/assembly/s2-floor-exploded.png" alt="Step 2 floor, exploded" width="290"> <img src="assets/assembly/s2-floor-after.png" alt="Step 2 floor, after" width="290">

### Step 3: Frames onto the floor

Stand the two rear frames and the end frame on the floor. Screw them on from below, through the floor into the bottom flanges. The two holes at the bay port stay empty, the sensor module takes them in step 9.

Screws: 8 x M3 x 8

<img src="assets/assembly/s3-frames-before.png" alt="Step 3 frames onto the floor, before" width="290"> <img src="assets/assembly/s3-frames-exploded.png" alt="Step 3 frames onto the floor, exploded" width="290"> <img src="assets/assembly/s3-frames-after.png" alt="Step 3 frames onto the floor, after" width="290">

### Step 4: Projector

Slide the projector in from the front, onto its feet, up to the rear lip. Plug the HDMI plug and the DC plug adapter into its ports. Screw the camera screw through the floor into its tripod thread.

Screws: 1 x 1/4-20 x 10

<img src="assets/assembly/s4-projector-before.png" alt="Step 4 projector, before" width="290"> <img src="assets/assembly/s4-projector-exploded.png" alt="Step 4 projector, exploded" width="290"> <img src="assets/assembly/s4-projector-after.png" alt="Step 4 projector, after" width="290">

### Step 5: Port end frame

Slide the port end frame with the blower on from the side. The blower passes under the DC plug. Screw it on from below.

Screws: 3 x M3 x 8

<img src="assets/assembly/s5-port-end-before.png" alt="Step 5 port end frame, before" width="290"> <img src="assets/assembly/s5-port-end-exploded.png" alt="Step 5 port end frame, exploded" width="290"> <img src="assets/assembly/s5-port-end-after.png" alt="Step 5 port end frame, after" width="290">

### Step 6: Port bay

#### 6.1 Terminal block

Set the terminal block on the floor, four-wire end to the rear. Hold it with the terminal clamp bar. Its screw ends up under the Wagos, so it goes in first.

Screws: 1 x M3 x 8

<img src="assets/assembly/s6-terminal-before.png" alt="6.1 terminal block, before" width="290"> <img src="assets/assembly/s6-terminal-exploded.png" alt="6.1 terminal block, exploded" width="290"> <img src="assets/assembly/s6-terminal-after.png" alt="6.1 terminal block, after" width="290">

#### 6.2 Wagos

Screw the Wago bracket onto the bottom flange. Put the two Wagos into it, levers to the bay, and hold them with the Wago clamp bar.

Screws: 3 x M3 x 8

<img src="assets/assembly/s6-wago-before.png" alt="6.2 Wagos, before" width="290"> <img src="assets/assembly/s6-wago-exploded.png" alt="6.2 Wagos, exploded" width="290"> <img src="assets/assembly/s6-wago-after.png" alt="6.2 Wagos, after" width="290">

#### 6.3 Buck converter

Lay the buck converter on the rails of its tray, front edge under the lip. Hold the rear edge with the clamp bar.

Screws: 1 x M3 x 8

<img src="assets/assembly/s6-buck-before.png" alt="6.3 buck converter, before" width="290"> <img src="assets/assembly/s6-buck-exploded.png" alt="6.3 buck converter, exploded" width="290"> <img src="assets/assembly/s6-buck-after.png" alt="6.3 buck converter, after" width="290">

### Step 7: Top

Lay the two top plates on the frames and screw them on from above. Join them with the second seam strap.

Screws: 15 x M3 x 8

<img src="assets/assembly/s7-top-before.png" alt="Step 7 top, before" width="290"> <img src="assets/assembly/s7-top-exploded.png" alt="Step 7 top, exploded" width="290"> <img src="assets/assembly/s7-top-after.png" alt="Step 7 top, after" width="290">

### Step 8: Front grill

Push the grill on from the front, its lips over the plates. Four screws from above, four from below. The truss grill mounts the same way.

Screws: 8 x M3 x 8

<img src="assets/assembly/s8-grill-before.png" alt="Step 8 front grill, before" width="290"> <img src="assets/assembly/s8-grill-exploded.png" alt="Step 8 front grill, exploded" width="290"> <img src="assets/assembly/s8-grill-after.png" alt="Step 8 front grill, after" width="290">

### Step 9: Modules

Put the light sensor into the bay port, dome out, and hold it with the sensor plate. Screw the tripod adapter onto the projector port. Both fit the top ports too, if the cage hangs.

Screws: 2 x M3 x 8, 2 x M3 x 12, 4 x M3 x 6

<img src="assets/assembly/s9-modules-before.png" alt="Step 9 modules, before" width="290"> <img src="assets/assembly/s9-modules-exploded.png" alt="Step 9 modules, exploded" width="290"> <img src="assets/assembly/s9-modules-after.png" alt="Step 9 modules, after" width="290">

---

## Notes on the order

- **The projector goes in from the front, not from above.** From above, its focus lever hits the top flange of the end frame.
- **The DC plug goes in before the port end frame.** With the frame on, the plug cannot be pulled straight into the jack, the frame is in the way after 3 mm.
- **So the blower goes onto the port end frame on the bench.** The bracket screws sit right under the DC plug. Once the plug is in, they cannot be reached from above.
- **The terminal block goes in before the Wagos.** The screw of its clamp bar is under them.
- **The Pico hat goes on after the four Pico screws.** It covers two of them.
- **Put the grill on before the cage gets tilted.** Without it nothing stops the projector at the front.

---

## Open

- [ ] **Try the order on the printed parts.** It is checked in the model only.
- [ ] **Port end frame with the blower past the DC plug.** In the model the blower clears the plug by about 2 mm. Not tried.
- [ ] **Pick the front grill,** truss bays or slots. Then take the other one out of this page.
- [ ] **Head of the camera screw.** No model, so the tool for it is not known.
