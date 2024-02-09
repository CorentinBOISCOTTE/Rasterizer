Rasterizer Project Corentin Bois Cotte

This project is in the form of a three-dimensional renderer, allowing to display both 2D and 3D objects. A control panel is also accessible to the user in order to regulate certain parameters, such as: the color of the lines, the color of the background, the translation, rotation and scale of the different objects on the stage.

The implemeted features are:
- Transformation with model/view/projection/viewport
- Possibility to move around the scene with the camera using the arrows up and down as well as the mouse
- Filling of triangles with interpolation of colors
- Depth test
- Back-face culling

These features have been implemented thanks to different mathematical functions, notably operator overloads to perform the different calculations, functions related to matrices and homogeneous coordinates and the calculation of barycentric coordinates.

The libraries used in this project are those already present in the kickstart version of the project.

For external resources:
- Help of the course and the teacher to understand the concepts
- Youtube to visually represent the expected results
- StackOverflow to get help from other us, it especially helped for the projection matrices, but also a little bit for the depth buffer
- dcode.fr to verify matrix calculations
- scratchapixel.com for depth-testing
- Microsoft c and c++ documentation to debug some errors but also for MSAA antialiasing (not implemented)
- GitHub sometimes to see how other people would have implemented the features in their own renderers
- Wikipedia to understand some concepts and some algorithms