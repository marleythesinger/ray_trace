# Make your own ray tracer! -- From Luna, Marley, and Kiera

Our ray tracer renders spheres and planes with shadows, shiny highlights and reflections, and saves the picture as a `.ppm` image.

**Tip:** every gray box with Terminal commands can be copied. Paste one box at a time, press Return, and wait for it to finish before the next one.

---

## Step 1: Install the tools (only once)

You need **git** and a **C++ compiler**.

**On a Mac:**

```bash
xcode-select --install
```

A window pops up. Click **Install**. If it says the tools are already installed, you're all set.

**On Linux (Ubuntu / Debian):**

```bash
sudo apt update
sudo apt install -y build-essential git
```

**Check it worked.** Each command should print a version number:

```bash
git --version
```

```bash
c++ --version
```

---

## Step 2: Download and build the ray tracer

Always start from a **fresh copy** of the project. The build compiles every `.cpp` file in the folder, so an old or edited copy with extra files in it can fail to build.

Go to your Desktop:

```bash
cd ~/Desktop
```

Download a clean copy into a new folder called `ray_trace_fresh`:

```bash
git clone https://github.com/marleythesinger/ray_trace.git ray_trace_fresh
```

Move into that folder. **Run every command after this from inside this folder.**

```bash
cd ray_trace_fresh
```

Build the program. It takes a few seconds and prints nothing if it worked:

```bash
mkdir -p build
c++ -std=c++17 -O2 *.cpp -o build/raytracer
```

**Check you have a clean copy:**

```bash
ls *.cpp
```

You should see exactly these 9 files: `Camera.cpp Color.cpp Plane.cpp Ray.cpp Renderer.cpp Scene.cpp Sphere.cpp Vector.cpp main.cpp`.

**If `git clone` says `destination path 'ray_trace_fresh' already exists`**, you've done this step before. Nothing gets deleted. Either keep using that folder:

```bash
cd ray_trace_fresh
```

or make another clean copy under a new name, then continue from the build step:

```bash
git clone https://github.com/marleythesinger/ray_trace.git ray_trace_fresh2
cd ray_trace_fresh2
```

---

## Step 3: Render the ready-to-render scene

This saves `output.ppm`, a 512x512 picture of 3 spheres on a white floor:

```bash
./build/raytracer
```

**Open the image on a Mac:**

```bash
open output.ppm
```

**Open the image on Linux:**

```bash
xdg-open output.ppm
```

---

## Step 4: Make your own scene!

There are two ways you can do this.

### First option: make a scene file (no C++ needed)

**1. Create an empty file called `my.scene` and open it in a text editor.**

On a Mac (opens TextEdit):

```bash
touch my.scene
open -e my.scene
```

On Linux (opens the nano editor; save with Ctrl+O then Return, exit with Ctrl+X):

```bash
touch my.scene
nano my.scene
```

**2. Paste this into the file, then save and close it.** It's the ready-to-render scene, so you can start from it:

```
# lines starting with # are comments
size 512 512
camera 0.5 -1.0 0.5
light  0.0 -0.5 1.0

#      point      normal     color          reflectivity
plane  0 0 0      0 0 1      255 255 255    0

#       center            radius  color       reflectivity
sphere  0.25 0.45 0.4     0.4     255 0 0     0.3
sphere  1.0  1.0  0.25    0.25    0 255 0     0
sphere  0.8  0.3  0.15    0.15    0 0 255     0.7
```

**3. Change the numbers, or add and delete lines.** This is the general template for each shape:

```
sphere  cx cy cz   radius   r g b   reflectivity
plane   px py pz   nx ny nz   r g b   reflectivity
```

For a plane, `px py pz` is any point on it and `nx ny nz` is the direction it faces.

**4. Render it:**

```bash
./build/raytracer my.scene -o my.ppm
```

**5. Open it on a Mac:**

```bash
open my.ppm
```

**Or on Linux:**

