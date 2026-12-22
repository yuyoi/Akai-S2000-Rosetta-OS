"""Open sleeve for the ESP32-S3 devkit (2x22 pins, pins down, wires soldered, no DuPont plugs). Glue the floor down, slide the board in.
v2 12-19, his call: longer, more room for the wires, both ends open (antenna one side, USB the other). A low sill on the floor stops the board
at the antenna end. Prints standing on that end: no overhangs. x across, y up from the floor, z = slide direction, 0 = antenna end."""
import numpy as np, trimesh, manifold3d as m3
W, H, D = 29.5, 17.0, 61.3   # room inside. Board size NOT measured: these boards come 25.4-28.5 wide, 57-70 long (USB end sticks out)
SILL = 2.5                   # height of the stop
T, LIP = 1.7, 4.6            # wall = 2 lines on the 0.8 nozzle; lips reach in over the board's edges, the metal can sits between them
M, CS = m3.Manifold, m3.CrossSection
o, ins = W / 2 + T, W / 2
ring = CS.square([2*o, H + 2*T]).translate([-o, -T]) - CS.square([W, H]).translate([-ins, 0]) - CS.square([W - 2*LIP, 9]).translate([-ins + LIP, H - .01])
p = M.extrude(ring, D + T)
end = CS.square([2*o, SILL + T]).translate([-o, -T])
p += M.extrude(end, T)
for w in (25.4, 28.5):       # the board lying on its pins' tips, and lifted 3.5 by the wires
    for up in (0, 3.5):
        b = M.cube([w, 1.6, 70]).translate([-w/2, 8.5 + up, T + .2]) + M.cube([18.2, 3.4, 26]).translate([-9.1, 10.1 + up, T + .2])
        for s in (-1, 1): b += M.cube([.7, 8.5, 54]).translate([s*(w/2 - 1.27) - .35, up + .01, T + 2])
        print("board", w, "up", up, "overlap mm3", round((p ^ b).volume(), 3), "| grip under each lip if pushed to one side:", round(LIP - (W - w), 1), "mm")
g = p.to_mesh(); v = np.array(g.vert_properties)[:, :3].astype(float); f = np.array(g.tri_verts)
mv = {int(a): int(b) for a, b in zip(g.merge_from_vert, g.merge_to_vert)}; f = np.vectorize(lambda k: mv.get(int(k), int(k)))(f)
t = trimesh.Trimesh(v, f, process=False); t.remove_unreferenced_vertices(); t.export("esp_box.stl")
print("watertight", t.is_watertight, "size", t.extents.round(1), "g", round(t.volume*1.27e-3, 1))
