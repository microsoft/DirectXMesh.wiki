|[[Utilities]]|
|---|

This is a simple reader for [WaveFront OBJ](https://wikipedia.org/wiki/Wavefront_.obj_file) mesh data files used by [[meshconvert]] and [uvatlas](https://github.com/microsoft/UVAtlas/wiki/UVAtlasTool), as well as a few samples.

# Header

```cpp
#include "WaveFrontReader.h"
```

# Namespace

The template class in this header is in the **DX** C++ namespace.

# Template class

```cpp
template<class index_t> class WaveFrontReader;
```

# Methods

* **Load**: Loads the given WaveFront OBJ file into the reader instance. The signature is `HRESULT Load(const wchar_t* szFileName, bool ccw = true, bool loadmtl = true)`. The default *ccw* value preserves the face index order from the file; false reverses it. Set *loadmtl* to false to skip loading the associated material library.

* **LoadMTL**: This loads the ``mtl`` material file associated with the WaveFront OBJ file. This method is invoked if the ``mtllib`` element is found in the OBJ file.

* **Clear**: This clears all data from the instance.

* **LoadVBO**: This loads a ``vbo`` binary file (a [[simple format created for samples|Geometry formats]]) into the instance. This creates a single default material since ``vbo`` contains only an IB (16-bit) and a VB. VBO files do not provide vertex colors.

# Member variables

* **vertices**: This is a vector of ``Vertex`` instances. See remarks for details.

* **vertexColors**: A separate `std::vector<DirectX::XMFLOAT3>` of RGB colors from the non-standard OBJ `v x y z r g b` extension. When **hasVertexColors** is true, it contains one color per entry in **vertices**, in the same order. Vertices without an explicit color use white `(1, 1, 1)`. If no positions have colors, the vector is empty and **hasVertexColors** is false.

* **hasNormals**, **hasTexcoords**, **hasVertexColors**: Indicate whether the corresponding data was found. **Clear** resets these flags and clears the color vector along with the other mesh data.

* **indices**: A vector of indices which is ``3 *`` the number of faces in length.

* **attributes**: A vector with one entry for each face indicating the material.

* **materials**: A Vector of ``Material`` information. See remarks for details.

* **name**: This is set to the root filename of the loaded file (if any).

* **bounds**: Bounding box of vertex locations computed by the loader.

# Returns

Returns success or failure as a ``HRESULT`` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_UNEXPECTED``, or ``HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)``).

# Exceptions

These methods make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks

The December 2026 release added per-vertex colors without changing the `Vertex` layout below. Only exactly three numeric values after a vertex position are treated as RGB; a single extra value is the optional homogeneous `w` coordinate and is ignored.

When duplicating, reordering, or compacting vertices, apply the same operation to the separate `vertexColors` array. Include color in a [[WeldVertices]] comparison if vertices with different colors must remain distinct.

Vertex data is limited to the following structure (``hasNormals`` and ``hasTexcoords`` member variables indicate if the relevant vertex data is valid):

```cpp
struct Vertex
{
    DirectX::XMFLOAT3 position;
    DirectX::XMFLOAT3 normal;
    DirectX::XMFLOAT2 textureCoordinate;
};
```

This reader returns all vertex/index data as a single object as it ignores the ``g`` group name elements. All polygons are triangulated.

The OBJ and MTL readers reject non-printable command tokens outside comments with `E_FAIL`, rather than treating binary data as mesh commands.

The ``WaveFrontReader`` supports both 16-bit and 32-bit indices via a C++ template:

```cpp
DX::WaveFrontReader<uint16_t> wfReader;

HRESULT hr = wfReader.Load(L"cup.obj");
if (FAILED(hr))
```

```cpp
DX::WaveFrontReader<uint32_t> wfReader;

HRESULT hr = wfReader.Load(L"cup.obj");
if (FAILED(hr))
```

The ``attributes`` member provides the material index for each triangular face in the loaded mesh. Materials data is returned in the following structure. The materials file parsing supports a few 'unofficial extensions': ``Ke``, ``map_Ks``, ``map_Ke``, ``map_RMA``, ``map_ORM``.

For the `Ka`, `Kd`, `Ks`, and `Ke` color statements, the reader accepts RGB triples, a single value replicated to all three components, or `xyz x [y z]`. CIE XYZ colors are converted to linear sRGB with negative results clamped to zero; omitted `y` and `z` both default to `x`. The `spectral filename [factor]` form is recognized but not loaded, leaving the existing color unchanged. The transmission filter `Tf` is ignored.

The `d factor` and `d -halo factor` forms both set `fAlpha`, clamped to [0, 1]; orientation-dependent halo rendering is not supported. `Tr` supplies inverse alpha. Normal maps accept `map_Kn` or `norm`, and emissive maps accept `map_Ke` or `map_emissive`.


```cpp
struct Material
{
    DirectX::XMFLOAT3 vAmbient;    // Ka
    DirectX::XMFLOAT3 vDiffuse;    // Kd
    DirectX::XMFLOAT3 vSpecular;   // Ks
    DirectX::XMFLOAT3 vEmissive;   // Ke
    uint32_t nShininess;           // Ns
    float fAlpha;                  // d or Tr

    bool bSpecular;                // True if illum=2
    bool bEmissive;                // True if Ke or map_Ke was found

    wchar_t strName[MAX_PATH];             // newmtl
    wchar_t strTexture[MAX_PATH];          // map_Kd
    wchar_t strNormalTexture[MAX_PATH];    // map_Kn or norm
    wchar_t strSpecularTexture[MAX_PATH];  // map_Ks
    wchar_t strEmissiveTexture[MAX_PATH];  // map_Ke or map_emissive
    wchar_t strRMATexture[MAX_PATH];       // map_RMA or map_ORM
};
```

> The original code for the reader was created for the **MeshFromOBJ** legacy DirectX SDK sample [DX9](https://github.com/walbourn/directx-sdk-legacy-samples/tree/main/Direct3D/MeshFromOBJ) / [DX10](https://github.com/walbourn/directx-sdk-legacy-samples/tree/main/Direct3D10/MeshFromOBJ10).
