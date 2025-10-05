#include "threepp/threepp.hpp"   // Includes the Threepp library (a C++ port of Three.js)

//commented by ai
using namespace threepp;

// Simple helper function that returns a sine value with phase offset
float sinus(float x, float phase) {
    return std::sin(2 * x + phase);
}

// Global variable to track key presses (used to change colors)
int number = 0;

// Custom key listener class that reacts to SPACE key presses
class MyKeyListener : public KeyListener {
    MeshBasicMaterial *material1;
    MeshBasicMaterial *material2;

public:
    // Constructor stores pointers to two materials that will be modified later
    MyKeyListener(MeshBasicMaterial *m1, MeshBasicMaterial *m2)
        : material1(m1), material2(m2) {
    }

    // Called automatically when a key is pressed
    void onKeyPressed(KeyEvent evt) override {
        if (evt.key == Key::SPACE) {  // If SPACE key is pressed
            number++;
            int state = number % 6;   // Cycle through 6 color change states
            switch (state) {
                case 0:
                    // Both boxes blue
                    material1->color = Color::blue;
                    material2->color = Color::blue;
                    break;
                case 1:
                    // Second group changes to pale violet red
                    material2->color = Color::palevioletred;
                    break;
                case 2:
                    // First group changes to pale violet red
                    material1->color = Color::palevioletred;
                    break;
                case 3:
                    // Second group changes to pale goldenrod
                    material2->color = Color::palegoldenrod;
                    break;
                case 4:
                    // First group changes to pale goldenrod
                    material1->color = Color::palegoldenrod;
                    break;
                case 5:
                    // Second group turns black
                    material2->color = Color::black;
                    break;
                case 6:
                    // Redundant case (never reached due to %6)
                    material2->color = Color::black;
                    break;
            }
        }
    }
};

// Anonymous namespace — used to limit visibility of helper functions to this file
namespace {
    // Helper function that creates a box mesh with a given position and material
    std::shared_ptr<Mesh> createBox(const Vector3 &pos, const auto &material) {
        const auto geometry = BoxGeometry::create();     // Create a cube geometry
        auto mesh = Mesh::create(geometry, material);    // Create mesh using geometry and material
        mesh->position.copy(pos);                        // Set mesh position

        return mesh;
    }
} // namespace

int main() {
    // Create two groups of boxes
    auto group1 = Group::create();
    auto group2 = Group::create();

    // Create two materials for the two groups
    auto material1 = MeshBasicMaterial::create();
    auto material2 = MeshBasicMaterial::create();

    // Initialize both materials with blue color
    material1->color = Color::blue;
    material2->color = Color::blue;

    int numBox = 8; // Number of boxes to display in total

    // Create boxes and alternate between group1 and group2
    for (int i = 0; i < numBox; i++) {
        float g = i - numBox / 2;  // Position offset for visual spacing
        if (i % 2 == 0) {
            group1->add(createBox({g, 1, 0}, material1));  // Even boxes → group1
        } else {
            group2->add(createBox({g, 1, 0}, material2));  // Odd boxes → group2
        }
    };

    Canvas canvas("boxes");  // Create a rendering window

    GLRenderer renderer(canvas.size());  // Create a renderer for the window
    auto scene = Scene::create();
    scene->background = Color::aliceblue; // Set background color

    // Add a grid helper for visual reference
    auto grid = GridHelper::create(20, 10, Color::yellowgreen);
    scene->add(grid);

    // Separate scene used for rendering boxes
    Scene scane;
    scane.background = Color::aliceblue;

    // Set up perspective camera
    PerspectiveCamera camera(90, canvas.aspect(), 0.1f, 100);
    camera.position.z = 5;  // Move camera back to see all boxes

    // Add both groups to the scene
    scane.add(group1);
    scane.add(group2);

    Clock clock;  // Used to measure elapsed time

    // Instantiate the custom key listener for color control
    MyKeyListener keyListener(material1.get(), material2.get());
    canvas.addKeyListener(keyListener);

    // Animation loop: updates every frame
    canvas.animate([&] {
        float time = clock.getElapsedTime();

        // Move groups up and down using sine waves (out of phase)
        group1->position.y = sinus(time, 0);
        group2->position.y = sinus(time, 3.14); // phase-shifted by π

        // Render the scene with the camera
        renderer.render(scane, camera);
    });

    return 0;
}
