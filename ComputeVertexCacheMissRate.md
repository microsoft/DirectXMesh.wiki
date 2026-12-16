|[[DirectXMesh]]|
|---|

Returns the average cache miss ratio (ACMR) and average triangle vertex reuse (ATVR) for the post-transform vertex cache.

```cpp
void ComputeVertexCacheMissRate(
   const uint16_t* indices, size_t nFaces, size_t nVerts,
   size_t cacheSize, float& acmr, float& atvr );

void ComputeVertexCacheMissRate(
   const uint32_t* indices, size_t nFaces, size_t nVerts,
   size_t cacheSize, float& acmr, float& atvr );
```

# Parameters
Pass ``OPTFACES_V_DEFAULT`` as the _cacheSize_ to evaluate the 'device independent' optimization for [[OptimizeFaces]].

The resulting _acmr_ and _atvr_ are returned as out parameters. They are set to -1.f if there was an error with the input values, including an out-of-range vertex index, or if the scratch allocation fails. All-bits-set unused index entries are skipped.

# Returns

None.

# Exceptions

The public functions are not declared `noexcept`.

# Example

```cpp
uint16_t g_fmCubeIndices16[ 12*3 ] =
{
   3,1,0,
   2,1,3,

   6,4,5,
   7,4,6,

   11,9,8,
   10,9,11,

   14,12,13,
   15,12,14,

   19,17,16,
   18,17,19,

   22,20,21,
   23,20,22
};

float acmr, atvr;
ComputeVertexCacheMissRate( g_fmCubeIndices16, 12, 24, OPTFACES_V_DEFAULT, acmr, atvr );

// acmr is 2.f, atvr is 1.f
```

# Further reading

[ACMR and ATVR](https://www.realtimerendering.com/blog/acmr-and-atvr/)
