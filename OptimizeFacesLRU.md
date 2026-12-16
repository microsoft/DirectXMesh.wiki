|[[DirectXMesh]]|
|---|

Reorders faces to improve post-transform vertex cache reuse using the Forsyth algorithm.

```cpp
HRESULT OptimizeFacesLRU(
   const uint16_t* indices, size_t nFaces, size_t nVerts,
   uint32_t* faceRemap,
   uint32_t lruCacheSize = OPTFACES_LRU_DEFAULT );

HRESULT OptimizeFacesLRUEx(
   const uint16_t* indices, size_t nFaces, size_t nVerts,
   const uint32_t* attributes,
   uint32_t* faceRemap,
   uint32_t lruCacheSize = OPTFACES_LRU_DEFAULT );
```

```cpp
HRESULT OptimizeFacesLRU(
   const uint32_t* indices, size_t nFaces, size_t nVerts,
   uint32_t* faceRemap,
   uint32_t lruCacheSize = OPTFACES_LRU_DEFAULT );

HRESULT OptimizeFacesLRUEx(
   const uint32_t* indices, size_t nFaces, size_t nVerts,
   const uint32_t* attributes,
   uint32_t* faceRemap,
   uint32_t lruCacheSize = OPTFACES_LRU_DEFAULT );
```

See also [[OptimizeFaces]]

# Parameters

_nVerts_ is the total number of vertices in the mesh, including unused vertices, not the number of indices. It must be nonzero and is used to bounds-check vertex indices.

The `Ex` overloads take an _attributes_ array with _nFaces_ entries and optimize within attribute subsets.

_faceRemap_ is an array describing the reordering, and must have _nFaces_ entries: ``oldLoc = faceRemap[newLoc]``. See [[ReorderIB]] for details.

> Note this matches the D3DXMesh::Optimize method and D3DXOptimizeFaces function definitions of the face remap array.

_lruCacheSize_ is the size of the vertex cache to simulate for the optimization. This number should range from 1 to 64, and defaults to 32.

# Constants

``OPTFACES_LRU_DEFAULT`` (32) default for the LRU algorithm.

# Returns

Returns success or failure as a ``HRESULT`` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_UNEXPECTED``, or ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``).

# Exceptions

In most cases these functions will succeed or return a ``HRESULT`` error code.

These functions make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks
The primary benefits of using Forsyth's algorithm are:

1. Adjacency is not required
2. If the simulated cache size is too large for the target hardware, performance drop-off tends to be more graceful than the Hoppe algorithm. Therefore a less conservative simulated cache size is required in practice.

Degenerate and 'unused' faces are skipped by the optimization, so they do not appear in the remap order.

> There are models where the optimization fails to produce a faster ordering. For this reason, you should evaluate the original and optimized models with [[ComputeVertexCacheMissRate]]. If the new model is worse, use the original.

The *nVerts* parameter was added to all `OptimizeFacesLRU` and `OptimizeFacesLRUEx` overloads in the May 2026 release. This is a breaking change: callers must insert the vertex count immediately after *nFaces*. Out-of-range vertex indices encountered during optimization return `E_UNEXPECTED`.

# Example

```cpp
auto mesh = std::make_unique<DX::WaveFrontReader<uint16_t>>();

if ( FAILED( mesh->Load( L"test.obj" ) ) )
   // Error

size_t nFaces = mesh->indices.size() / 3;
size_t nVerts = mesh->vertices.size();

auto faceRemap = std::make_unique<uint32_t[]>(nFaces);
if ( FAILED( OptimizeFacesLRU( mesh->indices.data(), nFaces, nVerts,
   faceRemap.get() ) ) )
   // Error

auto newIndices = std::make_unique<uint16_t[]>(nFaces * 3);
if ( FAILED( ReorderIB( mesh->indices.data(), nFaces, faceRemap.get(),
   newIndices.get() ) ) )
   // Error
```

# Further Reading

[Post Transform Cache](https://www.opengl.org/wiki/Post_Transform_Cache)

Forsyth, T.; "Linear-Speed Vertex Cache Optimisation" [link](https://tomforsyth1000.github.io/papers/fast_vert_cache_opt.html)
