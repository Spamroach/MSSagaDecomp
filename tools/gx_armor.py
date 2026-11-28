"""GX-9900 armor authored in the bind space of the c005 MS Saga Gundam.

+X is the suit's left, +Y up, +Z forward. Dimensions are original game units.
The node tags and world transforms come from md00_00, not from this drawing.
"""
from collections import defaultdict

import numpy as np


class Armor:
    """A bevelled convex armor panel with a faceted surface and native texture UVs."""
    def __init__(self):
        self.groups = defaultdict(list)

    def rings(self, role, rings):
        rings = np.asarray(rings, dtype=float)
        center = rings.reshape(-1, 3).mean(axis=0)
        n = rings.shape[1]

        def face(points):
            points = np.array(points)
            normal = np.cross(points[1] - points[0], points[2] - points[0])
            length = np.linalg.norm(normal)
            if length < 1e-7:
                return
            normal /= length
            if normal @ (points.mean(axis=0) - center) < 0:
                points = points[::-1]
                normal *= -1
            # UVs stay inside the textured face. Preserve the small shaded border.
            axis = np.argmax(np.abs(normal))
            plane = np.delete(points, axis, axis=1)
            uv = (plane - plane.min(axis=0)) / np.maximum(np.ptp(plane, axis=0), 1e-5)
            uv = uv * 0.82 + 0.09
            v = np.column_stack((points, uv, np.tile(normal, (len(points), 1)),
                                 np.tile([0, 0, 0, 255], (len(points), 1))))
            for j in range(1, len(v) - 1):
                self.groups[role].append(v[[0, j, j + 1]])

        face(rings[0])
        face(rings[-1])
        for a, b in zip(rings, rings[1:]):
            for i in range(n):
                j = (i + 1) % n
                face([a[i], a[j], b[j], b[i]])

    def panel(self, role, outline, z0, z1, bevel=0.10):
        xy = np.array(outline, dtype=float)
        middle = xy.mean(axis=0)
        narrow = middle + (xy - middle) * (1 - bevel)
        def layer(shape, z):
            return np.column_stack((shape, np.full(len(shape), z)))
        self.rings(role, [layer(narrow, z0), layer(xy, z0 + (z1 - z0) * .18),
                          layer(xy, z1 - (z1 - z0) * .22), layer(narrow, z1)])

    def beam(self, role, a, b, width, depth, tip=1):
        a, b = np.array(a), np.array(b)
        axis = (b - a) / np.linalg.norm(b - a)
        side = np.cross(axis, [0, 0, 1])
        side /= np.linalg.norm(side)
        side *= width * 0.5
        back = np.cross(axis, side)
        back *= depth * .5 / np.linalg.norm(back)
        ring = np.array([side + back*.6, side*.7 + back, -side*.7 + back,
                         -side + back*.6, -side - back*.6, -side*.7 - back,
                         side*.7 - back, side - back*.6])
        self.rings(role, [a + ring, b + ring * tip])

    def paired(self, role, outline, z0, z1, bevel=.10):
        for sign in (-1, 1):
            self.panel(role, [(sign*x, y) for x, y in outline], z0, z1, bevel)


