# Make your own ray tracer! -- From Luna, Marley, and Kiera

Our ray tracer renders spheres and planes with shadows, shiny highlights and reflections, and saves the picture as a `.ppm` image. As some fun little treats, we have added an option to generate gifs of the scene, and additional themepacks (Christmas, New Year's Eve, Birthday, Valentine, Chinese New Year, and Spooky) to play with. 


---

## Step 1: Install the tools 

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

**Optional, only for making GIFs: install ffmpeg.**

On a Mac, ffmpeg is installed with **Homebrew**. Check whether you already have Homebrew (it prints a version number if you do):

```bash
brew --version
```

If it says `command not found`, install Homebrew. It asks for your Mac password and may take a few minutes:

```bash
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

When it finishes, it may print **Next steps** with a couple of commands to run. Run those. On most newer Macs (M1, M2, M3, M4) they are:

```bash
echo 'eval "$(/opt/homebrew/bin/brew shellenv)"' >> ~/.zprofile
eval "$(/opt/homebrew/bin/brew shellenv)"
```

Then install ffmpeg:

```bash
brew install ffmpeg
```

On Linux:

```bash
sudo apt install -y ffmpeg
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

Start from a fresh copy of the project. 

Go to your Desktop:

```bash
cd ~/Desktop
```

Download a copy into a new folder called `ray_trace_fresh`:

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

Check you have a clean copy:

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

## GIF file!

Add `--gif` to render a short animated GIF of the camera rising over the scene, instead of a single picture. This needs ffmpeg (see Step 1).

```bash
./build/raytracer --gif
```

It saves `output.gif`. Open it on a Mac (on Linux, use `xdg-open`):

```bash
open output.gif
```

`--gif` works with everything else too: scene files, `--custom` and the special lighting modes below. To keep more than one GIF, give each its own name with `-o` (the name must end in `.gif`):

```bash
./build/raytracer --gif --christmas -o christmas.gif
```

Making a GIF again replaces the old one with the same name. 

## Make your own scene!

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
| `spooky` | render in the spooky alternate reality (`spooky 0` turns it off) | off |
| `spooky_shadow r g b` | color shadows glow in spooky mode | `166 73 5` |
| `spooky_sky r g b` | night sky and fog color in spooky mode | `15 5 25` |
| `spooky_edge r g b` | ghost outline color in spooky mode | `36 8 66` |
| `christmas` | render with Christmas lighting (`christmas 0` turns it off) | off |
| `christmas_sky r g b` | night sky color in Christmas mode | `8 16 40` |
| `christmas_red r g b` | first color of the string lights | `255 40 40` |
| `christmas_green r g b` | second color of the string lights | `40 220 90` |
| `birthday` | render with birthday party lighting (`birthday 0` turns it off) | off |
| `birthday_sky r g b` | party sky color in birthday mode | `255 190 215` |
| `birthday_shadow r g b` | shadow color in birthday mode | `200 110 170` |
| `birthday_frosting r g b` | color every shape is mixed with, like frosting | `255 255 255` |
| `newyear` | render with New Year's Eve lighting (`newyear 0` turns it off) | off |
| `newyear_sky r g b` | midnight sky color in New Year's mode | `8 8 30` |
| `newyear_gold r g b` | gold shine and glitter | `255 205 100` |
| `newyear_firework r g b` | main firework color (the others are gold and silver) | `255 70 170` |
| `chinesenewyear` | render with Chinese New Year lantern lighting (`chinesenewyear 0` turns it off) | off |
| `cny_sky r g b` | night sky color in Chinese New Year mode | `25 8 12` |
| `cny_red r g b` | lantern and firecracker paper color | `220 25 30` |
| `cny_gold r g b` | gold trim, shine and edge glow | `255 195 60` |
| `valentine` | render as a Valentine's Day sunset (`valentine 0` turns it off) | off |
| `valentine_sky r g b` | sky color high up | `70 30 110` |
| `valentine_sunset r g b` | sky color at the horizon | `255 140 120` |
| `valentine_heart r g b` | color of the heart-shaped sun and its glow | `255 225 150` |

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

## Special lighting modes

In honor of the holiday season, we added fun themepacks to play with. Our gif function also works with each scene. Add `--gif` to any of these commands to get an animation instead of a picture.

### Spooky mode:

A pumpkin, halloween-themed lighting pack dedicated to my favorite holiday. 

Spooky ready-to-render scene:

```bash
./build/raytracer --spooky -o spooky.ppm
```

```bash
open spooky.ppm
```

### Christmas mode

The balls are now baubles! With snowflakes, candlelight, and glitter. 

Christmas ready-to-render scene:

```bash
./build/raytracer --christmas -o christmas.ppm
```

```bash
open christmas.ppm
```

### Birthday mode 

In honor of my dad's and partner's Christmas birthdays, we are having a birthday party (that is not Christmas themed!). With complementary confettis and frosting. 

Birthday ready-to-render scene:

```bash
./build/raytracer --birthday -o birthday.ppm
```

```bash
open birthday.ppm
```

### New Year's mode

New Year's Eve party with fireworks and glitters. 

New Year's ready-to-render scene:

```bash
./build/raytracer --newyear -o newyear.ppm
```

```bash
open newyear.ppm
```

### Chinese New Year mode

With lanterns and firecracker papers. 


Chinese New Year ready-to-render scene:

```bash
./build/raytracer --chinesenewyear -o chinesenewyear.ppm
```

```bash
open chinesenewyear.ppm
```

### Valentine's mode

Valentine scene with a yummy gummy heart in the background. 


Valentine's ready-to-render scene:

```bash
./build/raytracer --valentine -o valentine.ppm
```

```bash
open valentine.ppm
```

(On Linux, use `xdg-open` instead of `open`.)

### Using the modes with your own scenes

Add `--spooky`, `--christmas`, `--birthday`, `--newyear`, `--chinesenewyear` or `--valentine` to any command. With your scene file:

```bash
./build/raytracer my.scene --christmas -o my_christmas.ppm
```

With your `buildCustomScene()`:

```bash
./build/raytracer --custom --spooky -o custom_spooky.ppm
```

You can also turn a mode on inside a scene file by adding a line that just says `spooky`, `christmas`, `birthday`, `newyear`, `chinesenewyear` or `valentine`. In C++, set `scene.spooky = true;`, `scene.christmas = true;`, `scene.birthday = true;`, `scene.newyear = true;`, `scene.chineseNewYear = true;` or `scene.valentine = true;` inside `buildCustomScene()`. Only one mode is used at a time: if several are on, spooky wins, then Christmas, then birthday, then New Year's, then Chinese New Year, then Valentine's.

### Changing the colors

Add any of these lines to your scene file (each is `r g b`, from 0 to 255). Leave a line out to keep its default:

```
christmas
christmas_sky   30 0 10
christmas_red   255 215 0
christmas_green 0 180 255
```

```
valentine
valentine_sky    20 30 90
valentine_sunset 255 180 90
valentine_heart  255 110 150
```

```
chinesenewyear
cny_sky  5 10 25
cny_red  255 120 30
cny_gold 255 240 180
```

```
newyear
newyear_sky      25 5 20
newyear_gold     210 220 255
newyear_firework 60 200 255
```

```
birthday
birthday_sky      180 220 255
birthday_shadow   120 120 220
birthday_frosting 255 240 200
```

```
spooky
spooky_shadow 60 255 120
spooky_sky    5 10 20
spooky_edge   170 60 255
```

Or, in C++ inside `buildCustomScene()`:

```cpp
scene.christmasRed = Color(255, 215, 0);
scene.spookyEdge = Color(170, 60, 255);
scene.birthdaySky = Color(180, 220, 255);
scene.newyearFirework = Color(60, 200, 255);
scene.cnyRed = Color(255, 120, 30);
scene.valentineHeart = Color(255, 110, 150);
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

Render in spooky, Christmas, birthday, New Year's, Chinese New Year or Valentine's mode (add to any command above):

```bash
./build/raytracer --christmas
```

```bash
./build/raytracer --spooky
```

```bash
./build/raytracer --birthday
```

```bash
./build/raytracer --newyear
```

```bash
./build/raytracer --chinesenewyear
```

```bash
./build/raytracer --valentine
```

Make an animated GIF instead of a picture (add to any command above; needs ffmpeg):

```bash
./build/raytracer --gif
```

Show the help message:

```bash
./build/raytracer --help
```

---

## Troubleshooting

**`Error: making a GIF needs ffmpeg`**: install ffmpeg (see Step 1), then try again.


**`c++: command not found`** or **`xcrun: error: invalid active developer path`** (Mac): install the tools again.

```bash
xcode-select --install
```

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
