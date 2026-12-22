# Printed parts

PETG, 0.4 nozzle, 0.3 mm layers, 2 walls, 15% infill, tree supports on, 240 °C nozzle, 80 °C bed.

## Rosetta ESP box
- `esp_box.stl`: the box for the ESP32-S3 panel board (the one in use).
- `esp_box.py`: makes it (Python: numpy, trimesh, manifold3d). Outer brim helps.

## S2000 screen holder (bracket)
Replaces the old LCD's mount: the back plate slides onto the four chassis tabs and takes the one Akai screw.
The new screen slides in from the left under two lips on each long edge and gets one screw through its top right hole.
- `bracket_snug.stl`: tight fit for the screen board.
- `bracket_loose.stl`: a bit looser, if the snug one is too tight on your printer.
- `bracket.py`: makes them (`python bracket.py 1` = snug, `2` = loose). Prints back down.
