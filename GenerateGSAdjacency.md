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

# Exceptions

These functions are marked `noexcept` and only return `HRESULT` error codes (typically ``E_INVALIDARGS``, ``E_OUTOFMEMORY``, ``E_FAIL``, or ``E_UNEXPECTED``).

# Remarks

These functions assume the triangular mesh description, pointrep, and adjacency are valid. See [[Validate]]

# Further Reading

[Primitive Topologies](https://docs.microsoft.com/windows/win32/direct3d11/d3d10-graphics-programming-guide-primitive-topologies)
