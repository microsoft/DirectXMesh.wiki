|[[DirectXMesh]]|
|---|

Reorders a 16-bit or 32-bit index buffer based on a face remap array.

```cpp
HRESULT ReorderIB(
   const uint16_t* ibin, size_t nFaces, const uint32_t* faceRemap,
   uint16_t* ibout );

HRESULT ReorderIB(
   uint16_t* ib, size_t nFaces, const uint32_t* faceRemap );
```

```cpp
HRESULT ReorderIB(
   const uint32_t* ibin, size_t nFaces, const uint32_t* faceRemap,
   uint32_t* ibout );

HRESULT ReorderIB(
   uint32_t* ib, size_t nFaces, const uint32_t* faceRemap );
```

# Parameters

A _faceRemap_ is an array with _nFaces_ elements that describes how to reorder the faces of the original mesh. For each face in the optimized mesh, it provides the original location of that face (i.e. ``oldLoc = faceRemap[newLoc]``). See [[AttributeSort]] and [[OptimizeFaces]].

# Returns

Returns success or failure as a `HRESULT` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

An out-of-range, non-unused face remap entry returns `E_UNEXPECTED`.

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

This is the pseudo-code of how to apply a face remap.

```cpp
for each j in nFaces
   origFace = faceRemap[ j ]
   if ( origFace != -1 )
       for each i in 0..2
            newIndices[ j*3 + i ] = indices[ origFace*3 + i ]
```

After applying the face remap, the adjacency is invalid. To maintain the adjacency, use [[ReorderIBAndAdjacency]]
