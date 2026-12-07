#!/usr/bin/env python3
"""Write guide_shots.json: every picture of ASSEMBLY.md.

    python3 build_guide_shots.py

The pictures are taken in the Fusion file komorebi-assembly-guide, which
links komorebi-box and the hex key `Alan Wrench`. A step has three
pictures from one camera: before, exploded and after.

    before    rings on the inserts or holes the screws of this step go into
    exploded  the parts of the step pulled apart along the way they go in,
              the screws pulled out along their axes, the hex key held off
              one screw with a dashed line to it
    after     the step done

Picture rules: numbers and names stand beside the parts, never on them,
annotate_assembly.py finds the place. Arrows are thin and dashed, from
the face of a part that meets its seat to that seat, and from the tip of
a screw to its hole. The key has no name and no number. It is scaled so
it looks like the key that fits the screw.

This file is the place to change a step, a label or a view angle. Lengths
in mm, in the coordinates of komorebi-box.

Reads guide_model.json (every occurrence of komorebi-box with its box),
fasteners.json and assembly_steps.json.
"""
import json
import math
import os

HERE = os.path.dirname(os.path.abspath(__file__))
load = lambda name: json.load(open(os.path.join(HERE, name)))
MODEL = {r[0][1:]: r for r in load('guide_model.json')}
ROWS = load('fasteners.json')['fasteners']
STEPS = load('assembly_steps.json')
SUB = STEPS['parts']
FSUB = {f['row']: f for f in STEPS['fasteners']}
SCENES = []
FOV = 0.15   # radians, top to bottom of a picture. Fusion keeps this file in perspective, so a narrow one
UP, DOWN = (0, 1, 0), (0, -1, 0)
CAGE = 'komorebi-cage:1/'
GRILL, GRILL_SLOTS = CAGE + 'Cage: front grill:1', CAGE + 'Cage: front grill, slots:1'

# the kind in fasteners.json and the model of its copies in the component Fasteners of komorebi-box
COPY = {'M3 insert': 'M3 heat-set insert, 4.0 hole', 'M2.5 insert': 'M2.5 heat-set insert, 4.0 hole',
        'M3 x 8': 'M3 x 8 cap head', 'M3 x 12': 'M3 x 12 cap head', 'M3 x 6': 'M3 x 6 cap head', 'M2.5 x 5': 'M2.5 x 5 cap head'}
# the hex key model is 4 mm across. Scaled about its tip it looks like the key for the screw.
KEY_SCALE = {'M3': 0.625, 'M2.5': 0.5}


def box(path): return MODEL[path][2]
def mid(b): return [(b[0] + b[3]) / 2, (b[1] + b[4]) / 2, (b[2] + b[5]) / 2]
def union(boxes): return [min(b[i] for b in boxes) for i in range(3)] + [max(b[i] for b in boxes) for i in range(3, 6)]
def corners(b): return [[b[i], b[j], b[k]] for i in (0, 3) for j in (1, 4) for k in (2, 5)]
def shift(p, d, t): return [round(p[i] + d[i] * t, 3) for i in range(3)]
def times(d, t): return [round(c * t, 3) for c in d]
def neg(d): return [-c for c in d]
def moved(b, m): return [b[i] + m[i % 3] for i in range(6)]
def inside(p, b, slack=1.5): return all(b[i] - slack <= p[i] <= b[i + 3] + slack for i in range(3))
def view(az, el): a, e = math.radians(az), math.radians(el); return [math.cos(e) * math.cos(a), math.sin(e), math.cos(e) * math.sin(a)]


def occ_of(i):
    """The copy in the component Fasteners that row i of fasteners.json stands for."""
    r = ROWS[i]
    hits = [p for p, m in MODEL.items() if p.startswith('Fasteners:1/') and m[1] == COPY[r['kind']] and inside(r['seat'], m[2], 0.6)]
    assert len(hits) == 1, (i, r, hits)
    return hits[0]


def rows_of(pred): return [i for i, f in FSUB.items() if pred(f)]
def in_sub(*subs): return [p for p, s in SUB.items() if s in subs]
def inserts_in(parts): return [occ_of(i) for i in rows_of(lambda f: 'into_part' in f and CAGE + f['into_part'] in parts)]


def camera(points, az, el, px=(1000, 750), margin=1.3):
    """Camera that looks from az, el and just holds all the points. Narrow perspective, see FOV.
    az 0 looks from +X, az 90 from +Z (the lens side), el from above."""
    d = view(az, el)
    n = math.hypot(d[0], d[2])
    right = [d[2] / n, 0, -d[0] / n]
    up = [-d[0] * d[1] / n, n, -d[1] * d[2] / n]
    dot = lambda u, v: sum(u[i] * v[i] for i in range(3))
    xs, ys = [dot(p, right) for p in points], [dot(p, up) for p in points]
    c = [sum(p[i] for p in points) / len(points) for i in range(3)]
    sx, sy = (min(xs) + max(xs)) / 2 - dot(c, right), (min(ys) + max(ys)) / 2 - dot(c, up)
    target = [round(c[i] + right[i] * sx + up[i] * sy, 2) for i in range(3)]
    width = max(max(xs) - min(xs), (max(ys) - min(ys)) * px[0] / px[1]) * margin
    return {'target': target, 'az': az, 'el': el, 'width': round(max(width, 40), 1), 'px': list(px), 'fov': FOV}