def gx_elements(tag):
    a = Armor()
    if tag == 2:
        # A faceted helmet crown wraps around the visor. The neck pivot and helmet
        # height are taken from the donor, with the lower cheeks open at the front.
        radians = np.arange(12) * (2*np.pi/12) + np.pi/12
        a.rings("white", [np.column_stack((rx*np.cos(radians), np.full(12,y),
                                          offset+rz*np.sin(radians)))
                          for y,rx,rz,offset in [(7.14,1.27,1.16,-.16),(7.56,1.39,1.29,-.15),
                                                (8.66,1.39,1.37,-.08),(9.24,1.16,1.19,-.12),
                                                (9.56,.73,.94,-.12),(9.68,.38,.64,-.17)]])
        a.panel("metal",[(-1.16,8.57),(0,8.45),(1.16,8.57),(1.09,8.02),
                         (.55,7.79),(-.55,7.79),(-1.09,8.02)],.98,1.41)
        a.paired("white",[(.92,8.48),(1.31,8.71),(1.40,8.42),(1.34,7.48),
                          (.99,7.03),(.82,7.18),(.86,7.83)],.10,1.24)
        a.paired("metal",[(1.14,8.22),(1.30,8.31),(1.29,7.74),(1.16,7.65)],1.21,1.28)
        a.panel("white",[(-.78,7.98),(-.33,8.12),(0,8.04),(.33,8.12),
                         (.78,7.98),(.69,7.43),(.35,7.14),(0,7.03),(-.35,7.14),(-.69,7.43)],1.10,1.61,.17)
        a.panel("red",[(-.22,7.35),(0,7.50),(.22,7.35),(.18,7.04),
                       (0,6.93),(-.18,7.04)],1.43,1.74)
        for y in [7.76,7.90]:
            a.paired("metal",[(.02,y+.033),(.28,y-.007),(.28,y-.046),(.02,y-.009)],1.605,1.635)
        # Four vanes in two pairs. Their tips stay within the donor head envelope.
        for tipx, tipy, tipz in [(2.02, 9.63, .35), (1.00, 9.88, .26)]:
            for sign in (-1, 1):
                a.beam("gold", [sign*.10, 8.58, 1.66], [sign*tipx, tipy, tipz],
                       .31, .18, .025)
        a.panel("gold", [(-.48,8.80),(0,8.57),(.48,8.80),(.25,8.38),(0,8.25),(-.25,8.38)],1.40,1.76)
        a.panel("red", [(-.25,9.42),(.25,9.42),(.31,8.80),(0,8.61),(-.31,8.80)],.81,1.44)
        a.panel("green", [(-.14,9.25),(.14,9.25),(.14,8.98),(-.14,8.98)],1.40,1.48)
        a.paired("green", [(.10,8.28),(.94,8.48),(.79,8.22),(.20,8.12)],1.405,1.46)
        a.paired("white",[(.12,8.54),(.84,8.75),(1.19,8.67),(1.03,8.49),
                          (.20,8.29)],1.20,1.48)
    elif tag == 3:
        a.panel("red", [(-1.22,6.29),(1.22,6.29),(1.04,5.60),(.55,5.28),(-.55,5.28),(-1.04,5.60)],-.76,1.00)
        a.panel("teal", [(-1.60,6.72),(-1.13,7.02),(1.13,7.02),(1.60,6.72),
                         (1.44,6.03),(.61,5.77),(0,5.41),(-.61,5.77),(-1.44,6.03)],-.89,1.17)
        a.panel("white", [(-1.19,6.88),(-.85,7.03),(.85,7.03),(1.19,6.88),
                          (.55,6.66),(0,6.56),(-.55,6.66)],.11,1.33)
        a.panel("metal", [(-.58,6.43),(.58,6.43),(.37,5.92),(0,5.71),(-.37,5.92)],1.14,1.47)
        a.panel("green", [(-.47,6.36),(.47,6.36),(.28,5.98),(0,5.82),(-.28,5.98)],1.43,1.58)
        for role, shape, z0,z1 in [
                ("gold",[(.62,6.51),(1.40,6.72),(1.48,6.43),(.71,6.20)],1.04,1.32),
                ("dark",[(.76,6.47),(1.33,6.61),(1.37,6.47),(.80,6.32)],1.30,1.34),
                ("red",[(.59,5.87),(1.32,6.09),(1.21,5.60),(.65,5.41)],.85,1.22),
                ("metal",[(.89,5.81),(.98,5.89),(1.08,5.86),(1.12,5.76),(1.02,5.70),(.92,5.72)],1.19,1.27)]:
            a.paired(role,shape,z0,z1)
    elif tag == 4:
        a.panel("metal", [(-.93,6.75),(-.64,7.12),(.80,7.12),(1.06,6.63),
                          (.78,5.46),(-.66,5.43)],-1.73,-.81)
        # Folded Satellite System; all hardware follows the original backpack frame.
        for outline, z in [
                ([(.20,6.48),(.66,9.14),(1.48,11.72),(1.82,11.97),(1.75,6.63)],-2.15),
                ([(.35,6.65),(1.70,6.98),(1.55,10.88),(1.25,11.10),(.45,8.34)],-2.38),
                ([(.49,6.21),(1.12,7.02),(5.91,7.59),(5.35,6.70),(2.24,6.00)],-2.10),
                ([(.56,5.91),(1.27,6.45),(5.38,7.00),(4.64,6.23),(1.66,5.76)],-2.35)]:
            a.panel("metal", outline,z-.12,z+.01,.05)
            a.panel("white", outline,z,z+.18,.08)
        a.beam("metal",[-1.45,7.75,-1.50],[3.94,2.27,-2.13],.50,.52)
        a.beam("white",[-1.37,7.66,-1.49],[3.56,2.65,-2.11],.56,.56,.81)
        a.beam("metal",[3.52,2.69,-2.11],[4.09,2.09,-2.17],.48,.48,.91)
    elif tag in (19,20):
        sign = -1 if tag == 19 else 1
        def plate(role, points, z0, z1):
            a.panel(role, [(sign*x,y) for x,y in points],z0,z1)
        plate("metal",[(1.63,6.66),(2.78,7.30),(3.23,7.55),(3.12,6.92),
                       (2.58,6.33),(1.75,6.04)],-.71,.52)
        plate("white",[(1.62,6.78),(2.00,7.16),(3.19,7.55),(3.08,7.06),
                       (2.51,6.59),(2.13,6.12),(1.75,6.21)],-.67,.70)
        plate("metal",[(2.65,7.06),(3.22,7.53),(3.08,7.04),(2.55,6.60)],.60,.72)
        for k in range(3):
            x=2.62+.14*k
            plate("dark",[(x,6.77+.14*k),(x+.05,6.79+.14*k),
                          (x+.22,7.08+.14*k),(x+.17,7.06+.14*k)],.71,.74)
    elif tag in (9,10):
        s=-1 if tag==9 else 1
        a.panel("white",[(s*x,y) for x,y in [(.18,5.37),(1.03,5.30),(1.30,4.09),
                         (.72,3.91),(.27,4.36)]],.73,1.49,.14)
    elif tag in (22,29):
        s=-1 if tag==22 else 1
        a.panel("teal",[(s*x,y) for x,y in [(1.75,4.38),(2.52,4.40),(2.59,4.08),
                         (2.41,3.97),(1.69,4.04)]],-.35,.53)
    elif tag in (13,14):
        x = -.88 if tag==13 else .88
        a.panel("red",[(x-.21,3.18),(x+.21,3.18),(x,2.94)],.72,.85)
        a.panel("metal",[(x-.08,1.91),(x+.09,1.91),(x+.08,1.41),(x,1.33),(x-.09,1.42)],.65,.80)
    elif tag in (17,18):
        x=-.86 if tag==17 else .86
        a.panel("white",[(x-.63,1.53),(x+.63,1.53),(x+.81,.91),(x+.60,.77),
                         (x-.60,.77),(x-.81,.91)],-.45,1.39,.18)
    return a.groups


def keep_source(tag, name):
    if tag in (2, 4, 9, 10, 17, 18, 19, 20):
        return False
    if tag == 3:
        return name == "c005gr04"  # axles at both shoulders
    if tag == 8:
        return name not in ("c005gr08","c005gr09","c005gr10")
    return True
