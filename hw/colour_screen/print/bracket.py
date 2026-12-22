"""S2000 colour screen: bracket. Back plate = the old LCD board (slides on the four chassis tabs, one Akai screw). The new
screen slides in from the left, under two lips on each long edge, and gets ONE screw through its own top right hole.
Seen from the front: x right, y down, 0,0 = middle of the four cut-outs, z = towards the viewer, 0 = back. Prints back down."""
import sys, numpy as np, trimesh, manifold3d as m3
FIT = int(sys.argv[1]) if len(sys.argv) > 1 else 1     # 1 = snug, 2 = loose (that many dots in the middle square)
M, CS = m3.Manifold, m3.CrossSection
BW, BH = 86.4, 31.6; CX, CY = 79.2, (29.0, 28.6)[FIT - 1]; SLOT = 4.4; T = (1.6, 1.3)[FIT - 1]     # v2 12-19, after his test fit: slots 1.2 further apart (was 78) and 1.0 wider, plate longer to match. T assumed
BAR, THIN = 2.5, 1.7
SCR = (82.0, 26.0, 1.6)      # new screen board (thickness assumed)
OFF = (1.7, 1.0)             # middle of the screen from the middle of the mount: v1 fitted; x moved 0.5 with the new slots, so the screen stays where it was
S = 4.0                      # gap plate -> screen board, clears the tabs and the Akai screw head: ESTIMATE
HOLE = (80.1, 2.5); PILOT = (2.2, 2.6)[FIT - 1]   # screen's top right hole (~2.7); pilot for an M2 screw, drawn big: small holes shrink on the 0.8 nozzle
def box(x0, x1, y0, y1, z0, z1): return M.cube([x1 - x0, y1 - y0, z1 - z0]).translate([x0, y0, z0])
X, Y, b = BW / 2, BH / 2, THIN / 2
sx0, sy0 = OFF[0] - SCR[0] / 2, OFF[1] - SCR[1] / 2; sx1, sy1 = sx0 + SCR[0], sy0 + SCR[1]
p = box(-X, X, -Y, Y, 0, T) - box(-X + BAR, X - BAR, -Y + BAR, Y - BAR, -1, T + 1)
for x in (-20, 0, 20): p += box(x - b, x + b, -Y, Y, 0, T)
p += box(-X, X, -b, b, 0, T) + box(-5, 5, -5, 5, 0, T)
for u in (-1, 1):
    for w in (-1, 1): p += box(*sorted((u * 34.5, u * X)), *sorted((w * 9.15, w * Y)), 0, T)
R = 1.6 + S                                                          # where the screen board rests
hx, hy = sx0 + HOLE[0], sy0 + HOLE[1]
p += box(hx - 3.2, hx + 2.3, sy0 + .55, hy + 3.2, 0, R)                  # screw post
F = R + SCR[2]                                                     # front of the screen board
GAP = {1: (0.3, 0.3)[FIT - 1], -1: (0.3, 0.7)[FIT - 1]}                    # free space round the board edge, bottom / top edge
COVER = 0.6                  # how far a lip reaches in over the board; the glass starts ~1.0 in
for x in (-20, 20):                                                # rests + lips. Lip underside is 45 deg: no support
    for e, w, o in ((sy1, 1, Y), (sy0, -1, sy0 - GAP[-1] - 1.8)):      # board edge, outward direction, outer side of the wall
        wi, tip = e + w * GAP[w], e - w * COVER
        p += box(x - 4, x + 4, *sorted((e - w * 2.2, o)), 0, R)
        lip = CS([[[o, R - .01], [o, F + (1.6, 1.9)[FIT - 1]], [tip, F + (1.6, 1.9)[FIT - 1]], [tip, F + (.85, 1.2)[FIT - 1]], [wi, F + (-.05, .1)[FIT - 1]], [wi, R - .01]]], m3.FillRule.EvenOdd)
        p += M.extrude(lip, 8).rotate([90, 0, 90]).translate([x - 4, 0, 0])
for u in (-1, 1):
    for w in (-1, 1):
        p -= M.cylinder(T + .02, SLOT / 2, SLOT / 2, 48).translate([u * CX / 2, w * CY / 2, -.01])
        p -= box(u * CX / 2 - SLOT / 2, u * CX / 2 + SLOT / 2, *sorted((w * CY / 2, w * 20)), -.01, T + .01)
p -= M.cylinder(R + 2, PILOT / 2, PILOT / 2, 40).translate([hx, hy, -1])
for k in range(FIT): p -= box(-4.2 + 4.8 * k, -.6 + 4.8 * k, .6, 4.2, -1, T + 1)
# checks: the screen board, and where the three hook tabs may be in front of the plate (1.4 wide, 2 mm in, 3.5 forward).
# The top right tab is a flat flange behind the plate: there only the screw head counts
scr = box(sx0, sx1, sy0, sy1, R + .001, F); tabs = M()
for u in (-1, 1):
    for w in ((1,) if u > 0 else (-1, 1)): tabs += box(u * CX / 2 - .7, u * CX / 2 + .7, *sorted((w * 10.8, w * 16)), T + .01, T + 3.5)
glass = box(sx0 + 4, sx0 + 75, sy0 + .95, sy1 - .95, F + .001, F + 2.4); slide = M.batch_hull([scr, scr.translate([-90, 0, 0])]); sg = M.batch_hull([glass, glass.translate([-90, 0, 0])])
head = M.cylinder(2.5, 3, 3, 40).translate([CX / 2, -14.5, T + .01])
for n, q in (("screen board", scr), ("glass", glass), ("board sliding in", slide), ("glass sliding in", sg), ("tabs", tabs), ("Akai screw head", head)): print("overlap with", n, round((p ^ q).volume(), 3), "mm3")
print("sliding screen vs tabs", round((slide ^ tabs).volume(), 3), " front of the glass", round(F + 2.4, 1), "mm in front of the plate's back")
g = p.to_mesh(); v = np.array(g.vert_properties)[:, :3].astype(float); f = np.array(g.tri_verts)
mv = {int(a): int(c) for a, c in zip(g.merge_from_vert, g.merge_to_vert)}
f = np.vectorize(lambda k: mv.get(int(k), int(k)))(f)
t = trimesh.Trimesh(v, f, process=False); t.remove_unreferenced_vertices()
# y points down here, so this frame is left handed: mirror for a true part
t.vertices[:, 1] *= -1; t.invert(); t.export(f"bracket_{FIT}.stl")
print("watertight", t.is_watertight, "volume", round(t.volume), "bodies", t.body_count, "size", t.extents.round(2), "g solid", round(t.volume * 1.27e-3, 2), "screw hole at", round(hx, 1), round(hy, 1))
