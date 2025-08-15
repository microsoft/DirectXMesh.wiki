|[[DirectXMesh]]|
|---|

Returns a list of face offsets and counts based on the input attributes id array.

```cpp
std::vector<std::pair<size_t,size_t>> ComputeSubsets(
    const uint32_t* attributes, size_t nFaces );
```

# Returns

The result is a ``std::vector`` of value pairs (as a ``std::pair<size_t,size_t>``) where each _first_ value is the offset in the faces array for the start of the attribute subset, and _second_ is the number of faces in that attribute subset.

On failure, the result is *empty* or contains a single subset containing all faces.

# Exceptions

This function makes use of *Standard C++ Library* containers so can throw C++ exceptions.

# Remark
For a sorted attribute array, it returns a minimum length list of subsets which covers all faces.

# Example

```cpp
uint32_t cubeAttributes[ 12 ] = { 0, 0, 1, 1, 2, 2, 3, 3, 3, 3, 5, 5 };

auto subsets = ComputeSubsets( cubeAttributes, 12 );

// subsets contains 5 pairs: <0, 2>, <2, 2>, <4, 2>, <6, 4>, <10, 2>
```
