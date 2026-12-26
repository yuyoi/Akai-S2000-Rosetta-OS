# RS DRUMS

The drum kit from the Hex Girl trailer, made in code by `tools/drumkit.py` (no one's samples, no Akai data).
44.1 kHz, 16-bit, mono. Take them for anything: other samplers, games, pages.

| File | Key on the S2000 (RS DRUMS, program 10) |
|---|---|
| rs_kick.wav | 36 |
| rs_snare.wav | 38 |
| rs_clap.wav | 39 |
| rs_tom_lo.wav | 41 |
| rs_hat_cl.wav | 42 |
| rs_tom_hi.wav | 45 |
| rs_hat_op.wav | 46 |
| rs_crash.wav | 49 |

`python -I tools/drumkit.py wav` makes them again from the recipe (numpy + scipy). The toms are new; the rest
are the exact sounds from the trailer (same recipe, same random seed).
