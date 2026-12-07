#!/usr/bin/env python3
"""Draw the numbers, arrows, rings and labels onto the pictures of ASSEMBLY.md.

Reads the raw pictures from assets/<folder>/raw and writes the annotated
ones beside that folder. Nothing is placed by hand: every mark is a point
in the model, projected with the camera of its picture. The marks come
from guide_shots.json.

    python3 annotate_assembly.py            all pictures
    python3 annotate_assembly.py s3         only the names that start with s3

In a step:
    before    rings on the inserts or holes the screws of this step go into
    exploded  thin dashed arrows along the way each part and each screw
              goes in. Numbers and names stand beside the parts, never
              on them, with a line to the part. The place is searched:
              free of the moved parts, the arrows and the other labels.
    after     no marks.
For every exploded picture it also reports how much of the moved parts
is hidden behind something else, so a bad view angle shows up. It also
reports a picture with the veil Fusion draws while the mouse rests on its
browser.

Two switches at the top of the file: TABLET puts every text on a white
tablet, TABLET_ROUND gives the tablet round ends. Without a tablet a
text is plain white, without an outline.

Needs Pillow and numpy. Font: CommitMono if it is installed or in
--font-dir, else Menlo or DejaVu Sans Mono.
"""
import argparse
import collections
import glob
import json
import math
import os
import re

import numpy as np
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
INK = (255, 255, 255, 255)
EDGE = (16, 19, 26, 255)
SS = 2          # everything is drawn at twice the size, then scaled down

# How a text is drawn. Change here, then run the script again.
TABLET = True         # True: every text sits on a white tablet, dark letters. False: plain white letters, no outline
TABLET_ROUND = True   # True: the tablet has round ends. False: sharp corners


def font(size, bold, extra_dir=None):
    weight = ['*CommitMono*700-Regular*', '*CommitMono*Bold*'] if bold else ['*CommitMono*400-Regular*', '*CommitMono*-Regular*']
    dirs = [extra_dir, '~/Library/Fonts', '/Library/Fonts', '~/.local/share/fonts', '~/.fonts', '~/fonts', '/usr/share/fonts']
    for d in dirs:
        if not d:
            continue
        for pat in weight:
            for ext in ('otf', 'ttf'):
                hits = sorted(glob.glob(os.path.join(os.path.expanduser(d), '**', pat + '.' + ext), recursive=True))
                if hits:
                    return ImageFont.truetype(hits[0], size)
    for path, index in (('/System/Library/Fonts/Menlo.ttc', 1 if bold else 0),
                        ('/usr/share/fonts/truetype/dejavu/DejaVuSansMono%s.ttf' % ('-Bold' if bold else ''), 0)):
        if os.path.exists(path):
            print('CommitMono not found, using %s. Give its folder with --font-dir.' % os.path.basename(path))
            return ImageFont.truetype(path, size, index=index)
    print('CommitMono not found and no monospace fallback, using the Pillow default. Give its folder with --font-dir.')
    return ImageFont.load_default()


def sub3(a, b): return [a[i] - b[i] for i in range(3)]
def dot(a, b): return sum(a[i] * b[i] for i in range(3))
def along(p, d, t): return [p[i] + d[i] * t for i in range(3)]


class Camera:
    """The camera of fusion_guide_shots.py, as a projection to pixels. A narrow perspective one:
    fov radians from top to bottom, the eye as far off as makes the picture width wide at the target."""

    def __init__(self, c):
        self.w, self.h = c.get('px', [1000, 750])
        a, e = math.radians(c['az']), math.radians(c['el'])
        self.d = [math.cos(e) * math.cos(a), math.sin(e), math.cos(e) * math.sin(a)]
        d = self.d
        n = math.hypot(d[2], d[0])
        self.right = [d[2] / n, 0, -d[0] / n]
        self.up = [-d[0] * d[1] / n, (d[0] ** 2 + d[2] ** 2) / n, -d[1] * d[2] / n]
        self.target = c['target']
        self.scale = self.w / c['width']   # pixels per mm at the target
        self.dist = c['width'] * self.h / self.w / 2 / math.tan(c['fov'] / 2)

    def __call__(self, p):
        v = sub3(p, self.target)
        k = self.dist / (self.dist - dot(v, self.d))   # nearer things come out bigger
        return (self.w / 2 + dot(v, self.right) * self.scale * k, self.h / 2 - dot(v, self.up) * self.scale * k)


