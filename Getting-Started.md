The DirectXMesh library provides functions for mesh-processing operations to prepare geometry for rendering by Direct3D. The project includes a C++ library, some optional Utility C++ files, and a program built using the library.

```mermaid
flowchart TD
    A(DirectXMesh C++ Library)
    A-->C
    B(<b>Utilities</b><br />WaveFrontReader)
    B-->C
    C[meshconvert]
```

The DirectXMesh library itself consists of a few functional areas:

```mermaid
graph LR

subgraph IB/VB cache optimization
    I[Attribute Sort]
    F[OptimizeFaces]
    L[OptimizeFacesLRU]
    V[OptimizeVertices]
end

subgraph Vertex Buffers
   R[Reader]
   W[Writer]
end

subgraph Input Layouts
    1[D3D11]
    2[D3D12]
end

subgraph Geometry operations
    A[Adjacency]
    C[Clean and validate]
    N[Normals, tangents,<br />and bi-tangents]
    D[Vertex weld]
    T[Concat]
    E[Helper functions]
end
```

# Command-line Tool

The program **meshconvert** is a command-line tool for reading geometry data from a [Wavefront obj](https://en.wikipedia.org/wiki/Wavefront_.obj_file) format file, doing various mesh operations, and then writing out a 'runtime' mesh format such as CMO, SDKMESH, or VBO. For example, this reads data from a WaveFront obj file ``cup.obj``, generates normals, and then writes out the result to a VBO.

```
meshconvert cup.obj -n -ft vbo
```

* ``SDKMESH`` was created for the legacy DirectX SDK as a replacement for ".X" files used in older samples. The original format was updated with a variant that supports PBR materials. The *DirectX Tool Kit* supports loading these files. For technical details on the format, see [SDKMESH.h](https://github.com/microsoft/DirectXMesh/blob/main/Meshconvert/SDKMesh.h).

* ``CMO`` or Compiled Mesh Object was introduced with Visual Studio 2012 in their Mesh Content Pipeline. Note that the mesh pipeline was removed in VS 2022 17.9.3 or later due to security concerns. The *DirectX Tool Kit* supports loading these files. For technical details on the format, see [CMO.h](https://github.com/microsoft/DirectXTK12/blob/main/Src/CMO.h).

* ``VBO`` or Vertex Buffer Object was introduced with Windows 8 era DirectX Samples. It's trivial format containing two counts, a Vertex Buffer in a fixed vertex format, and a 16-bit Index Buffer. The *DirectX Tool Kit* supports loading these files. For technical details on the format, see [VBO.h](https://github.com/microsoft/DirectXTK12/blob/main/Src/vbo.h).

> While there are numerous widely-known formats for 3D model data, there is no single format that is considered 'standard' for runtime mesh content. As such, the *DirectXMesh* library itself does not have any code for saving mesh data to disk. Instead, the *meshconvert* command-line tool includes code for writing three common formats used in Microsoft samples.


# "Hello, World"

**TODO**

# Further reading

[[DirectXMesh]] provides details on how to build and link the library

See [[meshconvert]] for more details on the command-line tool.
