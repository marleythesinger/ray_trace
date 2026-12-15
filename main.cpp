
#include <chrono>
#include <exception>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "Plane.hpp"
#include "Renderer.hpp"
#include "Scene.hpp"
#include "Sphere.hpp"
 
Scene buildCustomScene() {
    Scene scene;
 
 
    scene.addPlane(Vector(0, 0, 0), Vector(0, 0, 1), Color(200, 200, 200), 0.4);
    scene.addSphere(Vector(0.5, 0.6, 0.3), 0.3, Color(255, 165, 0), 0.2);
    scene.addSphere(Vector(0.1, 0.4, 0.12), 0.12, Color(128, 0, 255), 0.0);
    return scene;
}
 
namespace {
 
void printUsage(const char* program) {
    std::cout
        << "Usage:\n"
        << "  " << program << "                    render the ready-to-render scene\n"
        << "  " << program << " SCENE_FILE         render a scene file (see README.md)\n"
        << "  " << program << " --custom           render buildCustomScene() from main.cpp\n"
        << "\nOptions:\n"
        << "  -o, --output FILE   output image (default: output.ppm; with --gif, a name ending in .gif)\n"
        << "  --gif               make an animated GIF (needs ffmpeg) instead of one picture\n"
        << "  --spooky            render in the spooky alternate reality\n"
        << "  --christmas         render with Christmas lighting\n"
        << "  --birthday          render with birthday party lighting\n"
        << "  --newyear           render with New Year's Eve lighting\n"
        << "  --chinesenewyear    render with Chinese New Year lantern lighting\n"
        << "  --valentine         render as a Valentine's Day sunset\n"
        << "  -h, --help          show this message\n";
}
 
}  // namespace
 
int main(int argc, char* argv[]) {
    std::string sceneFile;
    std::string outputFile = "output.ppm";
    bool useCustom = false;
    bool useSpooky = false;
    bool useChristmas = false;
    bool useBirthday = false;
    bool useNewYear = false;
    bool useChineseNewYear = false;
    bool useValentine = false;
    bool makeGif = false;
    bool outputGiven = false;
 
    for (int k = 1; k < argc; ++k) {
        std::string arg = argv[k];
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-o" || arg == "--output") {
            if (k + 1 >= argc) {
                std::cerr << "Error: " << arg << " needs a file name\n";
                return 1;
            }
            outputFile = argv[++k];
            outputGiven = true;
        } else if (arg == "--gif") {
            makeGif = true;
        } else if (arg == "--custom") {
            useCustom = true;
        } else if (arg == "--spooky") {
            useSpooky = true;
        } else if (arg == "--christmas") {
            useChristmas = true;
        } else if (arg == "--birthday") {
            useBirthday = true;
        } else if (arg == "--newyear") {
            useNewYear = true;
        } else if (arg == "--chinesenewyear") {
            useChineseNewYear = true;
        } else if (arg == "--valentine") {
            useValentine = true;
        } else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "Error: unknown option '" << arg << "'\n\n";
            printUsage(argv[0]);
            return 1;
        } else if (sceneFile.empty()) {
            sceneFile = arg;
        } else {
            std::cerr << "Error: only one scene file can be given\n";
            return 1;
        }
    }
 
    try {
    	Scene scene;
    	std::string description;
        if (useCustom) {
            scene = buildCustomScene();
            description = "custom scene from main.cpp";
        } else if (!sceneFile.empty()) {
            scene = Scene::loadFromFile(sceneFile);
            description = "scene file " + sceneFile;
        } else {
            scene = Scene::defaultScene();
            description = "ready-to-render scene";
        }
 
        if (useSpooky) {
            scene.spooky = true;
        }
        if (useChristmas) {
            scene.christmas = true;
        }
        if (useBirthday) {
            scene.birthday = true;
        }
        if (useNewYear) {
            scene.newyear = true;
        }
        if (useChineseNewYear) {
            scene.chineseNewYear = true;
        }
        if (useValentine) {
            scene.valentine = true;
        }
 
        std::cout << "Rendering " << description << " (" << scene.width << "x" << scene.height
                  << ", " << scene.getShapes().size() << " shapes)...\n";
    	if (makeGif) {
    		// Check that ffmpeg is installed before spending time on the frames.
    		if (std::system("ffmpeg -version > /dev/null 2>&1") != 0) {
    			std::cerr << "Error: making a GIF needs ffmpeg, which isn't installed.\n"
    			          << "  Mac:   brew install ffmpeg\n"
    			          << "  Linux: sudo apt install -y ffmpeg\n";
    			return 1;
    		}
    		const Vector camera1 = scene.camera.position; // og camera position
			int currFrame;
			auto start = std::chrono::steady_clock::now();
			for (currFrame = 0; currFrame < 27; currFrame++){
				scene.camera.position = Vector(camera1.x, camera1.y, camera1.z + (0.015 * currFrame));
	
				Renderer renderer(scene);
				auto pixels = renderer.render();
				std::ostringstream fileName;
				fileName << "frame-" << currFrame << ".ppm"; // setw to make it 2 length int and fill 0 to fill it with 0s if not
				Renderer::writePPM(fileName.str(), pixels, scene.width, scene.height);
			}
 
			auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now() - start).count();
			std::cout << "Saved 27 frames in " << ms << "ms\n";

			// The GIF's name
			std::string gifName = "output.gif";
			if (outputGiven && outputFile.size() > 4 &&
			    outputFile.compare(outputFile.size() - 4, 4, ".gif") == 0) {
				gifName = outputFile;
			}

			// -y overwrites old files without asking
			int step1 = std::system("ffmpeg -y -loglevel error -framerate 9 -i frame-%d.ppm -vf \"palettegen\" palette.png");
			std::string makeGifCommand =
			    "ffmpeg -y -loglevel error -framerate 9 -i frame-%d.ppm -i palette.png -lavfi \"paletteuse\" \"" + gifName + "\"";
			int step2 = (step1 == 0) ? std::system(makeGifCommand.c_str()) : 1;
			if (step1 != 0 || step2 != 0) {
				std::cerr << "Error: ffmpeg could not make the GIF. The frames were kept.\n";
				return 1;
			}

			// Clean up
			for (int f = 0; f < 27; f++) {
				std::remove(("frame-" + std::to_string(f) + ".ppm").c_str());
			}
			std::remove("palette.png");

        	auto ms2 = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now() - start).count();
        	std::cout << "Saved " << gifName << " in " << ms2 << " ms\n";

    	} else {
           	auto start = std::chrono::steady_clock::now();
        	Renderer renderer(scene);
        	auto pixels = renderer.render();
        	Renderer::writePPM(outputFile, pixels, scene.width, scene.height);
        	auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now() - start).count();
 
        	std::cout << "Saved " << outputFile << " in " << ms << " ms\n";
    	}
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}


