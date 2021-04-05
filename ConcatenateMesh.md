Merges two or more meshes together through simple concatenation.

```
HRESULT __cdecl ConcatenateMesh(
    size_t nFaces,
    size_t nVerts,
    uint32_t* faceDestMap,
    uint32_t* vertexDestMap,
    size_t& totalFaces,
    size_t& totalVerts) noexcept;
```

# Parameters

*faceDestMap* is an array describing the merged faces and must be *nFaces* in size: ``newLoc = faceDestMap[oldLoc]``.

*vertexDestMap* is an array describing the merged vertices and must be *nVerts* in size: ``newLoc = vertexDestMap[oldLoc]``.

# Remarks

Note that **faceDestMap** and **vertexDestMap** are the inverses of the ``faceRemap`` and ``vertexRemap`` parameters used elsewhere in the library. This style of mapping is more natural when merging 'as you go' and the final face and vertex count isn't available until the process is complete. Therefore, to apply this map you cannot use the remap functions (``FinalizeIB``, ``FinalizeVB``, ``ReorderIB``, etc.)

> ``vertexDestMap`` is same kind of map as the ``VertexRemapArray` used in [UVAtlas](https://github.com/microsoft/UVAtlas/wiki/UVAtlas), and is therefore compatible with ``UVAtlasApplyRemap``.
