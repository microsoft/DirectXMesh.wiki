|[[DirectXMesh]]|
|---|

Returns a failure ``HRESULT`` if the mesh description is invalid, and optionally includes diagnostic messages describing the problem(s) encountered. [[Clean]] can fix many of these issues.

```cpp
HRESULT Validate(
   const uint16_t* indices, size_t nFaces, size_t nVerts,
   const uint32_t* adjacency,
   VALIDATE_FLAGS flags, std::wstring* msgs = nullptr );

HRESULT Validate(
   const uint32_t* indices, size_t nFaces, size_t nVerts,
   const uint32_t* adjacency,
   VALIDATE_FLAGS flags, std::wstring* msgs = nullptr );
```

# Parameters

_flags_: Combination of control flags to indicate what issues to detect.
* ``VALIDATE_DEFAULT`` is used to detect the most basic problems such as invalid index entries. If _adjacency_ is provided, then that array is also validated.
* ``VALIDATE_BACKFACING`` is used to detect a duplicate neighbor which usually indicates inconsistent winding order. This requires _adjacency_.
* ``VALIDATE_BOWTIES`` is used to detect two fans of triangles that use the same vertex, but are not adjacent. This requires _adjacency_.
* ``VALIDATE_DEGENERATE`` detects triangles with repeated vertex indices. It does not test positions for collinearity or coincident vertices with different indices. This does not require _adjacency_.
* ``VALIDATE_UNUSED`` is used to detect issues with 'unused' triangles such as partial 'unused' faces. If _adjacency_ is provided, it also validates that 'unused' faces are not neighbors of other faces.
* ``VALIDATE_ASYMMETRIC_ADJ`` is used to check that every neighbor face links back to the original face. This requires _adjacency_.

Depending on the flags combinations, _adjacency_ can be nullptr.

_msgs_: An optional string description of the problems encountered. This is an empty string if the mesh is valid. Can be nullptr if messages are not desired.

# Returns

Returns ``S_OK`` if the mesh is valid with respect to the provided control flags.

Will return ``E_FAIL`` if the mesh is not valid with respect to the provided control flags.

Other possible failure codes include ``E_INVALIDARG``, ``E_OUTOFMEMORY``, and ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``.

# Exceptions

In most cases these functions will succeed or return a ``HRESULT`` error code.

These functions make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks

The 2026 validation hardening checks out-of-range neighbor indices before following adjacency links. Bowtie detection skips degenerate and unused faces, including partially unused faces containing any `uint16_t(-1)` or `uint32_t(-1)` index. Use `VALIDATE_UNUSED` to report partially unused faces rather than allowing them to be skipped.

Index and adjacency range checks run before bowtie traversal; an invalid mesh returns `E_FAIL` even when diagnostic messages are requested. These checks do not replace the caller's responsibility to provide buffers of the declared sizes.

# Example

```cpp
auto mesh = std::make_unique<DX::WaveFrontReader<uint16_t>>();

if ( FAILED( mesh->Load( L"test.obj" ) ) )
   // Error

size_t nFaces = mesh->indices.size() / 3;
size_t nVerts = mesh->vertices.size();

hr = Validate( mesh->indices.data(), nFaces, nVerts, nullptr, VALIDATE_DEFAULT );
if ( FAILED(hr) )
   // E_FAIL indicates that mesh failed validation
```
