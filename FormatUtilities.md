|[[DirectXMesh]]|
|---|

These functions provide information about DXGI formats as applied to vertex buffers & index buffers.

```cpp
bool IsValidVB(DXGI_FORMAT fmt);
```

```cpp
constexpr bool IsValidIB(_In_ DXGI_FORMAT fmt);
```

```cpp
size_t BytesPerElement(DXGI_FORMAT fmt);
```

# Parameters

These functions all take a ``DXGI_FORMAT`` as input.

# Returns

``IsValidVB``, ``IsValidIB`` return true if the input format is a valid format for a Direct3D vertex/index buffer.

``BytesPerElement`` returns the number of bytes used in a vertex/index buffer for the given DXGI format. It returns 0 for a format that is not a valid VB/IB. For example, ``DXGI_FORMAT_R32G32B32_FLOAT`` returns 12.

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

Depending on Direct3D hardware feature level, some 'valid' DXGI formats may not be supported by the given device at runtime. Refer to [Microsoft Docs](https://docs.microsoft.com/windows/win32/direct3d12/hardware-feature-levels) for details.
