# Vulkan game engine

Author: Niilo Vertainen, 2024-2026.
Copyright (C) 2025 All rights reserved.
 
Code follows partly Vulkan tutorial [https://vulkan-tutorial.com/](https://vulkan-tutorial.com/) made by Alexander Overvoorde. Tutorial code is published in GitHub [https://github.com/Overv/VulkanTutorial](https://github.com/Overv/VulkanTutorial) with license CC0 1.0 Universal. Big thanks to Alexander Overvoorde for that excellent tutorial!

To avoid license violations, I haven't published original project files, but part of the main code without comments you can find [here](code/main_edited.cpp)

## Images

### Forest scene
![forest scene running on Vulkan game engine](images/test_scene.png "Forest scene")

### Simple 3D object
![Simple 3D-object without textures](images/shelf.png "Simple 3D-object without textures")

### Fox model with 2k texture and Blinn-Phong lighting
![A fox model with 2k texture. Blinn-Phong lighting.](images/vulkan_fox.jpg "A fox model with 2k texture. Blinn-Phong lighting.")


## Scene parser

Program reads models from gltf-files and textures are saved in pre-mipmapped ktx-textured in different layers. Level parser checks which models should be loaded for current scene and applies correct texture layers. Texture layer index, model parameters and model path are given in level file.

Simple .lvl file example:

```
material {
	name sphereTex
	color 0
	normal 0
	specular 20.0
	roughness 1.0
	emission 0.0
	transparency 1.0
}
material {
	name cubeTex
	color 1
	normal 1
	specular 200.0
	roughness 1.0
	emission 0.0
	transparency 1.0
}
model {
	name sphere
	path sphere.gltf
}
model {
	name cube
	path cube.gltf
}
object {
    loc 0.0 0.0 0.0
    rot 0.0 0.0 0.0
    sca 10 10 0.1
    material sphereTex
	model sphere
}
object {
    loc 0.0 0.0 0.0
    rot 0.0 0.0 0.0
    sca 10 10 0.1
    material subeTex
	model cube
}
```