def arrows(pts): return {'t': 'arrows', 'pts': pts}
def label(n, text, anchors): return {'t': 'label', 'n': n, 'text': text, 'at': anchors}
def rings(points, r=2.6, under=()):
    """Rings on inserts or holes. under: the ones whose mouth faces away from the camera, drawn dashed."""
    m = {'t': 'rings', 'at': list(points), 'r': r}
    if any(under):
        m['under'] = [bool(u) for u in under]
    return m


def faces_away(row, az, el):
    """True if the mouth of the hole of this row of fasteners.json faces away from the camera."""
    return sum(-ROWS[row]['into'][i] * view(az, el)[i] for i in range(3)) < -0.05


def mark_points(marks):
    pts = []
    for m in marks:
        pts += [p for pr in m['pts'] for p in pr] if m['t'] == 'arrows' else m['at']
    return pts


def scene(file, show, cam, marks=(), hide=(), actors=()):
    s = {'file': file, 'show': sorted(set(show)), 'marks': list(marks)}
    s.update(cam)
    for key, value in (('hide', sorted(set(hide))), ('actors', list(actors))):
        if value:
            s[key] = value
    SCENES.append(s)


def face_point(b, d, near, az):
    """A point on the face of box b that meets its seat when the box moves back against d. It lies near
    the reference point, on the side toward the camera, so the guide line starts at an edge that is seen."""
    c = (math.cos(math.radians(az)), 0.0, math.sin(math.radians(az)))
    p = []
    for i in range(3):
        if abs(d[i]) > 0.5:
            p.append(b[i] if d[i] > 0 else b[i + 3])
        else:
            lo, hi = b[i] + 1.5, b[i + 3] - 1.5
            p.append(min(max(near[i] + c[i] * 400, lo), hi) if lo < hi else (b[i] + b[i + 3]) / 2)
    return p


def add(u, v): return [round(u[i] + v[i], 3) for i in range(3)]


def part(paths, d, lift, n, text, az, near=None, rides=(), face=None, seat=(0, 0, 0), arrow=True):
    """A part, or a few that go on together, pulled off its seat along d by lift.
    seat: how far the seat itself is moved in this picture, the part moves with it as well.
    face: the box whose face meets the seat, if that is not the box of the whole part."""
    b = face or union([box(p) for p in paths])
    p = face_point(b, d, near or mid(b), az)
    m = add(times(d, lift), seat)
    return dict(items=[(x, m) for x in list(paths) + list(rides)],
                lines=[[add(shift(p, d, lift - 1), seat), add(shift(p, d, 1.5), seat)]] if arrow else [],
                n=n, label=text, anchors=[near_edge(moved(box(x), m), az) for x in paths], boxes=[moved(box(x), m) for x in paths],
                fit=[add(mid(box(x)), m) for x in paths])


def near_edge(b, az):
    """A point on the edge of box b that is turned to the camera, so a label line to it does not cross the part."""
    c = (math.cos(math.radians(az)), math.sin(math.radians(az)))
    q = mid(b)
    q[0] += c[0] * (b[3] - b[0]) * 0.42
    q[2] += c[1] * (b[5] - b[2]) * 0.42
    return [round(v, 3) for v in q]


def base(paths, move):
    """Parts that are pulled away as the ground the others go onto. No number, no arrow."""
    return dict(items=[(x, move) for x in paths], lines=[], n=None, label=None, anchors=[], boxes=[moved(box(x), move) for x in paths if x.startswith(CAGE)])


def screws(rows, lift, n, text=None, carried=(0, 0, 0), hole=None):
    """The screws of these rows of fasteners.json pulled out along their axes.
    carried: how far the part they go through moves in this picture, the screws move with it.
    hole: how far the part with their inserts moves, the arrow ends there. Same as carried if not given."""
    hole = carried if hole is None else hole
    items, lines, anchors, count = [], [], [], {}
    for i in rows:
        r = ROWS[i]
        d, seat = r['into'], r['seat']
        length = float(r['kind'].split(' x ')[1])
        tip = shift(seat, d, length)
        items.append((occ_of(i), [-d[k] * lift + carried[k] for k in range(3)]))
        to = [seat[k] + hole[k] for k in range(3)]
        lines.append([[tip[k] - d[k] * (lift - 1) + carried[k] for k in range(3)], shift(to, d, -0.5)])
        anchors.append([seat[k] - d[k] * (lift + 2) + carried[k] for k in range(3)])
        count[r['kind']] = count.get(r['kind'], 0) + 1
    if text is None:
        text = ', '.join('%dx %s' % (c, k.replace(' x ', 'x')) for k, c in sorted(count.items()))
    heads = [[ROWS[i]['seat'][k] - ROWS[i]['into'][k] * lift + carried[k] for k in range(3)] for i in rows]
    tool = dict(targets=[(h, ROWS[i]['into']) for h, i in zip(heads, rows)], off=14,
                scale=KEY_SCALE['M2.5' if ROWS[rows[0]]['kind'].startswith('M2.5') else 'M3'])
    return dict(items=items, lines=lines, n=n, label=text, anchors=anchors, boxes=[]), tool


