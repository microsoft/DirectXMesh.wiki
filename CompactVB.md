Finishes mesh optimization by reordering vertices and trimming any trailing unused vertices.

    HRESULT CompactVB(
       const void* vbin, size_t stride, size_t nVerts,
       size_t trailingUnused,
       const uint32_t* vertexRemap, void* vbout );

# Parameters

The _vbin_ buffer must be _nVerts_*_stride_ bytes.

The _vbout_ buffer must be (_nVerts_-_trailingUnused_)*_stride_ bytes.

A _vertexRemap_ is an array with _nVerts_ elements that describes how to reorder the vertices of the original mesh: ``oldLoc = vertexRemap[newLoc]``. See [[OptimizeVertices]].

_trailingUnused_ is the number of "unused" vertex positions at the end of the remap array. This is typically computed by [[OptimizeVertices]].

# Remarks

This function is typically used in conjunction with [[WeldVertices]].

This is the pseudo-code for applying a vertex remap to a vertex buffer:

    for each j in nVerts
        srcIndex = vertexRemap[ j ]
        if ( srcIndex != -1 )
           memcpy( newVB + j * stride,
                   oldVB + srcIndex * stride,
                   stride )

After applying the vertex remap, any point reps are invalid as the vertices have been moved.

# Example

    auto mesh = std::unique_ptr<WaveFrontReader<uint16_t>>();

    if ( FAILED( mesh->Load( L"test.obj" ) ) )
       // Error

    size_t nFaces = mesh->indices.size() / 3;
    size_t nVerts = mesh->vertices.size();

    std::unique_ptr<uint32_t[]> vertRemap( new uint32_t[ nVerts ] );
    size_t trailingUnused = 0;
    if ( FAILED( OptimizeVertices( indices, nFaces, nVerts,
        vertRemap.get(), &trailingUnused ) ) )
       // Error

    std::unique_ptr<WaveFrontReader<uint16_t>::Vertex> vb(
       new WaveFrontReader<uint16_t>::Vertex[ nVerts - trailingUnused ] );

    if ( FAILED( CompactVB( mesh->vertices.data(),
       sizeof(WaveFrontReader<uint16_t>::Vertex),
       nVerts, trailingUnused, vertRemap.get(), vb.get() ) ) )
       // Error


