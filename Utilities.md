In addition to the [[DirectXMesh]] library and [[meshconvert]] tool, this repository includes a few miscellaneous standalone utilities for working with meshes. They are located in the **Utilities** folder.

# FlexibleVertexFormat.h

This header provides helpers for working with Direct3D 9 era [FVF codes](https://docs.microsoft.com/en-us/windows/win32/direct3d9/fixed-function-fvf-codes) and vertex decls. These are often written into older file formats like [[SDKMESH and X Files|Geometry formats]].

See [[FlexibleVertexFormat]] for full documentation on this header.


# WaveFrontReader.h

This is a simple reader for [WaveFront OBJ](https://en.wikipedia.org/wiki/Wavefront_.obj_file) mesh data files used by [[meshconvert]] and [uvatlas](https://github.com/microsoft/UVAtlas/wiki/UVAtlasTool), as well as a few samples.

See [[WaveFrontReader]] for more details.