def comes(path, t, n, text, length=30):
    """A bought part shown in its place, with an arrow along t, the way it goes in. It is not moved:
    a moved copy would lose the colours of its faces."""
    b = box(path)
    p = face_point(b, neg(t), mid(b), 0)
    return dict(items=[], lines=[[shift(p, t, -length), shift(p, t, -1.5)]], n=n, label=text, anchors=[mid(b)], boxes=[], clear=[b])


def merge(*groups):
    """Several groups under one number and one label, the label of the first."""
    g = dict(groups[0])
    for k in ('items', 'lines', 'anchors', 'boxes'):
        g[k] = [x for h in groups for x in h[k]]
    return g


KEY_LEN, KEY_ARM = 46, 14   # how far the key reaches back from its tip, and its short leg, as drawn at scale 0.625


def lattice(b, pitch=12, most=12):
    n = [min(most, max(2, int(math.ceil((b[i + 3] - b[i]) / pitch)) + 1)) for i in range(3)]
    return [[b[i] + (b[i + 3] - b[i]) * k[i] / (n[i] - 1) for i in range(3)] for k in ((x, y, z) for x in range(n[0]) for y in range(n[1]) for z in range(n[2]))]


def place_tool(tool, groups, fit, ring_pts, az, el, fit_weight):
    """Hold the key at the screw where it covers the least: not the parts that go on, not the other
    screws, not the part that is worked on. The key turns its short leg to the side that is free."""
    d = view(az, el)
    n = math.hypot(d[0], d[2])
    right, up = [d[2] / n, 0, -d[0] / n], [-d[0] * d[1] / n, n, -d[1] * d[2] / n]
    dot = lambda u, v: sum(u[i] * v[i] for i in range(3))
    flat = lambda p: (dot(p, right), dot(p, up))
    keep = [(flat(a), 1.0) for g in groups for a in g['anchors']]
    keep += [(flat(q), 1.0) for g in groups for b in g.get('boxes', []) for q in lattice(b)]
    keep += [(flat(q), 0.6) for q in ring_pts]
    if fit_weight:
        keep += [(flat(q), fit_weight) for f in fit for q in lattice(f if isinstance(f, list) else box(f))]

    def gap(q, a, b):
        vx, vy = b[0] - a[0], b[1] - a[1]
        t = max(0.0, min(1.0, ((q[0] - a[0]) * vx + (q[1] - a[1]) * vy) / max(vx * vx + vy * vy, 1e-9)))
        return math.hypot(q[0] - a[0] - vx * t, q[1] - a[1] - vy * t)

    k = tool['scale'] / 0.625
    best = None
    for p, dr in tool['targets']:
        tip = shift(p, dr, -tool['off'])
        end = shift(tip, dr, -KEY_LEN * k)
        arms = [right, neg(right)] if abs(dr[1]) > 0.7 else [[0, 1, 0]]
        for arm in arms:
            segs = [(flat(tip), flat(end)), (flat(end), flat(shift(end, arm, KEY_ARM * k)))]
            cost = sum(wt * max(0.0, 16 - min(gap(q, a, b) for a, b in segs)) for q, wt in keep) - 0.01 * dot(p, d)
            if best is None or cost < best[0]:
                best = (cost, p, dr, tip, end, arm)
    cost, p, dr, tip, end, arm = best
    actor = {'tool': 'key', 'tip': tip, 'dir': list(dr), 'arm': [round(c, 4) for c in arm], 'scale': tool['scale']}
    return actor, [shift(p, dr, -tool['off'] + 1), shift(p, dr, -0.5)], [end, shift(end, arm, KEY_ARM * k)]


