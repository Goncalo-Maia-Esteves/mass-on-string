# Mass on string

GTK 3 simulation of masses, springs and a pulley.

## Requirements

- `gcc`, `make` and `pkg-config`
- GTK 3 development files: `gtk3` on Arch, `libgtk-3-dev` on Debian/Ubuntu

## Build and run

```bash
make        # build mass_on_string
make run    # build if needed, then run
make clean  # remove the binary
```

Run the program from this folder, since it loads its button icons from `Imagens/` by relative path.

## Display backend

The program always runs through X11 (XWayland on a Wayland session). Native Wayland with fractional monitor scaling makes GTK 3 register clicks away from the cursor.
