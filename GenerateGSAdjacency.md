|[[DirectXMesh]]|
|---|

Generates an index buffer suited for use with the Geometry Shader including adjacency information.

```cpp
HRESULT GenerateGSAdjacency(
   const uint16_t* indices, size_t nFaces, const uint32_t* pointRep,
   const uint32_t* adjacency, size_t nVerts, uint16_t* indicesAdj );

HRESULT GenerateGSAdjacency(
   const uint32_t* indices, size_t nFaces, const uint32_t* pointRep,
   const uint32_t* adjacency, size_t nVerts, uint32_t* indicesAdj );
```

# Parameters

_indicesAdj_: This is an index buffer for use with Geometry Shader (``D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST_ADJ``).

Note that _indices_ and _indicesAdj_ cannot be the same buffer (i.e. in-place generation is not supported).

# Returns

Returns success or failure as a ``HRESULT`` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_UNEXPECTED``,``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

These functions require valid mesh indices, point representatives, and adjacency. Neighbor face indices other than `uint32_t(-1)` must be less than _nFaces_. Vertex indices and non-unused point representatives encountered during generation are also bounds-checked against _nVerts_; out-of-range values return `E_UNEXPECTED`. See [[Validate]] for checking mesh indices and adjacency before processing.

# Further Reading

[Primitive Topologies](https://learn.microsoft.com/windows/win32/direct3d11/d3d10-graphics-programming-guide-primitive-topologies)
