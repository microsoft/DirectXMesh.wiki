In addition to the [[DirectXMesh]] library and [[meshconvert]] tool, this repro includes a few miscellaneous standalone utilities for working with meshes.

## WaveFrontReader.h

This is a simple reader for [WaveFront OBJ](https://en.wikipedia.org/wiki/Wavefront_.obj_file) mesh data files used by [[meshconvert]] and [uvatlas](https://github.com/microsoft/UVAtlas/wiki/UVAtlasTool), as well as a few samples.

* This reader returns all vertex/index data as a single object, as it ignores the ``g`` group name elements.
* The materials file parsing supports a few 'unofficial extensions' for: ``Ke``, ``map_Ks``, ``map_Ke``, ``map_RMA``, ``map_ORM``.

Vertex data is limited to the following structure (``hasNormals`` and ``hasTexcoords`` member variables indicate if the relevant vertex data is valid):

```
struct Vertex
{
    DirectX::XMFLOAT3 position;
    DirectX::XMFLOAT3 normal;
    DirectX::XMFLOAT2 textureCoordinate;
};
```

The ``WaveFrontReader`` supports both 16-bit and 32-bit indices via a C++ template:

```
WaveFrontReader<uint16_t> wfReader;

HRESULT hr = wfReader.Load(L"cup.obj");
if (FAILED(hr))
```

```
WaveFrontReader<uint32_t> wfReader;

HRESULT hr = wfReader.Load(L"cup.obj");
if (FAILED(hr))
```


> The original code for the reader was created for the **MeshFromOBJ** legacy DirectX SDK sample [DX9](https://github.com/walbourn/directx-sdk-legacy-samples/tree/main/Direct3D/MeshFromOBJ) / [DX10](https://github.com/walbourn/directx-sdk-legacy-samples/tree/main/Direct3D10/MeshFromOBJ10).