def step(file, before, add, groups, az, el, fit, tools=(), ring_rows=(), ring_pts=(), hide=(), hide_after=(), margin=1.1, px=(1600, 1200), fit_weight=0.35):
    """Three pictures from one camera: before, exploded, after.
    before: what is in place when the step starts. add: what the step puts in.
    ring_rows: rows of fasteners.json whose holes get a ring in the before picture, dashed where the
    mouth of the hole faces away from the camera. In the exploded picture the originals of all moved
    parts and screws are hidden, only their copies show."""
    marks, actors, pts = [], [], []
    for g in groups:
        actors += [{'src': p, 'move': list(m)} for p, m in g['items']]
        if g.get('lines'):
            marks.append(arrows(g['lines']))
        if g['n'] or g['label']:
            marks.append(label(g['n'], g['label'], g['anchors']))
        for bx in g.get('boxes', []):
            pts += corners(bx)
    pts += [c for f in fit for c in corners(f if isinstance(f, list) else box(f))]
    ring_at = [ROWS[i]['seat'] for i in ring_rows] + list(ring_pts)
    under = [faces_away(i, az, el) for i in ring_rows] + [False] * len(ring_pts)
    pts += ring_at
    for tool in tools:
        actor, guide, reach = place_tool(tool, groups, fit, ring_at, az, el, fit_weight)
        actors.append(actor)
        marks.append(arrows([guide]))
        pts += reach
    # the camera is fitted to the middle of each named part, the label line goes to its near edge
    fit = [a for g in groups if g['n'] or g['label'] for a in g.get('fit', g['anchors'])]
    cam = camera(pts + mark_points([m for m in marks if m['t'] != 'label']) + fit, az, el, px, margin)
    moved_src = [a['src'] for a in actors if 'src' in a]
    scene(file + '-before.png', before, cam, [rings(ring_at, under=under)] if ring_at else [], hide)
    scene(file + '-exploded.png', list(before) + list(add), cam, marks, list(hide) + moved_src, actors)
    clear = [b for g in groups for b in g.get('clear', [])]
    if clear:
        SCENES[-1]['clear'] = clear
    scene(file + '-after.png', list(before) + list(add), cam, [], list(hide) + list(hide_after))


def insert_map(file, parts, names, az, el, margin=1.25, px=(1000, 750), spread=None):
    """The inserts of a few parts, marked with rings, the parts and nothing else.
    spread: parts moved apart for this picture, so they do not hide each other."""
    spread = spread or {}
    ins, rows, actors, hide, boxes = [], [], [], [], []
    for p in parts:
        r = own_inserts(p[len(CAGE):])
        m = spread.get(p, (0, 0, 0))
        rows += [(i, m) for i in r]
        boxes.append(moved(box(p), m))
        if p in spread:
            actors += [{'src': x, 'move': list(m)} for x in [p] + [occ_of(i) for i in r]]
            hide += [p] + [occ_of(i) for i in r]
        else:
            ins += [occ_of(i) for i in r]
    marks = [rings([add(ROWS[i]['seat'], m) for i, m in rows], under=[faces_away(i, az, el) for i, m in rows])]
    marks += [label(None, text, [mid(b)]) for b, text in zip(boxes, names)]
    scene(file, list(parts) + ins, camera([c for b in boxes for c in corners(b)], az, el, px, margin), marks, hide, actors)


def part_picture(file, path, az=135, el=35.264, margin=1.45, px=(800, 600)):
    """One printed part on its own, for the table What to print."""
    scene(file, [path], camera(corners(box(path)), az, el, px, margin))


# ------------------------------------------------------------------ the pictures

GRILL_SHOWN = GRILL_SLOTS   # the grill switched on in komorebi-box. The other one is always hidden.
GRILL_OFF = GRILL if GRILL_SHOWN == GRILL_SLOTS else GRILL_SLOTS
HAT = 'pi_pico_2w_hat_dvi_sock_hdmi:1/pi_pico_2w_reduced_custom_pcb_hat:1'
PLUGS = ['HDMI-CY-17-UP:1', 'Male DC-Power-to-Screw-Terminals-Adapter-AP214:1']
BENCH_AT = {'1.1': '3.1', '1.2': '3.1', '1.3': '3.1', '1.4': '5.1'}   # the bench parts go into the cage in step 3 and step 5


def eff(sub): return BENCH_AT.get(sub, sub)
def P(name): return CAGE + name
def own_inserts(part): return rows_of(lambda f: f.get('into_part') == part)
def ins_occ(part): return [occ_of(i) for i in own_inserts(part)]
def screw_rows(pred): return rows_of(lambda f: 'into_part' not in f and f['kind'] in COPY and pred(f))


def items(pred, where=eff):
    """Parts, inserts and screws whose sub-step passes pred. Inserts go with the part they sit in."""
    out = [p for p, s in SUB.items() if pred(where(s)) and p != GRILL_OFF]
    out += [occ_of(i) for i in screw_rows(lambda f: pred(where(f['sub'])))]
    out += [occ_of(i) for i, f in FSUB.items() if 'into_part' in f and CAGE + f['into_part'] in out]
    return out


def cage_step(file, subs, groups, az, el, fit, **kw):
    """A step in the cage: before is everything in place before the first of these sub-steps."""
    first = min(subs)
    step(file, items(lambda s: s < first), items(lambda s: s in subs), groups, az, el, fit, **kw)


