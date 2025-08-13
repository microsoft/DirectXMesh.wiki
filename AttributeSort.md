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

# Exceptions

In most cases these functions will succeed or return an ``HRESULT`` error code (typically ``E_INVALIDARGS``, ``E_OUTOFMEMORY``, ``E_FAIL``, or ``E_UNEXPECTED``).

These functions make use of *Standard C++ Library* containers so can throw C++ exceptions in some cases.

# Remarks

This function does not duplicate any vertices. The ideal attribute sort for vertex pre-transform cache optimization ensures that each vertex is only used once for a given attribute. This can be accomplished by calling [[Clean]] before doing this sort.
