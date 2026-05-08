The DirectXMesh library does not include file I/O operations for reading or writing geometry, and is focused on processing memory buffers of indices and vertices. The primary reason for this design decision is that there are numerous geometry formats all of which have various pros and cons, and it is extremely difficult to write a policy-neutral, generally useful mesh library that presumes specific formats are in use.

There are a number of geometry container formats that are in common use with Direct3D:

# Autodesk FBX
The Autodesk FBX file format is an interchange format for 3D assets. It is extremely useful as a source file format, but makes a poor runtime format as it's far too heavy-weight. The most common use of the FBX SDK is to create exporters that extract the needed data and writing to the a custom runtime format.

[FBX SDK](https://autodesk.com/fbx)

[Samples Content Exporter](https://aka.ms/dxsdkcontentexporter)

# CMO
Compiled Mesh Object (CMO) is a simple runtime format that is supported by the Visual Studio content pipeline (introduced in VS 2012 and removed in VS 2022 17.9.3). This support provides the ability for Visual Studio to build a CMO from an Autodesk FBX, Collada DAE, or Wavefront OBJ file.

CMO is supported as a runtime format for DirectXTK's Model class.

[Visual Studio Starter Kit](https://aka.ms/vs3dkitwin) ([VSD3DStarter.h](https://github.com/microsoftarchive/msdn-code-gallery-community-s-z/blob/master/Visual%20Studio%203D%20Starter%20Kit%20(Windows%208.1)/%5BC%2B%2B%5D-Visual%20Studio%203D%20Starter%20Kit%20(Windows%208.1)/C%2B%2B/VSD3DStarter.h))

[Visual Studio content pipeline](https://learn.microsoft.com/visualstudio/designers/working-with-3-d-assets-for-games-and-apps)

[DirectX Tool Kit](https://go.microsoft.com/fwlink/?LinkId=248929) ([ModelLoadCMO.cpp](https://github.com/microsoft/DirectXTK/blob/main/Src/ModelLoadCMO.cpp))

[[Meshconvert]]

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXMesh/wiki/cmodump.cpp) for dumping out the content of a CMO in a human-readable form.

# Collada DAE
Collada DAE is a interchange format for 3D assets that is useful as a source format, but makes a poor choice as a runtime format.

# glTF
GL Transmission Format 2.0 is an open source 3D asset format that consist of a JSON text file and binary blob files. It's gaining adoption in game engines due to the fact that it natively uses a Physically Based Rendering (PBR) shader model.

[Khronos](https://www.khronos.org/gltf/)

[GitHub](https://github.com/KhronosGroup/glTF/blob/main/README.md)

[Microsoft glTF Tool Kit](https://github.com/Microsoft/glTF-Toolkit)

[Art Pipeline for glTF](https://www.khronos.org/blog/art-pipeline-for-gltf)

# SDKMesh
The SDKMesh format is a sample runtime format that was created for Direct3D 10 as a replacement for the legacy  X File format for use in the DirectX SDK samples.

SDKMESH is supported as a runtime format by DXUT's CDXUTSDKMesh loader class and DirectXTK's Model class.

SDKMESH v2 was introduced for use with the _DirectX Tool Kit_ for [DX11](https://go.microsoft.com/fwlink/?LinkId=248929) / [DX12](https://go.microsoft.com/fwlink/?LinkID=615561) to support PBR materials definitions instead of traditional diffuse/specular materials.

[DXUT for Direct3D 11](https://go.microsoft.com/fwlink/?LinkId=320437)

[Samples Content Exporter](https://aka.ms/dxsdkcontentexporter)

[[Meshconvert]]

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXMesh/wiki/sdkmeshdump.cpp) for dumping out the content of a SDKMESH/SDKMESH_ANIM file in a human-readable form.

See [SDKMESH](https://github.com/walbourn/contentexporter/wiki/SDKMESH)

# VBO
Vertex Buffer Object (VBO) is an extremely simple mesh format originally defined by the Windows 8.0 Resource Loading sample.

VBO is supported as a runtime format for DirectXTK's Model class.

[Windows 8 app samples](https://code.msdn.microsoft.com/Windows-8-app-samples-4d76cbbf)

[DirectX Tool Kit](https://go.microsoft.com/fwlink/?LinkId=248929)

[[Meshconvert]]

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXMesh/wiki/vbodump.cpp) for dumping out the content of a VBO in a human-readable form.

See [[VBO]]

# Wavefront OBJ
Alias Wavefront OBJ is a text-based geometry format. It's simple format makes it simple to parse, and is useful as a simple source file format. The parsing costs make it a poor choice for a runtime format.

The Visual Studio content pipeline supports this as a source format for creating CMO files.

[Wikipedia article](https://wikipedia.org/wiki/Wavefront_.obj_file)

## Example Code
See the _Utilities_ folder in the distribution.

# X File
The X file format refers to files with the .x file name extension. X files were introduced with DirectX 2.0. A binary version of this format was subsequently released with DirectX 3.0, which is also described in this documentation. DirectX 6.0 introduced interfaces and methods that enable reading from and writing to .x files. Support was maintained through Direct3D 9, but was deprecated for Direct3D 10 and later.

The XFile APIs are only supported by the legacy DirectX SDK in the D3DX9 DLL.

The binary version of X files were intended as a runtime format, but the text version of X files have become a source file used by various community model libraries, and is supported by various freeware tools.

See [Microsoft docs](https://learn.microsoft.com/windows/win32/direct3d9/dx9-graphics-reference-x-file-format)