def bench_step(file, subs, before, groups, az, el, fit, **kw):
    """A step on the bench: only the parts of these sub-steps."""
    add = [x for x in items(lambda s: s in subs, where=lambda s: s) if x not in before]
    step(file, before, add, groups, az, el, fit, **kw)


BACK, FRONT = (0, 0, -1), (0, 0, 1)

# 1.1 and 1.2: the Pico onto its holder, the holder onto the rear frame. The Pico stays where it is,
# the holder and the frame are pulled back. The hat is left off, it goes on after the four screws.
holder, rear = P('Pico holder: base:1'), P('Cage: rear frame:1')
HB, RB = (0, 0, -16), (0, 0, -40)
g_pico, k_pico = screws(screw_rows(lambda f: f['sub'] == '1.1'), 30, '3', hole=HB)
g_hold, k_hold = screws(screw_rows(lambda f: f['sub'] == '1.2'), 18, '5', carried=RB, hole=HB)
bench_step('assembly/s1-pico', ['1.1', '1.2'], [holder, rear] + ins_occ('Pico holder: base:1') + ins_occ('Cage: rear frame:1'),
           [part([holder], BACK, 16, '1', 'Pico holder', -25, rides=ins_occ('Pico holder: base:1')),
            comes('pi_pico_2w_hat_dvi_sock_hdmi:1', BACK, '2', 'Pico', 20),
            g_pico, part([rear], BACK, 24, '4', 'rear frame', -25, rides=ins_occ('Cage: rear frame:1'), seat=HB), g_hold],
           -10, 35, [holder, rear, 'pi_pico_2w_hat_dvi_sock_hdmi:1'], tools=[k_pico, k_hold],
           ring_rows=own_inserts('Pico holder: base:1'), hide=[HAT])

# 1.3: encoder, button and DC socket with their own nuts, then the IR holder through its slot
pr, block, cap = P('Cage: rear frame, port:1'), P('IR holder: inner block:1'), P('IR holder: outer cap:1')
ENC = 'RotaryEncoderAndGuiterMetalKnob:1'
CAP, BLOCK = (0, 0, -20), (0, 0, 16)
g_ir, k_ir = screws(screw_rows(lambda f: f['sub'] == '1.3'), 16, '6', carried=CAP, hole=BLOCK)
bench_step('assembly/s1-controls', ['1.3'], [pr] + ins_occ('Cage: rear frame, port:1'),
           [comes(ENC + '/SW2019 Rotary Encoder Knob Module:1', BACK, '1', 'encoder', 24),
            comes('Switch Assembly:1', FRONT, '2', 'button', 24),
            comes('Socket Panel (1):1/Socket Panel:1', FRONT, '3', 'DC socket', 24),
            part([block], FRONT, 16, '4', 'IR block', -150, rides=ins_occ('IR holder: inner block:1')),
            part([cap], BACK, 20, '5', 'IR cap', -150), g_ir],
           -165, 30, [pr, block, cap, ENC], tools=[k_ir], ring_pts=[[-45.2, 43.35, -84.0], [-27.9, 43.35, -84.0]])

# 1.4: blower bracket, blower and clamp bar onto the port end frame. The blower stays where it is,
# the frame and the bracket are pulled down below it.
pe, br, bc = P('Cage: end frame, port:1'), P('Blower holder: bracket:1'), P('Blower holder: clamp bar:1')
FR, BR = (0, -46, 0), (0, -22, 0)
br_rows = screw_rows(lambda f: f['group'] == 'blower bracket')
g_br, k_br = screws(br_rows, 10, '2', carried=BR, hole=FR)
g_bc, k_bc = screws(screw_rows(lambda f: f['group'] == 'blower clamp bar'), 12, '5', carried=(0, 14, 0))
bench_step('assembly/s1-blower', ['1.4'], [pe] + ins_occ('Cage: end frame, port:1'),
           [dict(base([pe] + ins_occ('Cage: end frame, port:1'), FR), label='port end frame', anchors=[add(mid(box(pe)), FR)]),
            part([br], UP, 24, '1', 'blower bracket', 30, rides=ins_occ('Blower holder: bracket:1'), seat=FR),
            g_br, comes('30mm Fan Mockup 3010 v5:1', DOWN, '3', 'blower', 22),
            part([bc], UP, 14, '4', 'clamp bar', 30), g_bc],
           30, 35, [moved(box(pe), FR), box('30mm Fan Mockup 3010 v5:1')], tools=[k_bc], ring_rows=br_rows)

