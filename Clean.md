|[[DirectXMesh]]|
|---|

These functions "clean" a mesh by eliminating common problems (see [[Validate]]) by modifying indices, adjacency, and/or duplicating vertices.

```cpp
HRESULT Clean(
   uint16_t* indices, size_t nFaces, size_t nVerts,
   uint32_t* adjacency, const uint32_t* attributes,
   std::vector<uint32_t>& dupVerts, bool breakBowties=false );

HRESULT Clean(
   uint32_t* indices, size_t nFaces, size_t nVerts,
   uint32_t* adjacency, const uint32_t* attributes,
   std::vector<uint32_t>& dupVerts, bool breakBowties=false );
```

# Parameters

The _indices_ array is provided as an input, and is modified by the cleanup.

If _adjacency_ is provided, then BACKFACING cleanup is performed. Any neighbor adjacency connections that are ASYMMETRIC are removed. Otherwise, can be nullptr.

If _attributes_ is provided, then cleanup ensures that each vertex is only used by one attribute. Otherwise, can be nullptr.

_dupVerts_ is a vector of duplicated vertices to add to the end of the vertex buffer. _indices_ are updated to reference these new vertices by the function. Each element of the dupVerts vector indicates the original vertex index to duplicate at that position at the end of the existing vertex buffer. See [[FinalizeVB]] and [[FinalizeVBAndPointReps]] for more details.

If _breakBowties_ is true, BOWTIES cleanup of _adjacency_ is also performed.

# Returns

Returns success or failure as a ``HRESULT`` error code (``E_INVALIDARG``, ``E_FAIL``, ``E_OUTOFMEMORY``, or ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``).

This function will fail if the _indices_ or _adjacency_ values are out-of-range (i.e. it fails a [[Validate]] call with ``VALIDATE_DEFAULT``).

The return value of ``HRESULT_FROM_WIN32( ERROR_ARITHMETIC_OVERFLOW )`` indicates that the combined input nVerts plus the number of duplicated dupVerts exceeds 32-bits.

> Since that cleanup occurs in phases, so some changes may have already been applied to provided buffers even on an error result.

# Exceptions

In most cases these functions will succeed or return a ``HRESULT`` error code.

These functions make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks

This does not eliminate degenerate triangles, but if _adjacency_ is provided it ensures that degenerate triangles are not neighbors of other faces.

This function will ensure partial 'unused' faces are fully marked as unused, and if _adjacency_ is provided it ensures that unused triangles are not neighbors of other faces.

This is an initial step in performing full mesh optimization, particularly the attribute duplication. Use of _breakBowties_ is optional for mesh optimization.

# Example

```cpp
auto mesh = std::make_unique<WaveFrontReader<uint16_t>>();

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

auto indices = std::make_unique<uint16_t[]>(nFaces * 3);
memcpy( indices.get(), mesh->indices.data(), sizeof(uint16_t) * nFaces * 3 ) );

std::vector<uint32_t> dupVerts;
hr = Clean( indices.get(), nFaces, nVerts, adj.get(), nullptr, dupVerts, true );
if ( FAILED(hr) )
   // Error
```