```bash
xdg-open my.ppm
```

To change the scene again, open `my.scene` again (same command as in step 1, without `touch`), edit, save, and repeat steps 4 and 5.

**All the settings you can put in a scene file** (any you leave out use the default):

| Line | Meaning | Default |
|---|---|---|
| `size W H` | image width and height in pixels | `512 512` |
| `camera x y z` | where the camera is | `0.5 -1.0 0.5` |
| `light x y z` | where the light is | `0.0 -0.5 1.0` |
| `ambient a` | ambient light factor | `0.2` |
| `specular s` | specular light factor | `0.5` |
| `specular_power p` | specular exponent (higher = smaller, sharper highlight) | `8` |
| `max_reflections n` | how many times a ray can bounce | `6` |
| `background r g b` | color where nothing is hit | `135 206 235` |

If a line has a mistake, the program tells you which line, for example: `Error: line 7: 'sphere' expects 8 number(s), got 7`.

### Second option: edit the code directly (needs C++!)

**1. Open `main.cpp`.**

On a Mac:

```bash
open -e main.cpp
```

On Linux:

```bash
nano main.cpp
```

**2. Find the function `buildCustomScene()` near the top, and add, change or delete shapes.** For example:

```cpp
scene.addSphere(Vector(0.5, 0.6, 0.3), 0.3, Color(255, 165, 0), 0.2);
                // center                  radius  color            reflectivity
scene.addPlane(Vector(0, 0, 0), Vector(0, 0, 1), Color(200, 200, 200), 0.4);
              // point             normal            color                 reflectivity
```

Save and close the file.

**3. Rebuild.** You must do this after every change to `main.cpp`:

```bash
c++ -std=c++17 -O2 *.cpp -o build/raytracer
```

**4. Render your custom scene:**

```bash
./build/raytracer --custom -o custom.ppm
```

**5. Open it on a Mac:**

```bash
open custom.ppm
```

**Or on Linux:**

```bash
xdg-open custom.ppm
```

---

## Tips for placing shapes

- Colors are 0-255. Reflectivity is 0 (matte) to 1 (mirror).
- y goes INTO the picture, so shapes need y > 0 to be seen.
- z is up. A sphere of radius r sits on the floor at z = r.
- If the image is all sky blue, the shapes are outside the view.
- If the image is very dark, move the light up (make its z bigger).
- Changes to `main.cpp` need rebuilding. Scene files do not.

---

## List of commands

Render the ready-to-render scene (saves `output.ppm`):

```bash
./build/raytracer
```

Render a scene file (replace `my.scene` with your file's name):

```bash
./build/raytracer my.scene
```

Render `buildCustomScene()` from `main.cpp`:

```bash
./build/raytracer --custom
```

Choose the name of the output image with `-o` (works with any of the above):

```bash
./build/raytracer my.scene -o picture.ppm
```

Show the help message:

```bash
./build/raytracer --help
```

---

## Troubleshooting

**`c++: command not found`** or **`xcrun: error: invalid active developer path`** (Mac): install the tools again.

```bash
xcode-select --install
```

**Errors from files like `scratch_paper.cpp`, or a `main.cpp` that looks different from GitHub's**: you're in an old copy of the project. Go back to Step 2 and make a fresh copy.

**`./build/raytracer: No such file or directory`**: the build didn't finish, or you're in the wrong folder. Check where you are; the result should end in `ray_trace_fresh`:

```bash
pwd
```

If it doesn't, go back into the folder:

```bash
cd ~/Desktop/ray_trace_fresh
```

Then build again:

```bash
mkdir -p build
c++ -std=c++17 -O2 *.cpp -o build/raytracer
```

**`could not open scene file`**: check that the file name is spelled right and that you're in the `ray_trace_fresh` folder. This lists the scene files in the current folder:

```bash
ls *.scene
```

**`zsh: unknown file attribute`** (Mac): you pasted extra text after a command. Paste only what's inside one gray box.