# 2: the floor. Seam strap from below, buck tray from above.
strap, tray = P('Cage: seam strap:1'), P('Buck converter holder: tray:1')
g_st, k_st = screws(screw_rows(lambda f: f['group'] == 'seam strap, floor'), 14, '2', carried=(0, -14, 0))
g_tr, k_tr = screws(screw_rows(lambda f: f['group'] == 'buck tray'), 14, '4', carried=(0, 22, 0))
cage_step('assembly/s2-floor', ['2.1', '2.2'],
          [part([strap], DOWN, 14, '1', 'seam strap', -90), g_st,
           part([tray], UP, 22, '3', 'buck tray', -90, rides=ins_occ('Buck converter holder: tray:1')), g_tr],
          -90, -35, [P('Cage: floor plate:1'), P('Cage: floor plate, port:1')], tools=[k_st, k_tr],
          ring_rows=screw_rows(lambda f: f['sub'] in ('2.1', '2.2')))
# cage_step puts the plates themselves into "add", as they are 2.1 too: the before picture is empty then.
# So the plates are the before picture here.
SCENES[-3]['show'] = sorted(set(items(lambda s: s < '2.1') + [P('Cage: floor plate:1'), P('Cage: floor plate, port:1')]
                               + ins_occ('Cage: floor plate:1') + ins_occ('Cage: floor plate, port:1')))

# 3: frames onto the floor. The frames stay where they are and the floor is pulled down: the same
# way the frames go on, and the bought parts on the rear frames keep their colours.
AZ3, EL3, DROP, OUT3 = -60, -18, 30, 24
s3 = screw_rows(lambda f: f['sub'] == '3.1')
FLOOR_ALL = items(lambda s: s < '3.1')
REAR = [P('Cage: rear frame:1'), P('Cage: rear frame, port:1')]
END = P('Cage: end frame:1')
fl = base(FLOOR_ALL, (0, -DROP, 0))
fl['n'], fl['label'] = '1', 'rear frames'
fl['anchors'] = [[(box(p)[0] + box(p)[3]) / 2, 55.0, box(p)[2]] for p in REAR]
for p in REAR + [END]:
    seats = [ROWS[i]['seat'] for i in s3 if inside(ROWS[i]['seat'], box(p), 0.5)]
    q = max(seats, key=lambda s: s[0] * math.cos(math.radians(AZ3)) + s[2] * math.sin(math.radians(AZ3)))
    z = q[2] - 6 if p in REAR else q[2]
    fl['lines'].append([[q[0], 0.8, z], [q[0], 1.8 - DROP + 1.5, z]])
g3, k3 = screws(s3, OUT3, '3', carried=(0, -DROP, 0))
cage_step('assembly/s3-frames', ['3.1'], [fl, dict(items=[], lines=[], n='2', label='end frame', anchors=[[box(END)[3], 55.0, -20.0]], boxes=[]), g3],
          AZ3, EL3, [union([box(P('Cage: floor plate:1')), box(P('Cage: floor plate, port:1'))])] + [box(p) for p in REAR + [END]],
          tools=[k3], ring_rows=s3)

# 4: the projector in from the front, the two plugs into it, the camera screw from below
PROJ = 'YG300 LCD Projector:1'
cam_screw = [r for r in ROWS if r['kind'] == '1/4-20 x 10'][0]['seat']
cage_step('assembly/s4-projector', ['4.1', '4.2', '4.3'],
          [comes(PROJ, BACK, '1', 'projector', 60), comes(PLUGS[0], (1, 0, 0), '2', 'HDMI plug', 22),
           comes(PLUGS[1], (1, 0, 0), '3', 'DC plug', 22),
           dict(items=[], lines=[[shift(cam_screw, DOWN, 28), shift(cam_screw, DOWN, 1)]], n='4', label='camera screw',
                anchors=[shift(cam_screw, DOWN, 28)], boxes=[])],
          135, 22, [box(PROJ), union([box(p) for p in REAR + [END]]), box(PLUGS[1])], ring_pts=[cam_screw])

# 5: the port end frame, with the blower on it, from the side
s5 = screw_rows(lambda f: f['sub'] == '5.1')
g5, k5 = screws(s5, 24, '2')
cage_step('assembly/s5-port-end', ['5.1'], [comes(pe, (1, 0, 0), '1', 'port end frame', 40), g5],
          160, -12, [box(pe), box(PROJ), box(PLUGS[1])], tools=[k5], ring_rows=s5)

# 6.1: the terminal block and its clamp bar. The projector and the plugs are hidden, they lie over the bay.
tb, tbc = 'Terminal Block LT-422:1', P('Terminal block holder: clamp bar:1')
wb, wc = P('Wago holder: bracket:1'), P('Wago holder: clamp bar:1')
WAGOS = ['Wago 221-2411 v2:1', 'Wago 221-2411 v2:2']
g_tb, k_tb = screws(screw_rows(lambda f: f['group'] == 'terminal block clamp bar'), 14, '3', carried=(0, 16, 0))
cage_step('assembly/s6-terminal', ['6.1'],
          [comes(tb, DOWN, '1', 'terminal block', 24), part([tbc], UP, 16, '2', 'terminal clamp bar', 45), g_tb],
          45, 40, [box(tb), moved(box(tbc), (0, 30, 0))], tools=[k_tb],
          ring_rows=screw_rows(lambda f: f['sub'] == '6.1'), hide=[PROJ] + PLUGS, margin=1.6)

