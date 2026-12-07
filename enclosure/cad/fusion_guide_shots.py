"""Raw pictures for ASSEMBLY.md, taken in the Fusion file komorebi-assembly-guide.

komorebi-assembly-guide links komorebi-box and the hex key `Alan Wrench`.
Every picture is one scene of guide_shots.json: which occurrences are
visible, the camera, and the parts that are pulled apart for an exploded
view.

Nothing in the linked files is touched. Visibility is an override in
komorebi-assembly-guide and is put back. The key model must be a flat
file, its body in the root component, as it is now. A part that moves in
an exploded view is a copy of its bodies, added for the one picture and
deleted again.

Run main() with komorebi-assembly-guide open, and komorebi-box open in a
second tab. The raw pictures land in assets/<folder>/raw, the marks come
from annotate_assembly.py.

Loader for the Fusion script runner:

    import os

    def run(_context):
        p = '/Users/saurabhdatta/Documents/Projects/pi_pico_komorebi/enclosure/cad/fusion_guide_shots.py'
        g = {'__file__': p}
        exec(compile(open(p).read(), p, 'exec'), g)
        print('\n'.join(g['main'](os.path.dirname(os.path.dirname(p)))))
"""
import json
import math
import os
import tempfile
import time

import adsk.core
import adsk.fusion


