|[[DirectXMesh]]|
|---|

Finishes mesh optimization by updating an index buffer based on a vertex remap.

```cpp
HRESULT FinalizeIB(
   const uint16_t* ibin, size_t nFaces,
   const uint32_t* vertexRemap, size_t nVerts,
   uint16_t* ibout );

HRESULT FinalizeIB(
   uint16_t* ib, size_t nFaces,
   const uint32_t* vertexRemap, size_t nVerts );
```

```cpp
HRESULT FinalizeIB(
   const uint32_t* ibin, size_t nFaces,
   const uint32_t* vertexRemap, size_t nVerts,
   uint32_t* ibout );

HRESULT FinalizeIB(
   uint32_t* ib, size_t nFaces,
   const uint32_t* vertexRemap, size_t nVerts );
```

# Parameters

A _vertexRemap_ is an array with _nVerts_ elements that describes how to reorder the vertices of the original mesh (i.e. ``oldLoc = vertexRemap[newLoc]``). See [[OptimizeVertices]].

# Returns

Return success or failure as a `HRESULT` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_UNEXPECTED``, or ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

This should be done after all required face reordering. See [[ReorderIB]] and [[ReorderIBAndAdjacency]].

This is the pseudo-code for how to apply a vertex remap to an index buffer:

```cpp
for each j in nVerts
    vertexRemapInverse[ vertexRemap[ j ] ] = j

for each i in (nFaces *3 )
   newIndices[ i ] = vertexRemapInverse[ indices[ i ] ]
```
