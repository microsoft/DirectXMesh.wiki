The DirectXMesh library includes various geometry processing functions. This is intended primarily for tool usage.

# Headers
The majority of the header files here are intended for internal implementation of the library only (DirectXMeshP.h and scoped.h). Only **DirectXMesh.h** (and **DirectXMesh.inl**) is meant as a 'public' header for the library.

```cpp
#include "DirectXMesh.h"
```

> By default, the library supports Direct3D 11. If you want to support Direct3D 12, then you need to ``#include <d3d12.h>`` before you do ``#include "DirectXMesh.h"``.

# Namespace
All the functions in the library are in the **DirectX** C++ namespace.

# Classes
* [[VBReader]] - Vertex buffer reader class for extracting elements from a VB
* [[VBWriter]] - Vertex buffer writer class for inserting elements into a VB

# Functions

## Normals, tangents, and bi-tangents
Geometric meshes often must include surface information for lighting computations.

A _normal_ is defined as surface normal perpendicular to the mesh. Triangular meshes imply a _face normal_ defined by the winding order of the vertices of the triangles (typically counter-clockwise, although clock-wise winding can also be used). For efficient rendering, _vertex normals_ are used for rendering rather than _face normals_.

A _tangent_ and a _bi-tangent_ are gradient direction vectors along the surface of a mesh. Together with the _normal_ they describe a full 3-axis coordinate system useful for many advanced lighting techniques.

* [[ComputeNormals]] - Generates vertex normals for a mesh
* [[ComputeTangentFrame]] - Generates per-vertex tangent and bi-tangent information

## Adjacency computation
A useful property of geometric meshes is the adjacency relationship between faces of the mesh as defined by sharing triangle edges.

The _adjacency_ is represented as an array of ``uint32_t`` index values with 3 entries for each triangular face in the mesh.  Each entry is the _face index_ of the triangular face that is adjacent to one edge of the triangular face (hence as there are three edges, there can be up to 3 triangular faces that share an edge). If there is no adjacent face, the index is set to -1u ( a.k.a. ``static_cast<uint32_t>(-1)``).

The _point representative_ (aka point rep) is an array of ``uint32_t`` index values with one entry for each vertex in the mesh. Each entry is the _vertex index_ of a vertex with a unique position. If there are no vertices that share the same location, each entry of the pointrep array is the identity (i.e. ``pointrep[ i ]`` is i). If there are duplicated vertex positions in the mesh, then some entry will point to another 'representative' vertex index.

* [[GenerateAdjacencyAndPointReps]] - Generates the adjacency and/or point representatives for a mesh
* [[ConvertPointRepsToAdjacency]] - Converts a supplied point representatives array to mesh adjacency
* [[GenerateGSAdjacency]] - Generates an index buffer suited for use with the Geometry Shader including adjacency information

## Mesh cleanup and validation
Triangular mesh descriptions can contain a number of errors which result in invalid or failed geometric operations. There are also a number of cases where a triangular mesh description can cause mesh algorithms to fail. These functions can detect and resolve such issues.

* [[Validate]] - Checks if the mesh description is invalid, and optionally includes diagnostic messages describing the problem(s) encountered
* [[Clean]] - These functions "clean" a mesh by eliminating common problems by modifying indices, adjacency, and/or duplicating vertices.

## Mesh utilities

* [[ConcatenateMesh]] - Merges two or more meshes through simple concatenation.
* [[WeldVertices]] - Welds together replicated vertices that have equal attributes using a supplied test function.

## Mesh optimization
Direct3D can render valid meshes with the same visual results no matter how the data is ordered, but the efficiency of the rendering performance can be impacted by ordering that is well-matched to modern GPUs. Mesh optimization is a process for reordering faces and vertices to provide the same visual result, with improved utilization of hardware resources.

* [[AttributeSort]] - Reorders the faces grouping together all those that use the same attribute id
* [[OptimizeFaces]] - Reorders faces to improve post-transform vertex cache reuse using the Hoppe algorithm
* [[OptimizeFacesLRU]] - Reorders faces to improve post-transform vertex cache reuse using the Forsyth algorithm
* [[OptimizeVertices]] - Reorders vertices in order of use by the index buffer which optimizes for the vertex shader pre-transform cache

### Performing a mesh optimization
A complete mesh optimization includes the following steps:

<table>
 <tr><td><b>Hoppe</b></td><td><b>Forsyth</b></td></tr>
 <tr><td>GenerateAdjacencyAndPointReps</td><td></td></tr>
 <tr><td>Clean </td><td>Clean </td></tr>
 <tr><td>AttributeSort </td><td>AttributeSort </td></tr>
 <tr><td>ReorderIBAndAdjacency</td><td>ReorderIB</td></tr>
 <tr><td>OptimizeFaces<br />OptimizeFacesEx</td><td>OptimizeFacesLRU<br />OptimizeFacesLRUEx</td></tr>
 <tr><td>ReorderIB</td><td>ReorderIB</td></tr>
 <tr><td>OptimizeVertices</td><td>OptimizeVertices</td></tr>
 <tr><td>FinalizeIB</td><td>FinalizeIB</td></tr>
 <tr><td>FinalizeVB</td><td>FinalizeVB</td></tr>
