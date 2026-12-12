# Custom C++ Game Engine

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![OpenGL](https://img.shields.io/badge/Graphics-OpenGL-5586A4?logo=opengl)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake)
![Platform](https://img.shields.io/badge/Platform-Windows-blue)

## Overview

Custom C++ Game Engine is a personal game engine project written in modern C++ (C++17) using OpenGL as its graphics API. The project was created to explore low-level graphics programming, game engine architecture, and the integration of core gameplay systems into a single runtime.

The engine provides a component-based scene architecture, 2D and 3D rendering capabilities, physics simulation, transform animation, audio playback, a user interface system, and asset loading. A first-person gameplay demo brings these systems together in an interactive environment.

The engine is built as a separate library, keeping reusable engine functionality independent of the sample game's logic.

## Features

### Graphics and Rendering
- OpenGL-based rendering with vertex and fragment shaders.
- Meshes, materials, textures, and a render queue.
- Shader program caching and vertex/index buffer management.
- 3D scene rendering, cameras, and light components.
- 2D sprite rendering and dedicated UI shaders.
- Depth testing and alpha, additive, and multiplicative blending modes.

### Scene and Component System
- Component-based architecture built around `GameObject`, `Component`, and `Scene`.
- Parent-child object hierarchy and local/world transformations.
- Game object and component type registration.
- Scene loading from JSON-based scene files.
- Runtime object creation and activation control.

### Physics
- Integration with Bullet Physics.
- Static and dynamic rigid bodies.
- Box, sphere, and capsule colliders.
- Impulse-based interaction with physical objects.
- Kinematic character controller with movement, jumping, and ground detection.

### Animation
- Named animation clips and keyframe-based transform tracks.
- Position, rotation, and scale animation.
- Vector and quaternion interpolation.
- Looping and one-shot animation playback.
- Animation track binding to scene objects.

### Audio
- Audio playback powered by miniaudio.
- Audio source and listener components.
- Positional audio, volume control, and looping playback.
- Gameplay sound effects for shooting, jumping, and footsteps.

### User Interface
- Canvas-based UI architecture.
- Interactive buttons with click callbacks.
- Text rendering powered by FreeType.
- Rectangular UI transforms and dedicated UI input handling.

### Assets and Input
- glTF model loading using cgltf.
- Image loading with stb_image.
- File-based materials and scene resources.
- Keyboard and mouse input management.
- First-person camera and player controls.

## Gameplay Demo

The repository includes a small first-person sandbox demonstrating how rendering, physics, animation, audio, input, and UI work together.

The demo includes a main menu, first-person movement, jumping, animated shooting, physical projectiles, sound effects, and jump platform game objects.

| Control | Action |
| --- | --- |
| W / A / S / D | Move |
| Mouse | Look around |
| Space | Jump |
| Left mouse button | Shoot |
| Escape | Return to the main menu |

## Engine Architecture

```text
OpenGLGameEngine/
├── assets/                 # Game assets and scene resources
├── engine/                 # Reusable engine library
│   ├── source/
│   │   ├── audio/          # Audio playback and management
│   │   ├── font/           # Font loading and management
│   │   ├── graphics/       # OpenGL graphics layer
│   │   ├── input/          # Keyboard and mouse input
│   │   ├── io/             # File system
│   │   ├── physics/        # Bullet Physics integration
│   │   ├── render/         # Meshes, materials, render queue
│   │   └── scene/          # Scenes, game objects, components and UI
│   ├── thirdparty/         # Third-party dependencies
│   └── CMakeLists.txt
├── source/                 # Sample game and gameplay logic
│   ├── BaseObjects/        # Player, projectiles and other game objects
│   ├── Game.cpp
│   └── main.cpp
└── CMakeLists.txt
```

## Technologies and Dependencies

| Technology | Purpose |
| --- | --- |
| C++17 | Core engine and gameplay code |
| OpenGL | Graphics API |
| [GLFW](https://github.com/glfw/glfw) | Window and input handling |
| [GLEW](https://github.com/nigels-com/glew) | OpenGL extension loading |
| [GLM](https://github.com/g-truc/glm) | Vector, matrix, and quaternion mathematics |
| [Bullet Physics](https://github.com/bulletphysics/bullet3) | Collision detection and physics simulation |
| [miniaudio](https://github.com/mackron/miniaudio) | Audio playback |
| [FreeType](https://github.com/freetype/freetype) | Font loading and text rendering |
| [cgltf](https://github.com/jkuhlmann/cgltf) | glTF asset parsing |
| [stb_image](https://github.com/nothings/stb) | Image loading |
| [nlohmann/json](https://github.com/nlohmann/json) | JSON parsing |
| CMake | Build configuration and dependency management |

## Getting Started

### Prerequisites

- Windows with an OpenGL-capable GPU and appropriate graphics drivers.
- A C++17-compatible compiler (for example, MSVC from Visual Studio 2022).
- CMake 3.21 or newer for the Visual Studio 2022 generator.
- Git and an internet connection for downloading dependencies during configuration.

### Build from Source

Clone the repository:

```bash
git clone https://github.com/Asterot13/CustomCppGameEngine.git
cd CustomCppGameEngine
```

Configure and build using Visual Studio 2022:

```bash
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

CMake integrates the bundled dependencies and fetches miniaudio and FreeType during configuration. Game assets are copied to the executable's output directory automatically after the build.

### Run the Demo

Launch the executable from its output directory (for the Visual Studio build above):

```powershell
cd build/Release
.\OpenGLGameEngine.exe
```

Select **Play** in the main menu to enter the sandbox.

## Project Status

The initial OpenGL development milestone is complete. This project serves as a practical foundation for understanding how game engine subsystems are designed, implemented, and integrated.

## Author

Developed by [Asterot13](https://github.com/Asterot13) as a personal project focused on game engine development, graphics programming, and real-time gameplay systems.