class Sheet:
    """A transparent layer over one picture, with the few shapes the guide uses."""

    def __init__(self, image, fonts):
        self.base = image.convert('RGBA')
        self.w, self.h = self.base.size
        self.layer = Image.new('RGBA', (self.w * SS, self.h * SS), (0, 0, 0, 0))
        self.d = ImageDraw.Draw(self.layer)
        self.f_num, self.f_text = fonts
        self.tablets, self.lines = [], []   # what place_label put down, for the checks

    @staticmethod
    def _s(p): return (p[0] * SS, p[1] * SS)

    def _line(self, p, q, width):
        for colour, w in ((EDGE, width + 3), (INK, width)):
            self.d.line([self._s(p), self._s(q)], fill=colour, width=int(w * SS))

    def dashed(self, p, q, width=3, dash=11, gap=7):
        length = math.hypot(q[0] - p[0], q[1] - p[1])
        if length < 1:
            return
        u = ((q[0] - p[0]) / length, (q[1] - p[1]) / length)
        parts, t = [], 0.0
        while t < length:
            e = min(t + dash, length)
            parts.append(((p[0] + u[0] * t, p[1] + u[1] * t), (p[0] + u[0] * e, p[1] + u[1] * e)))
            t = e + gap
        for colour, w in ((EDGE, width + 3), (INK, width)):
            for a, b in parts:
                self.d.line([self._s(a), self._s(b)], fill=colour, width=int(w * SS))

    def arrow(self, p, q, width=3, head=17, dash=11, gap=7):
        length = math.hypot(q[0] - p[0], q[1] - p[1])
        if length < head + 4:
            return
        u = ((q[0] - p[0]) / length, (q[1] - p[1]) / length)
        n = (-u[1], u[0])
        base = (q[0] - u[0] * head, q[1] - u[1] * head)
        self.dashed(p, base, width, dash, gap)
        tri = [q, (base[0] + n[0] * head * 0.42, base[1] + n[1] * head * 0.42), (base[0] - n[0] * head * 0.42, base[1] - n[1] * head * 0.42)]
        self.d.polygon([self._s(t) for t in tri], fill=INK, outline=EDGE, width=int(1.5 * SS))

    def ring(self, c, r, dashed=False):
        """A ring round an insert. Dashed: the mouth of the hole is on the face turned away."""
        if not dashed:
            for colour, w, rr in ((EDGE, 6, r + 1.5), (INK, 3, r)):
                self.d.ellipse([(c[0] - rr) * SS, (c[1] - rr) * SS, (c[0] + rr) * SS, (c[1] + rr) * SS], outline=colour, width=int(w * SS))
            return
        n = 10
        for colour, w, rr in ((EDGE, 6, r + 1.5), (INK, 3, r)):
            for k in range(n):
                a0, a1 = 360 * k / n, 360 * k / n + 360 / n * 0.55
                self.d.arc([(c[0] - rr) * SS, (c[1] - rr) * SS, (c[0] + rr) * SS, (c[1] + rr) * SS], a0, a1, fill=colour, width=int(w * SS))

    def dot(self, c, r=5):
        self.d.ellipse([(c[0] - r) * SS, (c[1] - r) * SS, (c[0] + r) * SS, (c[1] + r) * SS], fill=INK, outline=EDGE, width=int(1.5 * SS))

    def badge_half(self, text, r=18):
        return max(r, self.d.textlength(text, font=self.f_num) / SS / 2 + 9)

    def badge(self, c, text, r=18):
        """A number in a circle. A longer text, like 7.3, gets a pill of the same height."""
        half = self.badge_half(text, r)
        box = [(c[0] - half) * SS, (c[1] - r) * SS, (c[0] + half) * SS, (c[1] + r) * SS]
        self.d.rounded_rectangle(box, radius=r * SS, fill=INK, outline=EDGE, width=int(2 * SS))
        self.d.text(self._s(c), text, font=self.f_num, fill=EDGE, anchor='mm')
        return half

    def tablet(self, box):
        """The white ground under a text. box: left, top, right, bottom."""
        radius = (box[3] - box[1]) / 2 * SS if TABLET_ROUND else 0
        self.d.rounded_rectangle([v * SS for v in box], radius=radius, fill=INK, outline=EDGE, width=int(2 * SS))

    def letters(self, p, text, anchor='lm'):
        """Only the letters: dark on a tablet, white and without an outline when there is none."""
        self.d.text(self._s(p), text, font=self.f_text, fill=EDGE if TABLET else INK, anchor=anchor)

    def clamp(self, c, margin=26):
        return (min(max(c[0], margin), self.w - margin), min(max(c[1], margin), self.h - margin))

    def numbered(self, c, number, label):
        """Badge with its label beside it, kept inside the picture."""
        c = self.clamp(c)
        half, r, pad = self.badge_half(number), 18, 12 if TABLET else 0
        if label:
            tw = self.d.textlength(label, font=self.f_text) / SS
            right = c[0] + half + 10 + tw + pad < self.w - 8
            if TABLET:   # one tablet under the number and its text
                self.tablet([c[0] - half, c[1] - r, c[0] + half + 10 + tw + pad, c[1] + r] if right else
                            [c[0] - half - 10 - tw - pad, c[1] - r, c[0] + half, c[1] + r])
            if right:
                self.letters((c[0] + half + 10, c[1]), label, 'lm')
            else:
                self.letters((c[0] - half - 10, c[1]), label, 'rm')
        self.badge(c, number)

    def save(self, path):
        layer = self.layer.resize((self.w, self.h), Image.LANCZOS)
        Image.alpha_composite(self.base, layer).convert('RGB').save(path, optimize=True)


