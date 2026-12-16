|[[DirectXMesh]]|
|---|

Generates the adjacency and/or point representatives for a mesh.

```cpp
HRESULT GenerateAdjacencyAndPointReps(
   const uint16_t* indices, size_t nFaces,
   const XMFLOAT3* positions, size_t nVerts,
   float epsilon,
   uint32_t* pointRep, uint32_t* adjacency );

HRESULT GenerateAdjacencyAndPointReps(
   const uint32_t* indices, size_t nFaces,
   const XMFLOAT3* positions, size_t nVerts,
   float epsilon,
   uint32_t* pointRep, uint32_t* adjacency );
```

# Parameters

_epsilon_: Threshold used when comparing positions for shared/duplicate positions for geometric adjacency. This value can be 0 for bit-wise identical vertex positions, which results in topological adjacency.

If _pointRep_ is nullptr, it is still generated as part of the computation but is not returned to the caller.

If both _pointRep_ and _adjacency_ are nullptr, these functions return an error code.

# Returns

Returns success or failure as a ``HRESULT`` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_UNEXPECTED``, or ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``).

# Exceptions

In most cases these functions will succeed or return a ``HRESULT`` error code.

These functions make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks

These functions require a valid triangular mesh description. Out-of-range vertex indices encountered during generation return `E_UNEXPECTED`. See [[Validate]] for checking mesh indices before processing.

# Example

This computes a topological adjacency:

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
if ( FAILED ( GenerateAdjacencyAndPointReps(
   mesh->indices.data(), nFaces,
   pos.get(), nVerts, 0.f, nullptr, adj.get() ) ) )
   // Error
```

Changing the last statement to use a non-zero epsilon returns a geometric adjacency:

```cpp
if ( FAILED ( GenerateAdjacencyAndPointReps(
   mesh->indices.data(), nFaces,
   pos.get(), nVerts, 1e-5f, nullptr, adj.get() ) ) )
   // Error
```