</table>

## Remap functions
These utility functions apply the reordering maps generated by Mesh optimization.

### Face remap array
* [[ReorderIB]] - Reorders a 16-bit or 32-bit index buffer based on a face remap array
* [[ReorderIBAndAdjacency]] - Reorders a 16-bit or 32-bit index buffer and adjacency based on a face remap array

### Vertex remap array
* [[FinalizeIB]] - Finishes mesh optimization by updating an index buffer based on a vertex remap
* [[FinalizeVB]] - Finishes mesh optimization by reordering vertices and/or adding duplicated vertices for the vertex buffer
* [[FinalizeVBAndPointReps]] - Finishes mesh optimization by reordering vertices and/or adding duplicated vertices for the vertex buffer, and the point representatives
* [[CompactVB]] - Finishes mesh optimization by reordering vertices and trimming any trailing unused vertices.

## Meshlet generation

* [[Meshlet]] - Meshlet description for drawing.
* [[MeshletTriangle|Meshlet]] - Structure for providing indices as a unit.
* [[ComputeMeshlets]] - Computes meshlets from mesh subsets for use with DirectX 12 Mesh Shaders.
* [[ComputeCullData]] - Computes culling data for meshlets.

## Utility functions

### DXGI Format Utilities
* [[IsValidVB|FormatUtilities]] - Returns false if the DXGI format is not valid for use in a Vertex Buffer (VB) input layout
* [[IsValidIB|FormatUtilities]] - Returns false if the DXGI format is not valid for use as an Index Buffer (IB) format

* [[BytesPerElement|FormatUtilities]] - Returns the number of bytes per element for a given DXGI format. This function returns 0 for a format that is not valid for use as a VB input layout or an IB. For example, ``DXGI_FORMAT_R32G32B32_FLOAT`` returns 12 bytes.

### Input Layout Descriptor Utilities
* [[IsValid]] - Returns false if the given Direct3D input layout description is invalid.

* [[ComputeInputLayout]] - Returns the byte offsets for each element of an input layout and the implied vertex stride from a given Direct3D input layout description.

### Attribute Utilities
* [[ComputeSubsets]] - Returns a list of face offsets and counts based on the input attributes id array.

### Mesh Optimization Utilities
* [[ComputeVertexCacheMissRate]] - Returns the average cache miss ratio (ACMR) and average triangle vertex re-use (ATVR) for the post-transform vertex cache.

# Parameters

Parameters
The following standard parameters are used throughout the library:

* **indices**: A 16-bit or 32-bit indexed description of the triangles in a mesh. This must have ``3 * nFaces`` entries, and every group of 3 describes the vertices for a triangle face.
  * This is the index buffer data suited for use with ``D3D1x_PRIMITIVE_TOPOLOGY_TRIANGLELIST``.
  * The all-bits-set value for the index type (`uint16_t(-1)` or `uint32_t(-1)`) is reserved as 'unused'. Algorithms that support unused faces treat any face containing this value as unused. In particular, [[ComputeMeshlets]] requires valid vertex indices and does not accept this marker.

* **nFaces**: Number of triangular faces in the mesh.

* **positions**: The vertex positions of the mesh as indexed by entries in _indices_. This must have _nVerts_ entries.

* **texcoords**: The UV texture coordinates of the mesh as indexed by entries in _indices_. This must have _nVerts_ entries.

* **nVerts**: Number of vertices in the mesh.

* **pointRep**: A 32-bit index array with _nVerts_ entries containing the point representatives for each vertex in a mesh.
  * Should be set to ``-1u`` to indicate an unused entry.
  * These are in the same vertex order as the _positions_ array.

* **adjacency**: A 32-bit index array with ``nFaces * 3`` entries containing the edge adjacencies for each face in a mesh.
  * Each triple describes the adjacent face triangles for a given face in the following edge order: ``(v1v2 / v2v3 / v3v1)``.
  * Should be set to ``-1u`` to indicate an unused entry (i.e. there is no adjacent triangle on that edge).
  * These are in the same face order as the _indices_ array.

* **attributes**: A 32-bit index array with nFaces entries which contains the attribute id for each face in the mesh. Typically this is a 'material ID' or some other grouping that indicates sections of the mesh that can be submitted for drawing as a unit.
  * These are in the same face order as the _indices_ array.

# Additional Information

The `DIRECTX_MESH_VERSION` number indicates an API version. `123` would be version `1.2.3` and matches the CMakeLists.txt version value.

## Breaking Change

* **May 2026:** All `OptimizeFaces`, `OptimizeFacesEx`, `OptimizeFacesLRU`, and `OptimizeFacesLRUEx` overloads now require `nVerts` immediately after `nFaces`. Existing callers must supply the total vertex count. Index, adjacency, point-representative, and remap bounds checks were also strengthened; see the individual function pages for error reporting.

[[Integration]]

[[Implementation]]
