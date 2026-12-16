|[[DirectXMesh]]|
|---|

Computes meshlets from mesh subsets for use with DirectX 12 Mesh Shaders.

```cpp
HRESULT ComputeMeshlets(
    const uint16_t* indices, size_t nFaces,
    const XMFLOAT3* positions, size_t nVerts,
    const uint32_t* adjacency,
    std::vector<Meshlet>& meshlets,
    std::vector<uint8_t>& uniqueVertexIB,
    std::vector<MeshletTriangle>& primitiveIndices,
    size_t maxVerts = MESHLET_DEFAULT_MAX_VERTS,
    size_t maxPrims = MESHLET_DEFAULT_MAX_PRIMS);

HRESULT ComputeMeshlets(
    const uint32_t* indices, size_t nFaces,
    const XMFLOAT3* positions, size_t nVerts,
    const uint32_t* adjacency,
    std::vector<Meshlet>& meshlets,
    std::vector<uint8_t>& uniqueVertexIB,
    std::vector<MeshletTriangle>& primitiveIndices,
    size_t maxVerts = MESHLET_DEFAULT_MAX_VERTS,
    size_t maxPrims = MESHLET_DEFAULT_MAX_PRIMS);
```

Computes meshlets for multiple subsets of a mesh:

```cpp
HRESULT ComputeMeshlets(
    const uint16_t* indices, size_t nFaces,
    const XMFLOAT3* positions, size_t nVerts,
    const std::pair<size_t, size_t>* subsets, size_t nSubsets,
    const uint32_t* adjacency,
    std::vector<Meshlet>& meshlets,
    std::vector<uint8_t>& uniqueVertexIB,
    std::vector<MeshletTriangle>& primitiveIndices,
    std::pair<size_t, size_t>* meshletSubsets,
    size_t maxVerts = MESHLET_DEFAULT_MAX_VERTS,
    size_t maxPrims = MESHLET_DEFAULT_MAX_PRIMS);

HRESULT ComputeMeshlets(
    const uint32_t* indices, size_t nFaces,
    const XMFLOAT3* positions, size_t nVerts,
    const std::pair<size_t, size_t>* subsets, size_t nSubsets,
    const uint32_t* adjacency,
    std::vector<Meshlet>& meshlets,
    std::vector<uint8_t>& uniqueVertexIB,
    std::vector<MeshletTriangle>& primitiveIndices,
    std::pair<size_t, size_t>* meshletSubsets,
    size_t maxVerts = MESHLET_DEFAULT_MAX_VERTS,
    size_t maxPrims = MESHLET_DEFAULT_MAX_PRIMS);
```

# Parameters

_adjacency_ can be nullptr, in which case it will call [[GenerateAdjacencyAndPointReps]] internally.

The computed meshlets are returned in _meshlets_, _uniqueVertexIB_, and _primitiveIndices_. These ``std::vectors`` can be empty or not, and the function will append to any existing data.

The _uniqueVertexIB_ parameter is a byte buffer. The contents are ``uint16_t`` for the 16-bit indices input or ``uint32_t`` for 32-bit indices input.  Be sure that that _uniqueVertexIB_ size is always evenly divisible by 2 for 16-bit indices or 4 for 32-bit indices.

The _maxVerts_ value controls the maximum number of vertices per meshlet, and must be in the range ``MESHLET_MINIMUM_SIZE`` (32) to ``MESHLET_MAXIMUM_SIZE`` (256). The default value is ``MESHLET_DEFAULT_MAX_VERTS`` (128).

The _maxPrims_ value controls the maximum number of primitives per meshlet, and must be in the range ``MESHLET_MINIMUM_SIZE`` (32) to ``MESHLET_MAXIMUM_SIZE`` (256). The default value is ``MESHLET_DEFAULT_MAX_PRIMS`` (128).

For the multisubset versions, the input _subsets_ is data in the same form as [[ComputeSubsets]]. _meshletSubsets_ returns subsets as offsets and counts into the _meshlets_ output array.

Each input subset is a face offset/count pair describing the half-open range `[offset, offset + count)`, which must lie within _nFaces_. Adjacency links outside the current subset are not followed when forming its meshlets.

All vertex indices must be less than _nVerts_. Unlike the face optimizers, this function does not accept all-bits-set unused index markers.

# Returns

Return success or failure as a ``HRESULT`` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, or ``E_UNEXPECTED``). Failure codes from internal adjacency generation, including `HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)`, are propagated.

# Exceptions

In most cases these functions will succeed or return a ``HRESULT`` error code.

These functions make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Example

```cpp
auto mesh = std::make_unique<DX::WaveFrontReader<uint16_t>>();

if ( FAILED( mesh->Load( L"test.obj" ) ) )
   // Error

size_t nFaces = mesh->indices.size() / 3;
size_t nVerts = mesh->vertices.size();

auto pos = std::make_unique<XMFLOAT3[]>(nVerts);
for( size_t j = 0; j < nVerts; ++j )
   pos[ j ] = mesh->vertices[ j ].position;

std::vector<Meshlet> meshlets;
std::vector<uint8_t> uniqueVertexIB;
std::vector<MeshletTriangle> primitiveIndices;
if ( FAILED( ComputeMeshlets( mesh->indices.data(), nFaces,
    pos.get(), nVerts,
    nullptr,
    meshlets, uniqueVertexIB, primitiveIndices ) ) )
    // Error

auto uniqueVertexIndices = reinterpret_cast<const uint16_t*>(uniqueVertexIB.data());
size_t vertIndices = uniqueVertexIB.size() / sizeof(uint16_t);
```

# Further reading

[DirectX Blog: Coming to DirectX 12— Mesh Shaders and Amplification Shaders](https://devblogs.microsoft.com/directx/coming-to-directx-12-mesh-shaders-and-amplification-shaders-reinventing-the-geometry-pipeline/)

[DirectX Dev Day: Reinventing the Geometry Pipeline: Mesh Shaders in DirectX 12](https://www.youtube.com/watch?v=CFXKTXtil34) (YouTube)