def beyond(tail, tip, by):
    """A point past the tail of an arrow, on its own line."""
    length = math.hypot(tail[0] - tip[0], tail[1] - tip[1]) or 1
    return (tail[0] + (tail[0] - tip[0]) / length * by, tail[1] + (tail[1] - tip[1]) / length * by)


BG = np.array([44, 50, 61])   # background of the Fusion pictures
CELL = 10                      # the search for a free place works on a grid of 10 px


def cells(mask):
    h, w = mask.shape
    return mask[:h // CELL * CELL, :w // CELL * CELL].reshape(h // CELL, CELL, w // CELL, CELL).mean(axis=(1, 3))


def crosses(p, q, box, pad=3):
    """True if the segment p q runs through the rectangle box (left, top, right, bottom)."""
    x0, y0, x1, y1 = box[0] - pad, box[1] - pad, box[2] + pad, box[3] + pad
    n = max(int(math.hypot(q[0] - p[0], q[1] - p[1]) // 2), 1)
    return any(x0 <= p[0] + (q[0] - p[0]) * t / n <= x1 and y0 <= p[1] + (q[1] - p[1]) * t / n <= y1 for t in range(n + 1))


def place_label(sheet, grid, amask, anchors, number, text):
    """Put a numbered label where it covers nothing that matters, and join it to the nearest part with a thin line."""
    r = 15
    tw = sheet.d.textlength(text, font=sheet.f_text) / SS if text else 0
    lead = 2 * r + 8 if number else 12 if TABLET else 0   # where the letters start: after the number, or at the tablet edge
    bw, bh = (lead + tw + (12 if TABLET else 0) if text else 2 * r), 2 * r
    cx, cy = sum(a[0] for a in anchors) / len(anchors), sum(a[1] for a in anchors) / len(anchors)
    best = None
    for dist in (55, 75, 95, 120, 150, 185, 225, 270, 320, 380, 450):
        for k in range(32):
            ang = math.pi * 2 * k / 32
            x0, y0 = cx + dist * math.cos(ang) - bw / 2, cy + dist * math.sin(ang) - bh / 2
            if x0 < 8 or y0 < 8 or x0 + bw > sheet.w - 8 or y0 + bh > sheet.h - 8:
                continue
            gx0, gy0, gx1, gy1 = int((x0 - 6) // CELL), int((y0 - 6) // CELL), int((x0 + bw + 6) // CELL) + 1, int((y0 + bh + 6) // CELL) + 1
            cost = grid[max(gy0, 0):gy1, max(gx0, 0):gx1].sum() + 0.05 * dist
            a = min(anchors, key=lambda q: math.hypot(q[0] - x0 - bw / 2, q[1] - y0 - bh / 2))
            start = (min(max(a[0], x0), x0 + bw), min(max(a[1], y0), y0 + bh))
            length = math.hypot(a[0] - start[0], a[1] - start[1])
            for t in range(0, int(max(length - 14, 0)), CELL):
                px, py = start[0] + (a[0] - start[0]) * t / length, start[1] + (a[1] - start[1]) * t / length
                cost += 0.6 * grid[min(int(py // CELL), grid.shape[0] - 1), min(int(px // CELL), grid.shape[1] - 1)]
            # a line never runs through a tablet that is placed already
            cost += sum(5000 for b in sheet.tablets if crosses(start, a, b[0]))
            if best is None or cost < best[0]:
                best = (cost, x0, y0, a, start)
    cost, x0, y0, a, start = best
    end, length = a, math.hypot(a[0] - start[0], a[1] - start[1])
    on = lambda px, py: 0 <= int(py) < amask.shape[0] and 0 <= int(px) < amask.shape[1] and amask[int(py), int(px)]
    at = lambda t: (start[0] + (a[0] - start[0]) * t / length, start[1] + (a[1] - start[1]) * t / length)
    if length > 6:
        # The line ends at the edge of the thing it names. For a small thing, a screw or an insert, that is
        # found from the thing outward, so the line does not stop at another part that lies on its way.
        back = next((t for t in range(0, min(int(length), 44), 2) if not on(*at(length - t))), None)
        if on(*a) and back is not None:
            end = at(length - max(back - 4, 0))
        elif on(*a):
            end = a   # the thing lies inside a larger moved part, as the strap over the top plates: go all the way
        else:
            # stop at the first moved part near the anchor, not at one far up the line that lies over it
            hit = next((t for t in range(max(int(length) - 60, 0), int(length), 2) if on(*at(t))), None)
            if hit is not None:
                end = at(min(hit + 4, length))
    if length > 6:
        sheet._line(start, end, 1.5)
        sheet.dot(end, 3.5)
        sheet.lines.append((start, end, text or number))
    sheet.tablets.append(([x0, y0, x0 + bw, y0 + bh], text or number))
    if text and TABLET:   # one tablet under the number and its text
        sheet.tablet([x0, y0, x0 + bw, y0 + bh])
    if number:
        sheet.badge((x0 + r, y0 + r), number, r)
    if text:
        sheet.letters((x0 + lead, y0 + r), text, 'lm')
    grid[max(int((y0 - 6) // CELL), 0):int((y0 + bh + 6) // CELL) + 1, max(int((x0 - 6) // CELL), 0):int((x0 + bw + 6) // CELL) + 1] += 100
    for t in range(0, int(length), CELL):
        px, py = start[0] + (a[0] - start[0]) * t / length, start[1] + (a[1] - start[1]) * t / length
        grid[min(int(py // CELL), grid.shape[0] - 1), min(int(px // CELL), grid.shape[1] - 1)] += 60
    return cost


def place_names(sheet, model, names):
    """Names around the model, each in the margin nearest to its thing, with a line to it. For the layout picture."""
    ys, xs = np.where(model)
    x0, x1, y0, y1 = xs.min(), xs.max(), ys.min(), ys.max()
    sides = {'left': [], 'right': [], 'top': [], 'bottom': []}
    for p, text in names:
        tw = sheet.d.textlength(text, font=sheet.f_text) / SS + 20
        room = {'left': x0 - 40, 'right': sheet.w - x1 - 40}
        d = {'left': p[0] - x0, 'right': x1 - p[0], 'top': p[1] - y0, 'bottom': y1 - p[1]}
        side = min((k for k in d if k in ('top', 'bottom') or room[k] > tw), key=lambda k: d[k])
        sides[side].append((p, text, tw))
    for side, items in sides.items():
        flat = side in ('top', 'bottom')
        items.sort(key=lambda i: i[0][0] if flat else i[0][1])
        # in a row, in the order of the things, and the row as a whole centred on them
        last, spots = -1e9, []
        for p, text, tw in items:
            v = max(p[0], last + tw / 2 + 10) if flat else max(p[1], last + 36)
            last = v + tw / 2 if flat else v
            spots.append(v)
        if items:
            k = 0 if flat else 1
            slide = sum(i[0][k] for i in items) / len(items) - sum(spots) / len(spots)
            lo = (items[0][2] / 2 + 6 if flat else 22) - spots[0]
            hi = ((sheet.w - items[-1][2] / 2 - 6) if flat else sheet.h - 22) - spots[-1]
            spots = [v + min(max(slide, lo), hi) for v in spots]
        for (p, text, tw), v in zip(items, spots):
            if flat:
                c = (v, y0 - 58 if side == 'top' else y1 + 58)
                start = (c[0], c[1] + (15 if side == 'top' else -15))
            else:
                c = (x0 - 34 - tw / 2 if side == 'left' else x1 + 34 + tw / 2, v)
                start = (c[0] + (tw / 2 if side == 'left' else -tw / 2), c[1])
            # Straight out of the model first, then over to the name: the line crosses as little as it can.
            knee = (p[0], y0 - 10 if side == 'top' else y1 + 10) if flat else (x0 - 10 if side == 'left' else x1 + 10, p[1])
            sheet._line(p, knee, 1.5)
            sheet._line(knee, start, 1.5)
            sheet.dot(p, 3.5)
            if TABLET:
                sheet.tablet([c[0] - tw / 2, c[1] - 15, c[0] + tw / 2, c[1] + 15])
            sheet.letters(c, text, 'mm')


PAD = 70   # free room kept around the parts and the marks when a picture is cut to size


def group_of(file):
    """The three pictures of a step share one camera and are cut the same."""
    return re.sub(r'-(before|exploded|after)\.png$', '', file)


def crops(scenes):
    """One box per step, or per single picture: what the parts and the marks of its pictures cover, plus PAD."""
    out = {}
    for s in scenes:
        folder, name = os.path.split(s['file'])
        path = os.path.join(ROOT, 'assets', folder, 'raw', name)
        if not os.path.exists(path):
            continue
        raw = np.asarray(Image.open(path).convert('RGB')).astype(int)
        ys, xs = np.where(np.abs(raw - BG).sum(axis=2) > 30)
        cam = Camera(s)
        pts = [cam(p) for p in mark_points(s['marks'])]
        x = ([xs.min(), xs.max()] if len(xs) else []) + [p[0] for p in pts]
        y = ([ys.min(), ys.max()] if len(ys) else []) + [p[1] for p in pts]
        if not x or not y:
            continue
        b = [min(x), min(y), max(x), max(y)]
        k = group_of(s['file'])
        o = out.get(k, b)
        out[k] = [min(o[0], b[0]), min(o[1], b[1]), max(o[2], b[2]), max(o[3], b[3])]
    for k, (x0, y0, x1, y1) in out.items():
        out[k] = [int(x0 - PAD), int(y0 - PAD), int(x1 + PAD), int(y1 + PAD)]
    return out


def mark_points(marks):
    pts = []
    for m in marks:
        pts += [p for pr in m['pts'] for p in pr] if m['t'] == 'arrows' else m['at'] if m['t'] in ('rings', 'label') else [m['at']]
    return pts


def scene(s, fonts, report, crop=None):
    """One picture of guide_shots.json: cut it to size, project its marks and draw them."""
    full = Camera(s)
    folder, name = os.path.split(s['file'])
    raw_path = os.path.join(ROOT, 'assets', folder, 'raw', name)
    image = Image.open(raw_path)
    x0, y0 = 0, 0
    if crop:
        x0, y0 = max(crop[0], 0), max(crop[1], 0)
        image = image.crop((x0, y0, min(crop[2], image.width), min(crop[3], image.height)))

    class cam:   # the camera of the cut picture
        scale = full.scale

        def __new__(cls, p):
            q = full(p)
            return (q[0] - x0, q[1] - y0)

    sheet = Sheet(image, fonts)
    raw = np.asarray(sheet.base.convert('RGB')).astype(int)
    model = np.abs(raw - BG).sum(axis=2) > 30
    amask = np.zeros(model.shape, bool)
    veil = lambda im: ((im.sum(axis=2) > 300) & (im.sum(axis=2) < 400) & (im.max(axis=2) - im.min(axis=2) < 25)).mean() > 0.25
    if veil(raw):
        report.append((1.0, s['file'], 'of the picture is under a veil, the mouse was on the Fusion browser. Not the parts'))
    actors = raw_path[:-4] + '.actors.png'
    if os.path.exists(actors):
        alone = Image.open(actors)
        if crop:
            alone = alone.crop((x0, y0, x0 + image.width, y0 + image.height))
        alone = np.asarray(alone.convert('RGB')).astype(int)
        amask = np.abs(alone - BG).sum(axis=2) > 30
        if veil(alone):
            report.append((1.0, s['file'], 'of the picture of the moved parts is under a veil, the mouse was on the Fusion browser. Not the parts'))
        hidden = amask & (np.abs(alone - raw).sum(axis=2) > 36)
        report.append((hidden.sum() / max(amask.sum(), 1), s['file'], 'of the moved parts'))
        for m in s['marks']:
            if m['t'] != 'label':
                continue
            lost = 0
            for p in m['at']:
                x, y = (int(v) for v in cam(p))
                a, h = amask[max(y - 9, 0):y + 10, max(x - 9, 0):x + 10], hidden[max(y - 9, 0):y + 10, max(x - 9, 0):x + 10]
                lost += a.sum() >= 6 and h.sum() > 0.6 * a.sum()
            if lost:
                report.append((1.0, s['file'], '%d of %d of "%s"' % (lost, len(m['at']), m.get('text'))))
    # On a picture with free room around the parts, a label also keeps off the part that is worked on.
    # a label keeps off the parts: off the moved ones most, off the bought parts named in this step as much
    clear = np.zeros(model.shape, bool)
    for b3 in s.get('clear', []):
        pts = [cam([b3[i], b3[j], b3[k]]) for i in (0, 3) for j in (1, 4) for k in (2, 5)]
        xs_, ys_ = [int(p[0]) for p in pts], [int(p[1]) for p in pts]
        clear[max(min(ys_), 0):max(max(ys_), 0), max(min(xs_), 0):max(max(xs_), 0)] = True
    grid = cells(model) * 12 + cells(amask | clear) * 60
    mark = lambda p, v: grid.__setitem__((min(max(int(p[1] // CELL), 0), grid.shape[0] - 1), min(max(int(p[0] // CELL), 0), grid.shape[1] - 1)), v + grid[min(max(int(p[1] // CELL), 0), grid.shape[0] - 1), min(max(int(p[0] // CELL), 0), grid.shape[1] - 1)])
    names = []
    for m in s['marks']:
        if m['t'] == 'rings':
            for k, p in enumerate(m['at']):
                c, r = cam(p), max(9, m['r'] * cam.scale)
                sheet.ring(c, r, m.get('under', [False] * len(m['at']))[k])
                for dx in (-r, 0, r):
                    for dy in (-r, 0, r):
                        mark((c[0] + dx, c[1] + dy), 30)
        elif m['t'] == 'arrows':
            for a, b in m['pts']:
                tail, tip = cam(a), cam(b)
                sheet.arrow(tail, tip, 2, 11, 7, 5)
                length = math.hypot(tip[0] - tail[0], tip[1] - tail[1])
                for t in range(0, int(length) + 1, 5):
                    mark((tail[0] + (tip[0] - tail[0]) * t / max(length, 1), tail[1] + (tip[1] - tail[1]) * t / max(length, 1)), 25)
                for dx in (-14, 0, 14):   # the seat an arrow points at stays free too
                    for dy in (-14, 0, 14):
                        mark((tip[0] + dx, tip[1] + dy), 25)
        elif m['t'] == 'name':
            names.append((cam(m['at']), m['text']))
        elif m['t'] == 'tag':
            p = cam(m['at'])
            c = sheet.clamp((p[0] + m.get('dx', 0), p[1] + m.get('dy', 0)), 30)
            if m.get('dx') or m.get('dy'):
                sheet._line(c, p, 2)
                sheet.dot(p)
            sheet.numbered(c, m['text'], m.get('label'))
    for m in s['marks']:
        if m['t'] == 'label':
            place_label(sheet, grid, amask, [cam(p) for p in m['at']], m['n'], m.get('text'))
    if names:
        place_names(sheet, model, names)
    # the checks: a label line through another tablet, a tablet over a moved part or a named bought part
    for p, q, who in sheet.lines:
        for b, other in sheet.tablets:
            if other != who and crosses(p, q, b, 0):
                report.append((1.0, s['file'], 'the line of "%s" crosses the tablet of "%s". Not the parts' % (who, other)))
    for b, who in sheet.tablets:
        x0, y0, x1, y1 = (int(v) for v in b)
        area = (amask | clear)[max(y0, 0):max(y1, 0), max(x0, 0):max(x1, 0)]
        if area.size and area.mean() > 0.05:
            report.append((1.0, s['file'], 'the tablet of "%s" lies %d %% on a moved or named part. Not the parts' % (who, area.mean() * 100)))
    sheet.save(os.path.join(ROOT, 'assets', folder, name))


def main():
    ap = argparse.ArgumentParser(description='Annotate the pictures of ASSEMBLY.md.')
    ap.add_argument('names', nargs='*', help='only the pictures whose name starts with one of these, for example s3 or i-')
    ap.add_argument('--font-dir', help='folder with the CommitMono font files, if they are not installed')
    args = ap.parse_args()
    fonts = (font(23 * SS, True, args.font_dir), font(21 * SS, False, args.font_dir))
    want = lambda name: not args.names or name.startswith(tuple(args.names))
    made = 0
    report = []
    scenes = json.load(open(os.path.join(HERE, 'guide_shots.json')))['scenes']
    box = crops([s for s in scenes if want(os.path.basename(group_of(s['file'])))])
    for s in scenes:
        if want(os.path.basename(s['file'])):
            scene(s, fonts, report, box.get(group_of(s['file'])))
            made += 1
    for share, file, what in sorted(report, reverse=True):
        if share > 0.08:
            if what.endswith('Not the parts'):
                print('%s: %s' % (file, what[:-len('. Not the parts')]))
            else:
                print('%3.0f %% %s hidden in %s' % (share * 100, what, file))
    print('%d pictures written' % made)


if __name__ == '__main__':
    main()
