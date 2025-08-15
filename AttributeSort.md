|[[DirectXMesh]]|
|---|

Reorders the faces grouping together all those that use the same attribute id.

> This optimizes draw submission by minimizing state changes and maximizing draw batches.

```cpp
HRESULT AttributeSort(
   size_t nFaces, uint32_t* attributes, uint32_t* faceRemap );
```

# Parameters

The _attributes_ array is sorted by this function, and is used as both an input and an output.

_faceRemap_ indicates the new face ordering: ``oldLoc = faceRemap[newLoc]``. See [[ReorderIB]] and [[ReorderIBAndAdjacency]] for details.

# Returns

Returns success or failure as a ``HRESULT`` error code (``E_INVALIDARG`` or ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``).

# Exceptions

In most cases this function will succeed or return an ``HRESULT`` error code.

This function make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks

This function does not duplicate any vertices. The ideal attribute sort for vertex pre-transform cache optimization ensures that each vertex is only used once for a given attribute. This can be accomplished by calling [[Clean]] before doing this sort.