def main(repo, only=None, log_path=None, contains=None, skip=()):
    app = adsk.core.Application.get()
    spec = json.load(open(os.path.join(repo, 'cad', 'guide_shots.json')))
    was = app.activeDocument
    doc = None
    for d in app.documents:
        if d.name == spec['file']:
            try:
                d.documentReferences.count
                doc = d
            except RuntimeError:
                pass
    # While the mouse rests on a part in the browser, Fusion lights that part up and draws ghosts of what
    # is hidden in it. That veil got into pictures. Going to another open file and back clears it.
    # The mouse can come back at any time, so this is done right before every picture.
    other = None
    for d in app.documents:
        if d != doc:
            try:
                d.documentReferences.count
            except RuntimeError:
                continue
            other = d
            break

    def unveil():
        if other:
            other.activate()
            adsk.doEvents()
        if app.activeDocument != doc:
            doc.activate()
            adsk.doEvents()
        return app.activeViewport

    if doc is None:
        raise RuntimeError('%s is not open' % spec['file'])
    unveil()
    if app.activeDocument.name != spec['file']:
        raise RuntimeError('active document is %s, not %s' % (app.activeDocument.name, spec['file']))
    des = adsk.fusion.Design.cast(doc.products.itemByProductType('DesignProductType'))
    root = des.rootComponent
    vp = app.activeViewport
    roots = {o.name: o for o in root.occurrences}
    base = roots[spec['root']]
    log = open(log_path, 'a') if log_path else None
    t0 = time.time()
    done = []

    def say(text):
        done.append(text)
        if log:
            log.write(text + '\n')
            log.flush()

    cache = {}

    def find(path):
        if path not in cache:
            parent = path.rsplit('/', 1)[0] if '/' in path else None
            kids = find(parent).childOccurrences if parent else base.childOccurrences
            for o in kids:
                cache[(parent + '/' if parent else '') + o.name] = o
        return cache[path]

    changed = {}

    def apply(show, hide):
        show, hide = set(show), set(hide)
        partly = set()
        for p in show:
            parts = p.split('/')
            for i in range(1, len(parts)):
                partly.add('/'.join(parts[:i]))
        with_hidden = set(h.rsplit('/', 1)[0] for h in hide if '/' in h)
        seen = set()

        def setv(path, occ, on):
            seen.add(path)
            if occ.isLightBulbOn != on:
                changed.setdefault(path, occ.isLightBulbOn)
                occ.isLightBulbOn = on

        def walk(occ, path):
            if path in hide:
                setv(path, occ, False)
            elif path in show:
                setv(path, occ, True)
                if path in with_hidden:
                    for c in occ.childOccurrences:
                        cp = path + '/' + c.name
                        setv(cp, c, changed.get(cp, c.isLightBulbOn) if cp not in hide else False)
            elif path in partly:
                setv(path, occ, True)
                for c in occ.childOccurrences:
                    walk(c, path + '/' + c.name)
            else:
                setv(path, occ, False)

        for o in base.childOccurrences:
            cache[o.name] = o
            walk(o, o.name)
        for path in [p for p in changed if p not in seen]:
            find(path).isLightBulbOn = changed.pop(path)

    def gather(occ, out):
        for b in occ.bRepBodies:
            if b.isLightBulbOn:
                out.append((b, occ))
        for c in occ.childOccurrences:
            if c.isLightBulbOn:
                gather(c, out)
        return out

    V = lambda v: adsk.core.Vector3D.create(*v)
    P = lambda p: adsk.core.Point3D.create(*[c / 10 for c in p])
    cross = lambda a, b: [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]

    def tool_matrix(tool, tip, d, right, scale=None):
        x = [-c for c in d]
        y = list(right) if abs(d[1]) > 0.7 else [0.0, 1.0, 0.0]
        k = sum(x[i] * y[i] for i in range(3))
        y = [y[i] - k * x[i] for i in range(3)]
        n = math.sqrt(sum(c * c for c in y))
        y = [c / n for c in y]
        m = adsk.core.Matrix3D.create()
        m.setToAlignCoordinateSystems(P(tool['tip']), V(tool['axis']), V(tool['arm']), V(cross(tool['axis'], tool['arm'])), P(tip), V(x), V(y), V(cross(x, y)))
        k = scale or tool.get('scale', 1.0)
        if k != 1.0:
            # shrink the key about its tip, so the 4 mm model looks like the key that fits the screw
            grow = adsk.core.Matrix3D.create()
            for i in range(3):
                grow.setCell(i, i, k)
                grow.setCell(i, 3, tip[i] / 10 * (1 - k))
            m.transformBy(grow)
        return m

    looks, face_looks = {}, {}
    tints = {}

    def tint(rgb):
        name = 'Guide tint %d %d %d' % tuple(rgb)
        local = des.appearances.itemByName(name)
        if not local:
            src = des.appearances.itemByName('Plastic - Matte (Yellow)') or des.appearances.item(0)
            local = des.appearances.addByCopy(src, name)
            for prop in local.appearanceProperties:
                if prop.objectType == adsk.core.ColorProperty.classType():
                    prop.value = adsk.core.Color.create(rgb[0], rgb[1], rgb[2], 255)
        return local

    plain = base.appearance.name if base.appearance else None

    def paint(body, src, occ, faces):
        # The colour of a part is set on its component. A linked body only reports the colour of the outermost
        # occurrence, which is the plain default. So: the innermost occurrence that has another colour than
        # that default wins, and if there is none, the body's own colour in its own file.
        nat = src.nativeObject or src
        a, first = nat.appearance, occ
        # A colour set on the body itself is what Fusion shows, whatever its occurrence carries.
        own = nat.appearanceSourceType == adsk.core.AppearanceSourceTypes.BodyAppearanceSource
        while occ and not own:
            if occ.appearance and occ.appearance.name != plain:
                a = occ.appearance
                break
            occ = occ.assemblyContext
        if not a:
            return
        occ = first
        if a.name in tints:
            # A circuit board made in Fusion Electronics shows its solder mask in a colour that the copy
            # does not get. guide_shots.json can name the colour for such a part.
            body.appearance = tint(tints[a.name])
            return
        if a.name not in looks:
            local = des.appearances.itemByName(a.name)
            if not local:
                try:
                    local = des.appearances.addByCopy(a, a.name)
                except RuntimeError:
                    local = None
            looks[a.name] = local
        if looks[a.name]:
            body.appearance = looks[a.name]
        # Parts that came in as STEP files can carry their colours on single faces. A copy loses them,
        # so they are put back face by face. The copy keeps the order of the faces. That is slow, a
        # circuit board took six to twelve minutes, so it is only done in the pictures that have "faces"
        # set in guide_shots.json.
        nat = src.nativeObject or src
        if not faces:
            return
        key = nat.entityToken
        if key not in face_looks:
            face_looks[key] = [(i, f.appearance) for i, f in enumerate(nat.faces)
                               if f.appearanceSourceType == adsk.core.AppearanceSourceTypes.FaceAppearanceSource and f.appearance]
        if face_looks[key] and body.faces.count == nat.faces.count:
            for i, fa in face_looks[key]:
                if fa.name not in looks:
                    local = des.appearances.itemByName(fa.name)
                    if not local:
                        try:
                            local = des.appearances.addByCopy(fa, fa.name)
                        except RuntimeError:
                            local = None
                    looks[fa.name] = local
                if looks[fa.name]:
                    body.faces.item(i).appearance = looks[fa.name]

    tbm = adsk.fusion.TemporaryBRepManager.get()
    # The key is parked 5 m away from the model and switched off: with the perspective camera it
    # showed as a tiny key in the distance. Its copies are made from its bodies, which stay on.
    parked = False
    for t in spec['tools'].values():
        o = roots[t['occ']]
        if o.isLightBulbOn:
            o.isLightBulbOn = False
        if abs(o.transform2.translation.x + 500) > 1:
            m = adsk.core.Matrix3D.create()
            m.translation = V([-500, -500, -500])
            o.transform2 = m
            parked = True
    if parked and des.snapshots.hasPendingSnapshot:
        des.snapshots.add()

    def glyphs_off():
        """Joints, joint origins, sketches, construction geometry and canvases draw marks into the
        picture, a joint of the encoder did. They are switched off in the context of this file, as
        overrides: the linked files keep theirs."""
        root.isOriginFolderLightBulbOn = False
        n = 0
        for comp in des.allComponents:
            things = []
            for coll in (comp.joints, comp.asBuiltJoints, comp.jointOrigins, comp.sketches, comp.constructionPlanes,
                         comp.constructionAxes, comp.constructionPoints, comp.canvases):
                things += [x for x in coll]
            if not things:
                continue
            occs = list(root.allOccurrencesByComponent(comp)) if comp != root else [None]
            for occ in occs:
                for x in things:
                    p = x.createForAssemblyContext(occ) if occ else x
                    if p.isLightBulbOn:
                        p.isLightBulbOn = False
                        n += 1
        return n

    say('%d glyphs switched off' % glyphs_off())

    def shot(s):
        folder, name = os.path.split(s['file'])
        out = folder if os.path.isabs(folder) else os.path.join(repo, 'assets', folder, 'raw')
        os.makedirs(out, exist_ok=True)
        px = s.get('px', [1000, 750])
        a, e = math.radians(s['az']), math.radians(s['el'])
        d = (math.cos(e) * math.cos(a), math.sin(e), math.cos(e) * math.sin(a))
        n = math.hypot(d[0], d[2])
        right = (d[2] / n, 0.0, -d[0] / n)
        apply(s['show'], s.get('hide', []))
        tints.clear()
        tints.update(s.get('tints', {}))
        dimmed = []
        for path, keep in s.get('bodies', {}).items():
            for b in find(path).bRepBodies:
                if b.isLightBulbOn and b.name not in keep:
                    b.isLightBulbOn = False
                    dimmed.append(b)
        feature = None
        if s.get('actors'):
            copies = []
            for actor in s['actors']:
                if 'tool' in actor:
                    tool = spec['tools'][actor['tool']]
                    m = tool_matrix(tool, actor['tip'], actor['dir'], actor.get('arm', right), actor.get('scale'))
                    copies += [(b.nativeObject, o, m, False) for b, o in gather(roots[tool['occ']], [])]
                    continue
                else:
                    m = adsk.core.Matrix3D.create()
                    m.translation = V([c / 10 for c in actor['move']])
                    src = find(actor['src'])
                copies += [(b, o, m, s.get('faces', False)) for b, o in gather(src, [])]
            feature = root.features.baseFeatures.add()
            feature.startEdit()
            for b, o, m, faces in copies:
                t = tbm.copy(b)
                tbm.transform(t, m)
                root.bRepBodies.add(t, feature)
            feature.finishEdit()
            if feature.bodies.count == len(copies):
                for i, (b, o, m, faces) in enumerate(copies):
                    paint(feature.bodies.item(i), b, o, faces)
        t = [c / 10 for c in s['target']]
        for actor in s.get('actors', []):
            # a moved part shows as its copy. If its original still shows, it is in the picture twice.
            if 'src' in actor and find(actor['src']).isVisible:
                raise RuntimeError('%s: the original of %s is visible' % (s['file'], actor['src']))

        def take(path):
            # Fusion keeps this file in perspective: an orthographic camera set by script comes back as a
            # perspective one, and the extents are ignored. So the camera is a narrow perspective one,
            # FOV radians from top to bottom of the picture, and the eye distance sets the zoom.
            # annotate_assembly.py projects the marks with the same camera.
            vp = unveil()
            cam = vp.camera
            cam.cameraType = adsk.core.CameraTypes.PerspectiveCameraType
            cam.perspectiveAngle = s['fov']
            cam.isSmoothTransition = False
            vp.camera = cam   # the angle first: Fusion moves the eye when the angle changes
            dist = s['width'] / 10 * px[1] / px[0] / 2 / math.tan(s['fov'] / 2)
            cam = vp.camera
            cam.target = adsk.core.Point3D.create(*t)
            cam.eye = adsk.core.Point3D.create(t[0] + d[0] * dist, t[1] + d[1] * dist, t[2] + d[2] * dist)
            cam.upVector = adsk.core.Vector3D.create(0, 1, 0)
            cam.isSmoothTransition = False
            vp.camera = cam
            vp.refresh()
            adsk.doEvents()
            adsk.doEvents()
            return vp.saveAsImageFile(path, px[0], px[1])

        ok = take(os.path.join(out, name))
        if feature:
            # the same view with only the moved parts and the key: annotate_assembly.py reads from it
            # where they are, to keep the labels off them and to see if something hides them
            base.isLightBulbOn = False
            take(os.path.join(out, name[:-4] + '.actors.png'))
            base.isLightBulbOn = True
            feature.deleteMe()
        for b in dimmed:
            b.isLightBulbOn = True
        say('%s %s %d moved, %.1f s' % (s['file'], ok, len(s.get('actors', [])), time.time() - t0))

    todo = [s for s in spec['scenes'] if (not only or s['file'].startswith(tuple(only))) and (not contains or contains in s['file'])
            and not any(k in s['file'] for k in skip)]
    if todo:
        # the first picture after a camera jump can come out wrong, so one is taken outside the repo and thrown away
        scratch = tempfile.mkdtemp()
        first = dict(todo[0], file=os.path.join(scratch, '_first.png'), actors=[])
        shot(first)
        done.pop()
    for s in todo:
        shot(s)
    for path, on in changed.items():
        find(path).isLightBulbOn = on
    say('%d pictures, %.1f s' % (len(todo), time.time() - t0))
    if log:
        log.close()
    if was != doc:
        was.activate()
    return done


def run(context):
    repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    lines = main(repo)
    adsk.core.Application.get().userInterface.messageBox(lines[-1])
