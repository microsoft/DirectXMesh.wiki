|[[DirectXMesh]]|
|---|

Finishes mesh optimization by reordering vertices and trimming any trailing unused vertices.

```cpp
HRESULT CompactVB(
   const void* vbin, size_t stride, size_t nVerts,
   size_t trailingUnused,
   const uint32_t* vertexRemap, void* vbout );
```

# Parameters

The _vbin_ buffer must be ``nVerts*stride`` bytes.

The _vbout_ buffer must be ``(nVerts-trailingUnused)*stride`` bytes.

A _vertexRemap_ is an array with _nVerts_ elements that describes how to reorder the vertices of the original mesh: ``oldLoc = vertexRemap[newLoc]``. See [[OptimizeVertices]].

_trailingUnused_ is the number of "unused" vertex positions at the end of the remap array. This is typically computed by [[OptimizeVertices]].

# Returns

Returns success or failure as a `HRESULT` error code (``E_INVALIDARG``, ``E_FAIL``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

# Exceptions

This function is marked `noexcept`, and does not throw C++ exceptions.

# Remarks

This function is typically used in conjunction with [[WeldVertices]].

This is the pseudo-code for applying a vertex remap to a vertex buffer:

```cpp
for each j in nVerts
    srcIndex = vertexRemap[ j ]
    if ( srcIndex != -1 )
       memcpy( newVB + j * stride,
               oldVB + srcIndex * stride,
               stride )
```

After applying the vertex remap, any point reps are invalid as the vertices have been moved.

# Example

```cpp
// newIndices is created by some operation that leaves vertices unused.

auto vertRemap = std::make_unique<uint32_t[]>(nVerts);
size_t trailingUnused = 0;
if ( FAILED( OptimizeVertices( newIndices, nFaces, nVerts,
    vertRemap.get(), &trailingUnused ) ) )
   // Error

auto vb = std::make_unique<WaveFrontReader<uint16_t>::Vertex>(nVerts - trailingUnused);
if ( FAILED( CompactVB( mesh->vertices.data(),
   sizeof(WaveFrontReader<uint16_t>::Vertex),
   nVerts, trailingUnused, vertRemap.get(), vb.get() ) ) )
   // Error
```
