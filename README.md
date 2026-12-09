# Make your own ray tracer! -- From Luna, Marley, and Kiera

Let's first install important tools!

**Commands for Mac users:**

```bash
xcode-select --install
brew install cmake
```

**Commands for Linux users:**

```bash
sudo apt update
sudo apt install -y build-essential cmake git
```

If this was done successfully, the following command will give a version number:

```bash
git --version
cmake --version
c++ --version
```

---

Great! Now we can download the ray tracer itself.

```bash
git clone https://github.com/marleythesinger/ray_trace.git
cd ray_trace
cmake -S . -B build             # sets up the build
cmake --build build             # compiles; makes the program build/raytracer
```

If no cmake, compile directly

---

## Render the image

```bash
./build/raytracer               # saves output.ppm (512x512, 3 spheres on a white floor)
```

## Open the image

```bash
open output.ppm                 # Mac
xdg-open output.ppm             # Linux
```

---

## Now let's make our own scene!

There are two ways you can do this.

### First is that we can make a scene file

```bash
cp docs/scenes/default.scene my.scene
```

This is the general template for defining your own specs for each shape.

```
sphere  cx cy cz   radius   r g b   reflectivity
plane   px py pz   nx ny nz   r g b   reflectivity
```

Example:

```
sphere 0.25 0.45 0.4   0.4   255 0 0   0.3
```

```bash
./build/raytracer my.scene -o my.ppm     # render it
open my.ppm                              # Mac  (Linux: xdg-open my.ppm)
```

Full list of settings: `docs/SCENE_FORMAT.md`

### Second option: you can also edit the file directly (needs C++!)

1. Open `src/main.cpp` and find the function `buildCustomScene()`.
2. Add, change or delete shapes, for example:

   ```cpp
   scene.addSphere(Vector3(0.5, 0.6, 0.3), 0.3, Color(255, 165, 0), 0.2);
                   // center                  radius  color            reflectivity
   scene.addPlane(Vector3(0, 0, 0), Vector3(0, 0, 1), Color(200, 200, 200), 0.4);
                 // point             normal            color                 reflectivity
   ```

3. Save and rebuild with the following command:

   ```bash
   cmake --build build
   ./build/raytracer --custom -o custom.ppm
   open custom.ppm                          # Mac  (Linux: xdg-open custom.ppm)
   ```

---

When you input your specs, remember that to make your shapes valid, you must make sure:

- Colors are 0-255. Reflectivity is 0 (matte) to 1 (mirror).
- y goes INTO the picture, so shapes need y > 0 to be seen.
- z is up. A sphere of radius r sits on the floor at z = r.

If the image is all sky blue, the shapes are outside the view.
If the image is very dark, you need to move the light up.

Note that changes to `main.cpp` needs rebuilding and scene files do not.

---

## List of commands

```bash
./build/raytracer                  # render the ready-to-render scene

./build/raytracer SCENE_FILE       # render a scene file

./build/raytracer --custom         # render buildCustomScene() from src/main.cpp
```

| Option | Description |
|---|---|
| `-o, --output FILE` | name of the output image (default: output.ppm) |
| `-h, --help` | show help |
