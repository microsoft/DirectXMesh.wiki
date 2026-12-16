|[[DirectXMesh]]|
|---|

Reorders faces to improve post-transform vertex cache reuse using the Hoppe algorithm.

```cpp
HRESULT OptimizeFaces(
   const uint16_t* indices, size_t nFaces, size_t nVerts,
   const uint32_t* adjacency,
   uint32_t* faceRemap,
   uint32_t vertexCache = OPTFACES_V_DEFAULT,
   uint32_t restart = OPTFACES_R_DEFAULT );

 HRESULT OptimizeFacesEx(
    const uint16_t* indices, size_t nFaces, size_t nVerts,
    const uint32_t* adjacency, const uint32_t* attributes,
    uint32_t* faceRemap,
    uint32_t vertexCache = OPTFACES_V_DEFAULT,
    uint32_t restart = OPTFACES_R_DEFAULT );
```

```cpp
HRESULT OptimizeFaces(
   const uint32_t* indices, size_t nFaces, size_t nVerts,
   const uint32_t* adjacency,
   uint32_t* faceRemap,
   uint32_t vertexCache = OPTFACES_V_DEFAULT,
   uint32_t restart = OPTFACES_R_DEFAULT );

HRESULT OptimizeFacesEx(
   const uint32_t* indices, size_t nFaces, size_t nVerts,
   const uint32_t* adjacency, const uint32_t* attributes,
   uint32_t* faceRemap,
   uint32_t vertexCache = OPTFACES_V_DEFAULT,
   uint32_t restart = OPTFACES_R_DEFAULT );
```

See also [[OptimizeFacesLRU]]

# Parameters

_nVerts_ is the total number of vertices in the mesh, including unused vertices, not the number of indices. It must be nonzero and is used to bounds-check vertex indices.

The `Ex` overloads take an _attributes_ array with _nFaces_ entries and optimize within attribute subsets.

_faceRemap_ is an array describing the reordering, and must have _nFaces_ entries: ``oldLoc = faceRemap[newLoc]``. See [[ReorderIB]] and [[ReorderIBAndAdjacency]] for details.

> Note this matches the D3DXMesh::Optimize method and D3DXOptimizeFaces function definitions of the face remap array.

_vertexCache_ is the size of the vertex cache to assume for the optimization. If ``OPTFACES_V_STRIPORDER`` is provided, then the vertex cache simulation is not used and the faces are put in "strip order". This number should typically range from 0 to 32.

_restart_ is a threshold used to control when strips are restarted based. This number must be less than or equal to _vertexCache_, and is ignored for ``OPTFACES_V_STRIPORDER``.

# Constants

* ``OPTFACES_V_DEFAULT`` (12) was the default in the original D3DX9 implementation.
* ``OPTFACES_R_DEFAULT`` (7) was the default in the original D3DX9 implementation.
* ``OPTFACES_V_STRIPORDER`` (0) indicates `OptimizeFaces` should just put it into tri strip order but not v-cache optimized.

# Returns

Returns success or failure as a ``HRESULT`` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_UNEXPECTED``, or ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``).

# Exceptions

In most cases these functions will succeed or return a ``HRESULT`` error code.

These functions make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks
This implements the same algorithm as D3DX with explicit control over the simulated vertex cache size. ``OPTFACES_V_DEFAULT`` / ``OPTFACES_R_DEFAULT`` is the same value that ``D3DXOptimizeFaces`` used (.e. ``D3DXMESHOPT_DEVICEINDEPENDENT``).

Some vendors support a Direct3D 9 query ``D3DQUERYTYPE_VCACHE`` that reports the vertex cache optimization settings that are device specific. If OptMethod is 0, use ``OPTFACES_V_STRIPORDER``, otherwise pass CacheSize as _vertexCache_ and MagicNumber as _restart_. For some example code for checking this query, see [vcache.cpp](https://github.com/Microsoft/DirectXMesh/wiki/vcache.cpp).

Note that optimizing for a _vertexCache_ larger than is present on the hardware can result in poorer performance than the original mesh, so this value should be picked either for a known fixed device or conservatively.

Degenerate and 'unused' faces are skipped by the optimization, so they do not appear in the remap order.

> There are models where the optimization fails to produce a faster ordering. For this reason, you should evaluate the original and optimized models with [[ComputeVertexCacheMissRate]]. If the new model is worse, use the original.

Note that ``D3DXOptimizeFaces`` generated adjacency internally, but was low quality as it lacks access to the vertex position. Explicitly generating  with ``GenerateAdjacencyAndPointReps`` and then optimizing faces is more accurate and provides more programmer control.

The *nVerts* parameter was added to all `OptimizeFaces` and `OptimizeFacesEx` overloads in the May 2026 release. This is a breaking change: callers must insert the vertex count between *nFaces* and *adjacency*. Out-of-range vertex indices or adjacency entries encountered during optimization return `E_UNEXPECTED`.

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

auto adj = std::make_unique<uint32_t[]>(mesh->indices.size());
if ( FAILED( GenerateAdjacencyAndPointReps( mesh->indices.data(), nFaces,
   pos.get(), nVerts, 0.f, nullptr, adj.get() ) ) )
   // Error

auto faceRemap = std::make_unique<uint32_t[]>(nFaces);
if ( FAILED( OptimizeFaces( mesh->indices.data(), nFaces, nVerts, adj.get(),
   faceRemap.get() ) ) )
   // Error

auto newIndices = std::make_unique<uint16_t[]>(nFaces * 3);
if ( FAILED( ReorderIB( mesh->indices.data(), nFaces, faceRemap.get(),
   newIndices.get() ) ) )
   // Error
```

# Further Reading

[Post Transform Cache](https://www.opengl.org/wiki/Post_Transform_Cache)

Hoppe, H.; "Optimization of mesh locality for transparent vertex caching", ACM SIGGRAPH 1999 Proceedings
[link](https://research.microsoft.com/en-us/um/people/hoppe/proj/tvc/)
