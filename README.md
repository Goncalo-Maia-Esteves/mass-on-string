# Mass on string

GTK 3 simulation of masses, springs and a pulley. This was my first programming
project, written in 2021, in the first year of my Bachelor's in Engineering Physics
at Instituto Superior Técnico, Lisbon, for the "Programação" course, whose aim was to
teach C.

![The app: the mass, spring and pulley system on the left, its parameters below, and live graphs of position, velocity and pulley angle on the right](docs/screenshot.png)

## Requirements

- `gcc`, `make` and `pkg-config`
- GTK 3 development files: `gtk3` on Arch, `libgtk-3-dev` on Debian/Ubuntu

## Build and run

From the project folder, `mass_on_string/`:

```bash
make             # build mass_on_string
./mass_on_string # run the app
make run         # build and run
make clean       # remove the binary
```
