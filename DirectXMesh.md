The DirectXMesh library includes various geometry processing functions. This is intended primarily for tool usage.

# Headers
The majority of the header files here are intended for internal implementation of the library only (DirectXMeshP.h and scoped.h). Only **DirectXMesh.h** (and **DirectXMesh.inl**) is meant as a 'public' header for the library.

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
* **Validate** - Checks if the mesh description is invalid, and optionally includes diagnostic messages describing the problem(s) encountered
* **Clean** - These functions "clean" a mesh by eliminating common problems by modifying indices, adjacency, and/or duplicating vertices. 

## Mesh optimization
* **AttributeSort** - Reorders the faces grouping together all those that use the same attribute id
* **OptimizeFaces** / **OptimizeFacesEx** - Reorders faces to improve post-transform vertex cache reuse
* **OptimizeVertices** - Reorders vertices in order of use by the index buffer which optimizes for the vertex shader pre-transform cache

## Remap functions
* **FinalizeIB** - Finishes mesh optimization by updating an index buffer based on a vertex remap
* **FinalizeVB** - Finishes mesh optimization by reordering vertices and/or adding duplicated vertices for the vertex buffer
* **FinalizeVBAndPointReps** - Finishes mesh optimization by reordering vertices and/or adding duplicated vertices for the vertex buffer, and the point representatives
* **ReorderIB** - Reorders a 16-bit or 32-bit index buffer based on a face remap array
* **ReorderIBAndAdjacency** - Reorders a 16-bit or 32-bit index buffer and adjacency based on a face remap array

## Utility functions
* **IsValidVB** - Returns false if the DXGI format is not valid for use in a Vertex Buffer (VB) input layout
* **IsValidIB** - Returns false if the DXGI format is not valid for use as an Index Buffer (IB) format
* **BytesPerElement** - Returns the number of bytes per element for a given DXGI format. _This function returns 0 for a format that is not valid for use as a VB input layout or an IB._
* **IsValid** - Returns false if the given Direct3D 11 input layout description is invalid.

# Parameters

Parameters
The following standard parameters are used throughout the library:

* _indices_: A 16-bit or 32-bit indexed description of the triangles in a mesh. This must have 3 * nFaces entries, and every group of 3 describes the vertices for a triangle face. This is the index buffer data suited for use with D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST. 
An entry of -1u is reserved as 'unused' (Direct3D 11 interprets this special value as a strip restart). Any face containing one or more -1u entries is considered an 'unused' face.
* _nFaces_: Number of faces in the mesh.
* _positions_: The vertex positions of the mesh as indexed by entries in indices. This must have nVerts entries.
* _texcoords_: The UV texture coordinates of the mesh as indexed by entries in indices. This must have nVerts entries.
* _nVerts_: Number of vertices in the mesh.
* _pointRep_: A 32-bit index array with nVerts entries containing the point representatives for each vertex in a mesh. Can be -1u to indicate an unused entry. See  Adjacency computation for more information.
* _adjacency_: A 32-bit index array with nFaces * 3 entries containing the  edge adjacencies for each face in a mesh. Can be -1u to indicate an unused entry. See  Adjacency computation for more information.
* _attributes_: A 3-2bit index array with nFaces entries which contains the  attribute id for each face in the mesh.

# Adding to a VS solution
In your application's solution, right-click on the Solution and use "Add \ Existing Project..." to add the appropriate .vcxproj file to your solution.

* _DirectXMesh_Desktop_2015_ is for Windows desktop applications building with VS 2015. 
* _DirectXMesh_Desktop_2013_ is for Windows desktop applications building with VS 2013 Express for Desktop, VS 2013 Community, VS 2013 Professional or higher. 
* _DirectXMesh_Desktop_2012_ is for Windows desktop applications building with VS 2012 Express for Desktop, VS 2012 Professional or higher 
* _DirectXMesh_Desktop_2010_ is for Windows desktop applications building with VS 2010 using the Windows 8.1 SDK 
* _DirectXMesh_Windows10_ is for universal Windows apps building with VS 2015 targeting Windows  10
* _DirectXMesh_Windows81_ is for Windows Store apps building with VS 2013 targeting Windows 8.1 
* _DirectXMesh_Windows8_ is for Windows Store apps building with VS 2012 targeting Windows 8 
* _DirectXMesh_WindowsPhone81_ is for Windows phone 8.1 apps building with VS 2013 Update 2 or later. 
* _DirectXMesh_XboxOneXDK_ is for Xbox One exclusive applications building with VS 2012 using the Xbox One XDK 
* _DirectXMesh_XboxOneADK_ is for Xbox One hub apps building with VS 2012 using the Xbox One ADK

In your application's project, right-click on the Project and use "References...", then "Add New Reference...", and then check the DirectXMesh project name and click OK. For a Windows Store app, Windows phone, or Xbox One solution, you need to set Reference Assembly Output to false since DirectXMesh is a static C++ library and not a WinRT component.

In your application's project settings, on the "C++ / General" page set Configuration to "All Configurations", set Platform to "All Platforms", and then add the relative path to `DirectXMesh;`--assuming you have the DirectXMesh folder in the same directory as your sln file, it should be `$(SolutionDir$)\DirectXMesh;`--to the Additional Include Directories properties. Click Apply.

When using VS 2010 with the [Windows 8.1 SDK](http://go.microsoft.com/fwlink/?LinkID=323507), you'll need to apply the [correct .props files](http://blogs.msdn.com/b/vcblog/archive/2012/11/23/using-the-windows-8-sdk-with-visual-studio-2010-configuring-multiple-projects.aspx) to your projects as well as use the correct DirectXMesh project.  

See the [Visual C++ Team Blog](http://blogs.msdn.com/b/vcblog/archive/2010/05/03/flexible-project-to-project-references.aspx)