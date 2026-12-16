|[[DirectXMesh]]|
|---|

Finishes mesh optimization by reordering vertices and/or adding duplicated vertices for the vertex buffer.

```cpp
HRESULT FinalizeVB(
   const void* vbin, size_t stride, size_t nVerts,
   const uint32_t* dupVerts, size_t nDupVerts,
   const uint32_t* vertexRemap, void* vbout );

HRESULT FinalizeVB(
   void* vb, size_t stride, size_t nVerts,
   const uint32_t* vertexRemap );
```

# Parameters

The _vbin_ buffer (or _vb_ for in-place finalize) must be _nVerts_*_stride_ bytes.

The _vbout_ buffer must be ``( nVerts + nDupVerts ) * stride`` bytes.

A _vertexRemap_ is an array with ``nVerts+nDupVerts`` elements that describes how to reorder the vertices of the original mesh: ``oldLoc = vertexRemap[newLoc]``. See [[OptimizeVertices]]. It can be nullptr for an 'identity' remap when just performing duplication.

_dupVerts_ contains _nDupVerts_ elements indicating vertices that need duplicating. Each entry indicates the index of the original vbin vertex buffer to duplicate. The _vertexRemap_ array also indicates reorder information for the duplicated vertices. _dupVerts_ can be nullptr if _nDupVerts_ is 0.

# Returns

Returns success or failure as a `HRESULT` error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

An out-of-range, non-unused vertex remap entry returns `E_UNEXPECTED`.

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

This is the pseudo-code for applying a vertex remap to a vertex buffer:

```cpp
for each j in nVerts
    srcIndex = vertexRemap[ j ]
    if ( srcIndex != -1 )
       memcpy( newVB + j * stride,
               oldVB + srcIndex * stride,
               stride )

for each j in nVerts
    vertexRemapInverse[ vertexRemap[ j ] ] = j

for each j in nDupVerts
   newIndex = vertexRemapInverse[ j + nVerts ]
   if ( newIndex != -1 )
       memcpy( newVB + newIndex * stride,
               oldVB + dup[ j ] * stride,
               stride )
```

After applying the vertex remap, any point reps are invalid as the vertices have been moved. To maintain a point reps array, use [[FinalizeVBAndPointReps]]
