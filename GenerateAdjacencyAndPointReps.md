Generates the adjacency and/or point representatives for a mesh.

    HRESULT GenerateAdjacencyAndPointReps(
       const uint16_t* indices, size_t nFaces,
       const XMFLOAT3* positions, size_t nVerts, 
       float epsilon,
       uint32_t* pointRep, uint32_t* adjacency );

    HRESULT GenerateAdjacencyAndPointReps(
       const uint32_t* indices, size_t nFaces,
       const XMFLOAT3* positions, size_t nVerts, 
       float epsilon,
       uint32_t* pointRep, uint32_t* adjacency );

# Parameters

_epsilon_: Threshold used when comparing positions for shared/duplicate positions for geometric adjacency. This value can be 0 for bit-wise identical vertex positions, which results in topological adjacency.

If _pointRep_ is nullptr, it is still generated as part of the computation but is not returned to the caller.

If both _pointRep_ and _adjacency_ are nullptr, these functions return an error code.

# Remarks

These functions assume the triangular mesh description is valid. See [[Validate]]

# Example

This computes a topological adjacency:

    auto mesh = std::unique_ptr<WaveFrontReader<uint16_t>>();

    if ( FAILED( mesh->Load( L"test.obj" ) ) )
       // Error

    size_t nFaces = mesh->indices.size() / 3;
    size_t nVerts = mesh->vertices.size();

    std::unique_ptr<XMFLOAT3[]> pos( new XMFLOAT3[ nVerts ] );
    for( size_t j = 0; j < nVerts; ++j )
       pos[ j ] = mesh->vertices[ j ].position;

    std::unique_ptr<uint32_t[]> adj( new uint32_t[ mesh->indices.size() ] );
    if ( FAILED ( GenerateAdjacencyAndPointReps(
       &mesh->indices.front(), nFaces,
       pos.get(), nVerts, 0.f, nullptr, adj.get() ) ) )
       // Error

Changing the last statement to use a non-zero epsilon returns a geometric adjacency:

    if ( FAILED ( GenerateAdjacencyAndPointReps(
       &mesh->indices.front(), nFaces,
       pos.get(), nVerts, 1e-5f, nullptr, adj.get() ) ) )
       // Error