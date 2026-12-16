|[[DirectXMesh]]|
|---|

Finishes mesh optimization by reordering vertices and/or adding duplicated vertices for the vertex buffer, and the point representatives.

```cpp
HRESULT FinalizeVBAndPointReps(
   const void* vbin, size_t stride, size_t nVerts, const uint32_t* prin,
   const uint32_t* dupVerts, _In_ size_t nDupVerts,
   const uint32_t* vertexRemap,
   void* vbout, uint32_t* prout );

HRESULT FinalizeVBAndPointReps(
   void* vb, size_t stride, size_t nVerts, uint32_t* pointRep,
   const uint32_t* vertexRemap );
```

# Parameters

The _vbin_ buffer (or _vb_ for in-place finalize) must be ``nVerts * stride`` bytes.

The _prin_ buffer (or the _pointRep_ for in-place finalize) must have _nVerts_ elements.

The _vbout_ buffer must be ``(nVerts + nDupVerts) * stride`` bytes.

The _prout_ buffer must have ``nVerts + nDupVerts`` entries.

A _vertexRemap_ is an array with ``nVerts + nDupVerts`` elements that describes how to reorder the vertices of the original mesh: ``oldLoc = vertexRemap[newLoc]``. See [[OptimizeVertices]]. It can be nullptr for an 'identity' remap when just performing duplication.

_dupVerts_ contains _nDupVerts_ elements indicating vertices that need duplicating. Each entry indicates the index of the original vbin vertex buffer to duplicate. The _vertexRemap_ array also indicates reorder information for the duplicated vertices (where ``oldLoc`` is greater than ``nVerts``). _dupVerts_ can be nullptr if _nDupVerts_ is 0.

# Returns

Returns success or failure as a `HRESULT` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

An out-of-range, non-unused vertex remap entry returns `E_UNEXPECTED`.

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remark

This version is used to maintain the point reps array after a vertex remap. If the point reps are not needed, use [[FinalizeVB]] instead.
