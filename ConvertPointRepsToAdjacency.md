|[[DirectXMesh]]|
|---|

Converts a supplied point representatives array to mesh adjacency.

> This operation is included as part of [[GenerateAdjacencyAndPointReps]] where the _pointrep_ data is also generated. These conversion functions are provided for cases where you already have a _pointrep_ and need to convert to adjacency.

```cpp
HRESULT ConvertPointRepsToAdjacency(
   const uint16_t* indices, size_t nFaces, const XMFLOAT3* positions,
   size_t nVerts, const uint32_t* pointRep, uint32_t* adjacency );

HRESULT ConvertPointRepsToAdjacency(
   const uint32_t* indices, size_t nFaces, const XMFLOAT3* positions,
   size_t nVerts, const uint32_t* pointRep, uint32_t* adjacency );
```

# Parameters
If _pointRep_ is nullptr, then the identity is assumed (i.e. ``pointRep[i]`` is i).

# Returns

Return success or failure as a ``HRESULT`` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_UNEXPECTED``, or ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``).

# Exceptions

In most cases these functions will succeed or return a ``HRESULT`` error code.

These functions make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks

These functions require valid mesh indices and point representatives. Vertex indices and the point-representative values used for a face must be less than _nVerts_; an out-of-range value encountered during conversion returns `E_UNEXPECTED`. [[Validate]] checks mesh indices, but does not validate the point-representative array.
