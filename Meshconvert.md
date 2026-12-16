[![meshconvert.exe](https://img.shields.io/github/downloads/Microsoft/DirectXMesh/latest/meshconvert.exe?style=for-the-badge)](https://github.com/microsoft/DirectXMesh/releases/latest/download/meshconvert.exe)

This DirectXMesh sample is an implementation of the **meshconvert** command-line utility from the DirectX SDK using DirectXMesh rather than D3DX. This tool imports geometry and prepares it for runtime use including generating normals and tangent frames, performing vertex-cache optimization, and writing it to a file format suited for runtime use.

_The original tool imported from legacy X files. This version imports from WaveFront Object (OBJ) or VBO files._

# Installation

```
winget install Microsoft.DirectX.Mesh
```

> Meshconvert can be built from source in this project as well.

# Syntax
``Meshconvert.exe`` uses the following command syntax:

```
meshconvert [options] [--file-list <filename>] <file-name(s)>
```

The file-name parameter indicates the file(s) to convert.

> The command-line parsing uses Windows-style `-` or `/` for options. It also has some POSIX-like behavior: it supports ``--version`` and ``--help`` command-line options, and the use of ``--`` disables further options parsing to support filenames that begin with `-` or `/` characters. There are 'GNU long options' style command-line parameters that use ``--`` as well.

Running `meshconvert` without arguments prints brief usage. Use `meshconvert help`, `meshconvert /?`, or `meshconvert --help` for full help. Since March 2026, `meshconvert feedback` opens the project's GitHub issues page in the default browser. `help` and `feedback` must be the first argument.

# Vertex colors

Since the December 2026 release, OBJ input supports the non-standard `v x y z r g b` extension through [[WaveFrontReader]]. RGB colors are imported with alpha set to 1; positions without explicit colors use white when other positions in the file have colors. The imported colors can be written to SDKMESH or CMO output. `-fc` selects the SDKMESH color encoding; CMO uses its fixed packed color format. VBO and OBJ output do not preserve vertex colors.

# Optional Switches Description

## File options
**-r**: Input file names can contain wildcard characters (``?`` or ``*``). If this switch is used, subdirectories are also searched.

**-flist _filename_**, **--file-list _filename_**: Uses the provided filename as a text file containing a list of input files (one per line). Ignores lines that begin with ``#`` (used for comments). Wildcards are expanded without recursion; prefix a later entry with `-` to exclude matching files from this list. Does not support providing additional command-line arguments.

**-o _filename_**: specifies output filename which is otherwise generated from the input file name. Use of this switch supports only one input file.

**-l**, **--to-lowercase**: Forces the output path & filename to all lower-case. *Windows file system is case-insensitive by default, but some programs like git are case-sensitive*.

**-y**, **--overwrite**: overwrite existing output file if any. By default, the tool will abort if the output file already exists.



## Normal/Tangent options

**-n**, **--normals-by-angle**: generate normals weighted by angle  
**-na**, **--normals-by-area**: generate normals weighted by area  
**-ne**, **--normals-by-equal**: generate normals weighted equally

**-t**, **--tangents**: generate tangents.   
**-tb**, **--tangent-frame**: generate tangents and bi-tangents (aka bi-normals).

**-fn _format_**, **--normal-format _format_**: Sets the format for writing vertex normals/tangents/bi-normals for ``SDKMESH`` output: ``float3`` (the default), ``float16_4``, or ``r11g11b10`` (x2 biased). This switch is not supported by ``CMO`` or ``VBO``.

**-cw**, **--clockwise**: faces are clockwise (defaults to counter-clockwise) for generating normal


## Face-winding options

**-flip**, **--flip-face-winding**: reverses the winding of faces   


## Texture coordinate options

**--flip-u**: inverts the u texture coordinate  
**--flip-v**: inverts the v texture coordinate (Direct3D vs. OpenGL image orientation)  


## Vertex/index options

**--flip-z**: negates the z component (RH vs. LH view systems)

**-ib32**, **--index-buffer-32-bit**: Forces the use of 32-bit indices for ``SDKMESH`` output. By default it will attempt to write 16-bit indices if possible. This switch is not supported by ``CMO`` or ``VBO``.

**-fuv _format_**, **--uv-format _format_**: Sets the format for writing vertex texture coordinates for ``SDKMESH`` output: ``float2`` (the default) or ``float16_2``. This switch is not supported by ``CMO`` or ``VBO``.

**-fc _format_**, **--color-format _format_**: Sets the format for writing vertex color for ``SDKMESH`` output: ``bgra`` (the default), ``rgba``, ``float4``, ``float16_4``, ``rgba_10`` or ``r11g11b10``. This switch is not supported by ``CMO`` or ``VBO``.


## Optimization options

**-op**, **--optimize**: vertex cache optimize the mesh (implies -c) using the Hoppe algorithm.   
**-oplru**, **--optimize-lru**: vertex cache optimize the mesh (implies -c) using the Forsyth algorithm.

**-c**, **--clean**: mesh cleaning including vertex duplication for attribute sets.

**-ta**, **--topological-adjacency**: when generating adjacency use topological adjacency (the default)   
**-ga**, **--geometric-adjacency**: when generating adjacency use geometric adjacency (uses epsilon of 1e-5f)


## Output format options

**-ft _file-type_**, **--file-type _file-type_**: A file type for the output mesh. Use one of the following. The default value is ``sdkmesh``.
  * `sdkmesh`: output an ``SDKMESH`` file (the default)
  * `sdkmesh2`: output an ``SDKMESH`` file with PBR materials
  * `cmo`: output a Visual Studio ``CMO`` file (requires normals, tangents and texture coordinates)
  * `vbo`: output a ``VBO`` file (requires normals and texture coordinates)
  * `obj`: output a WaveFront Object ``OBJ`` file

**-nodds**: prevents extension renaming in exported materials. By default, texture filenames are converted from an existing image extension to .dds assuming they are going to be processed by 'texconv'. This flag prevents the renaming and leaves the original extension.


## Miscellaneous options

**-nologo**: suppress copyright message.

# Example

```
meshconvert cup.obj -n -op
```

This loads the geometry in a Wavefront OBJ file 'cup.obj', generates normals (using weight by angle), performs vertex-cache optimization, and then writes the result to ``cup.sdkmesh``.