# 6.2: the Wago bracket, the two Wagos, their clamp bar. The Wagos stay in place, the bracket is lifted above them.
wb_rows = screw_rows(lambda f: f['group'] == 'wago bracket')
g_wb, k_wb = screws(wb_rows, 12, '2', carried=(0, 34, 0))
g_wc, k_wc = screws(screw_rows(lambda f: f['group'] == 'wago clamp bar'), 12, '5', carried=(16, 0, 0))
w = comes(WAGOS[0], (-1, 0, 0), '3', '2x Wago', 20)
w['clear'] = [box(x) for x in WAGOS]
cage_step('assembly/s6-wago', ['6.2'],
          [part([wb], UP, 34, '1', 'Wago bracket', 45, rides=ins_occ('Wago holder: bracket:1')), g_wb, w,
           part([wc], (1, 0, 0), 16, '4', 'Wago clamp bar', 45), g_wc],
          45, 40, [box(wb), moved(box(wb), (0, 34, 0))] + [box(x) for x in WAGOS], tools=[k_wb],
          ring_rows=screw_rows(lambda f: f['sub'] == '6.2'), hide=[PROJ] + PLUGS, margin=1.35)

# 6.3: the buck converter into its tray
buck, bkc = 'DC-DC 4.5-28V to 0.8-20V Output 3A MP1584EN Step Down Buck Converter:1', P('Buck converter holder: clamp bar:1')
g_bk, k_bk = screws(screw_rows(lambda f: f['group'] == 'buck clamp bar'), 14, '2', carried=(0, 16, 0))
cage_step('assembly/s6-buck', ['6.3'], [comes(buck, DOWN, '1', 'buck converter', 24), merge(part([bkc], UP, 16, '2', 'clamp bar', 60), g_bk)],
          60, 50, [box(buck), box(tray), moved(box(bkc), (0, 16, 0))], tools=[k_bk], ring_rows=screw_rows(lambda f: f['sub'] == '6.3'),
          hide=[PROJ] + PLUGS + ['30mm Fan Mockup 3010 v5:1', br, bc] + ins_occ('Blower holder: bracket:1')
          + [occ_of(i) for i in screw_rows(lambda f: f['group'].startswith('blower'))], margin=1.6)

# 7: the top plates from above, then the top seam strap
tops = [P('Cage: top plate:1'), P('Cage: top plate, port:1')]
tstrap = P('Cage: seam strap:6')
TOP = (0, 30, 0)
g7, k7 = screws(screw_rows(lambda f: f['sub'] == '7.1'), 16, '2', carried=TOP)
g7s, k7s = screws(screw_rows(lambda f: f['sub'] == '7.2'), 14, '4', carried=(0, 46, 0), hole=TOP)
tp = part(tops, UP, 30, '1', 'top plates', 135, rides=ins_occ('Cage: top plate:1') + ins_occ('Cage: top plate, port:1'))
# the arrows run from the underside of a plate down to the top flange of the frame it lies on
tp['lines'] = [[[x, 52.8 + 29, z], [x, 52.8 + 1.5, z]] for x, z in ((-117.0, -40.0), (47.4, -40.0))]
cage_step('assembly/s7-top', ['7.1', '7.2'],
          [tp, g7,
           part([tstrap], UP, 16, '3', 'seam strap', 135, seat=TOP), g7s],
          135, 40, [union([box(t) for t in tops])], tools=[k7], ring_rows=screw_rows(lambda f: f['sub'] == '7.1'))

# 8: the front grill
GF = (0, 0, 30)
g8f, k8f = screws(screw_rows(lambda f: f['group'] == 'front grill, floor'), 14, '2', carried=GF)
g8t, k8t = screws(screw_rows(lambda f: f['group'] == 'front grill, top'), 14, '2', carried=GF)
g8 = merge(g8f, g8t)
g8['label'] = '8x M3x8'
cage_step('assembly/s8-grill', ['8.1'], [part([GRILL_SHOWN], FRONT, 30, '1', 'front grill', 115), g8],
          115, 18, [box(GRILL_SHOWN)], tools=[k8t], ring_rows=screw_rows(lambda f: f['sub'] == '8.1'))

