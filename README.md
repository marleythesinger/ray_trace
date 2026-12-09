# Make your own ray tracer! -- From Luna, Marley, and Kiera
 
Our ray tracer renders spheres and planes with shadows, shiny highlights and reflections, and saves the picture as a `.ppm` image.
 
---
 
## Step 1: Install the tools 
 
You need **git** and a **C++ compiler**.
 
**Commands for Mac users:**
 
```bash
xcode-select --install
```
 
A window pops up. Click **Install**. If it says the tools are already installed, you're all set.
 
**Commands for Linux users (Ubuntu / Debian):**
 
```bash
sudo apt update
sudo apt install -y build-essential git
```
 
If this was done successfully, each of the following commands will print a version number:
 
```bash
git --version
c++ --version
```
 
---
 
## Step 2: Download and build the ray tracer

Always start from a **fresh copy** of the project. The build compiles every `.cpp` file in the folder, so an old or edited copy with extra files in it can fail to build.

```bash
cd ~/Desktop
rm -rf ray_trace_fresh
git clone https://github.com/marleythesinger/ray_trace.git ray_trace_fresh
cd ray_trace_fresh
mkdir -p build
c++ -std=c++17 -O2 *.cpp -o build/raytracer
```

What each line does:
- `cd ~/Desktop`: puts the project on your Desktop so it's easy to find.
- `rm -rf ray_trace_fresh`: deletes an old `ray_trace_fresh` folder if you made one before. **Anything inside it is lost**, so don't keep your own work in that folder.
- `git clone ... ray_trace_fresh`: downloads a clean copy into a new folder called `ray_trace_fresh`.
- `cd ray_trace_fresh`: moves into it. **Run every command below from inside this folder.**
- The last two lines compile every `.cpp` file into one program, `build/raytracer`. It takes a few seconds and prints nothing if it worked.

To check you have a clean copy, run `ls *.cpp`. You should see exactly these 9 files: `Camera.cpp Color.cpp Plane.cpp Ray.cpp Renderer.cpp Scene.cpp Sphere.cpp Vector.cpp main.cpp`.

---

## Step 3: Render the ready-to-render scene
 
```bash
./build/raytracer               # saves output.ppm (512x512, 3 spheres on a white floor)
```
 
## Open the image
 
```bash
open output.ppm                 # Mac
xdg-open output.ppm             # Linux
```
 
---
 
## Step 4: Make your own scene!
 
There are two ways you can do this.
 
### First option: make a scene file (no C++ needed)
 
1. In the `ray_trace_fresh` folder, create a new text file called `my.scene` and paste this in. It's the ready-to-render scene, so you can start from it:
 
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
 
   (On a Mac, you can make the file by running `touch my.scene` and then `open -e my.scene` to edit it in TextEdit.)
 
2. Change the numbers, or add and delete lines. This is the general template for each shape:
 
```
sphere  cx cy cz   radius   r g b   reflectivity
plane   px py pz   nx ny nz   r g b   reflectivity
```
 
   For a plane, `px py pz` is any point on it and `nx ny nz` is the direction it faces.
 
3. Render it and open it:
 
```bash
./build/raytracer my.scene -o my.ppm
open my.ppm                              # Mac  (Linux: xdg-open my.ppm)
```
 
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
 
1. Open `main.cpp` and find the function `buildCustomScene()` near the top.
2. Add, change or delete shapes, for example:
 
```cpp
scene.addSphere(Vector(0.5, 0.6, 0.3), 0.3, Color(255, 165, 0), 0.2);
                // center                  radius  color            reflectivity
scene.addPlane(Vector(0, 0, 0), Vector(0, 0, 1), Color(200, 200, 200), 0.4);
              // point             normal            color                 reflectivity
```
 
3. Save, then rebuild and render with the following commands:
 
```bash
c++ -std=c++17 -O2 *.cpp -o build/raytracer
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
 
Note that changes to `main.cpp` need rebuilding, and scene files do not.
 
---
 
## List of commands
 
```bash
./build/raytracer                  # render the ready-to-render scene
 
./build/raytracer SCENE_FILE       # render a scene file
 
./build/raytracer --custom         # render buildCustomScene() from main.cpp
```
 
| Option | Description |
|---|---|
| `-o, --output FILE` | name of the output image (default: output.ppm) |
| `-h, --help` | show help |
 
---
 
## Troubleshooting
 
- **`c++: command not found`** or **`xcrun: error: invalid active developer path`** (Mac): run `xcode-select --install` again.
- **Errors from files like `scratch_paper.cpp`, or a `main.cpp` that looks different from GitHub's**: you're in an old copy of the project. Go back to Step 2 and make a fresh copy.
- **`./build/raytracer: No such file or directory`**: the build step didn't finish. Run `mkdir -p build` and the `c++ ...` line again, from inside the `ray_trace_fresh` folder.
- **`could not open scene file`**: check the file name and that you're in the `ray_trace_fresh` folder (`pwd` shows where you are).