# 9: the modules, light sensor on the bay port and the tripod adapter on the projector port, both from below
sm, tri = P('Light sensor module: plate:1'), 'Bottom Adapter for Magic Arm Nut:1'
SM, TR = (0, -24, 0), (0, -30, 0)
g9s, k9s = screws(screw_rows(lambda f: f['sub'] == '9.1'), 14, '3', carried=SM, hole=(0, 0, 0))
g9t, k9t = screws(screw_rows(lambda f: f['sub'] == '9.2'), 14, '5', carried=TR, hole=(0, 0, 0))
cage_step('assembly/s9-modules', ['9.1', '9.2'],
          [comes('BH1750:1', UP, '1', 'light sensor', 18), part([sm], DOWN, 24, '2', 'sensor plate', 120), g9s,
           part([tri], DOWN, 30, '4', 'tripod adapter', 120), g9t],
          120, -30, [box('BH1750:1'), box(tri), box(P('Cage: floor plate:1'))], tools=[k9t],
          ring_rows=screw_rows(lambda f: f['sub'] in ('9.1', '9.2')))

# the finished cage, for the top of the guide
ALL = items(lambda s: True)
scene('assembly/hero.png', ALL, camera(corners(box('komorebi-cage:1')), 135, 28, (1200, 800), 1.08))

# Insert maps: the parts with their inserts, rings only
insert_map('assembly/i-end-frames.png', [END, pe], ['end frame', 'port end frame'], 135, 30)
insert_map('assembly/i-rear.png', REAR + [holder, block], ['rear frame', 'port rear frame', 'Pico holder', 'IR block'], 70, 30)
insert_map('assembly/i-floor-plates.png', [P('Cage: floor plate:1'), P('Cage: floor plate, port:1')], ['floor plate', 'port floor plate'], 135, 50)
insert_map('assembly/i-top-plates.png', tops, ['top plate', 'port top plate'], 135, 50)
insert_map('assembly/i-holders.png', [tray, br, wb], ['buck tray', 'blower bracket', 'Wago bracket'], 60, 40,
           spread={tray: (45, 0, 0), wb: (0, 0, 30)})

# What to print: one picture per printed part, in the order of the table
PRINTED = ['Cage: floor plate:1', 'Cage: floor plate, port:1', 'Cage: top plate:1', 'Cage: top plate, port:1',
           'Cage: end frame:1', 'Cage: end frame, port:1', 'Cage: rear frame:1', 'Cage: rear frame, port:1',
           'Cage: seam strap:1', 'Cage: front grill:1', 'Cage: front grill, slots:1', 'Pico holder: base:1',
           'Buck converter holder: tray:1', 'Buck converter holder: clamp bar:1', 'Terminal block holder: clamp bar:1',
           'Blower holder: bracket:1', 'Blower holder: clamp bar:1', 'Wago holder: bracket:1', 'Wago holder: clamp bar:1',
           'IR holder: inner block:1', 'IR holder: outer cap:1', 'Light sensor module: plate:1']
for k, n in enumerate(PRINTED):
    name = n.rsplit(':', 1)[0].replace('Pico holder: base', 'Pico holder').replace('Cage: ', '').replace(' holder: ', ' ').replace('module: ', '').replace(',', '')
    part_picture('parts/p%02d-%s.png' % (k + 1, name.lower().replace(' ', '-')), P(n))

# the fasteners, one copy each
for k, (kind, name) in enumerate([('M3 x 8', 'm3x8'), ('M3 x 12', 'm3x12'), ('M3 x 6', 'm3x6'), ('M2.5 x 5', 'm2.5x5'),
                                  ('M3 insert', 'insert-m3'), ('M2.5 insert', 'insert-m2.5')]):
    i = next(i for i, r in enumerate(ROWS) if r['kind'] == kind)
    part_picture('parts/f%d-%s.png' % (k + 1, name), occ_of(i), margin=1.6, px=(400, 300))

for s in SCENES:
    s.setdefault('hide', [])
    if GRILL_OFF not in s['hide']:
        s['hide'].append(GRILL_OFF)
    if s['file'].startswith('parts/p') and s['show'] == [GRILL_OFF]:
        s['hide'].remove(GRILL_OFF)
    # every moved part and screw must have its original hidden, or it shows twice
    for a in s.get('actors', []):
        if 'src' in a and a['src'] in s['show'] and a['src'] not in s['hide']:
            raise SystemExit('%s: the original of %s is still visible' % (s['file'], a['src']))

json.dump({'about': 'Written by build_guide_shots.py, do not edit by hand. One entry per picture taken in the Fusion file komorebi-assembly-guide.',
           'file': 'komorebi-assembly-guide', 'root': 'komorebi-box:1',
           'tools': {'key': {'occ': 'Alan Wrench:1', 'tip': [-23.0, -21.2, 0.0], 'axis': [0, 1, 0], 'arm': [1, 0, 0], 'scale': 0.625}},
           'scenes': SCENES}, open(os.path.join(HERE, 'guide_shots.json'), 'w'), indent=0)
print('%d scenes, %d with moved parts' % (len(SCENES), sum(1 for s in SCENES if s.get('actors'))))
