//--------------------------------------------------------------------------------------
// File: vbodump.cpp
//
// VBO file content examination utility
//
// Copyright (c) Microsoft Corporation. All rights reserved.
// Licensed under the MIT License.
//--------------------------------------------------------------------------------------

#include <windows.h>
#include <stdio.h>
#include <memory>

#include <DirectXMath.h>

using namespace DirectX;

//---------------------------------------------------------------------------------
struct handle_closer { void operator()(HANDLE h) { if (h) CloseHandle(h); } };

typedef public std::unique_ptr<void, handle_closer> ScopedHandle;

inline HANDLE safe_handle( HANDLE h ) { return (h == INVALID_HANDLE_VALUE) ? 0 : h; }

//---------------------------------------------------------------------------------
namespace VBO
{

#pragma pack(push,1)

    struct header_t
    {
        uint32_t numVertices;
        uint32_t numIndices;
    };

    struct vertex_t
    {
        DirectX::XMFLOAT3 position;
        DirectX::XMFLOAT3 normal;
        DirectX::XMFLOAT2 textureCoordinate;
    };

#pragma pack(pop)

    static_assert(sizeof(header_t) == 8, "VBO header size mismatch");
    static_assert(sizeof(vertex_t) == 32, "VBO header size mismatch");
}; // namespace


//---------------------------------------------------------------------------------
static HRESULT LoadDataFromFile( _In_z_ const wchar_t* fileName,
                                 std::unique_ptr<uint8_t[]>& data,
                                 size_t& dataSize)
{
    // open the file
#if (_WIN32_WINNT >= 0x0602 /*_WIN32_WINNT_WIN8*/)
    ScopedHandle hFile( safe_handle( CreateFile2( fileName,
                                                  GENERIC_READ,
                                                  FILE_SHARE_READ,
                                                  OPEN_EXISTING,
                                                  nullptr ) ) );
#else
    ScopedHandle hFile( safe_handle( CreateFileW( fileName,
                                                  GENERIC_READ,
                                                  FILE_SHARE_READ,
                                                  nullptr,
                                                  OPEN_EXISTING,
                                                  FILE_ATTRIBUTE_NORMAL,
                                                  nullptr ) ) );
#endif
    if ( !hFile )
        return HRESULT_FROM_WIN32( GetLastError() );

    // Get the file size
    LARGE_INTEGER FileSize = {};

#if (_WIN32_WINNT >= _WIN32_WINNT_VISTA)
    FILE_STANDARD_INFO fileInfo;
    if ( !GetFileInformationByHandleEx( hFile.get(), FileStandardInfo, &fileInfo, sizeof(fileInfo) ) )
    {
        return HRESULT_FROM_WIN32( GetLastError() );
    }
    FileSize = fileInfo.EndOfFile;
#else
    GetFileSizeEx( hFile.get(), &FileSize );
#endif

    // File is too big for 32-bit allocation, so reject read
    if( FileSize.HighPart > 0 )
    {
        return E_FAIL;
    }

    // Need at least enough data to fill the header
    if( FileSize.LowPart < sizeof(VBO::header_t) )
    {
        return E_FAIL;
    }

    // create enough space for the file data
    data.reset( new (std::nothrow) uint8_t[ FileSize.LowPart ] );
    if ( !data )
    {
        return E_OUTOFMEMORY;
    }

    // read the data in
    DWORD BytesRead = 0;
    if( !ReadFile( hFile.get(), data.get(), FileSize.LowPart, &BytesRead, NULL ) )
    {
        return HRESULT_FROM_WIN32( GetLastError() );
    }

    if( BytesRead < FileSize.LowPart )
    {
        return E_FAIL;
    }

    dataSize = FileSize.LowPart;

    return S_OK;
}


//---------------------------------------------------------------------------------
static void DumpVB( const VBO::vertex_t* vb, size_t count, bool full )
{
    bool ellipsis = false;

    size_t lowbound = 5;
    size_t hibound = ( count > 5 ) ? ( count - 5 ) : 0;
    
    wprintf(L"%Iu vertices\n", count);

    if ( !full )
        return;

    auto vptr = vb;
    for( size_t j = 0; j < count; ++j, ++vptr )
    {
        if ( ( j >= lowbound ) && (j < hibound ) )
        {
            if ( !ellipsis )
            {
                ellipsis = true;
                wprintf( L"...\n" );
            }
            continue;
        }

        wprintf( L"%6Iu:\tP:(%f, %f, %f)\n\tN:(%f, %f, %f)\n\tT:(%f, %f)\n", j+1,
                 vptr->position.x, vptr->position.y, vptr->position.z,
                 vptr->normal.x, vptr->normal.y, vptr->normal.z,
                 vptr->textureCoordinate.x, vptr->textureCoordinate.y );
    }
}

//---------------------------------------------------------------------------------
template<typename index_t>
static void DumpIB( const index_t* ib, size_t count, bool full )
{
    bool ellipsis = false;

    size_t nFaces = count / 3;

    size_t lowbound = 5;
    size_t hibound = ( nFaces > 5 ) ? ( nFaces - 5 ) : 0;

    wprintf(L"%Iu indices (%Iu faces)\n", count, nFaces);

    if ( !full )
        return;

    const index_t* iptr = ib;
    for( size_t j = 0; j < nFaces; ++j, iptr += 3 )
    {
        if ( ( j >= lowbound ) && (j < hibound ) )
        {
            if ( !ellipsis )
            {
                ellipsis = true;
                wprintf( L"...\n" );
            }
            continue;
        }

        wprintf( L"%6Iu:\t%u, %u, %u\n", j+1, *iptr, *(iptr+1), *(iptr+2) );
    }
}


//---------------------------------------------------------------------------------
int wmain( int argc, wchar_t *argv[ ], wchar_t *envp[ ]  )
{
    using namespace VBO;

    UNREFERENCED_PARAMETER( envp );
    if ( argc != 2 && argc != 3 )
    {
       wprintf( L"Usage: %s <filename.vbo> [-full]\n", argv[0] );
       return -1;
    }

    bool fulldump = false;

    if ( argc == 3 )
    {
        if ( !_wcsicmp( argv[2], L"-full" ) || !_wcsicmp( argv[2], L"/full" ) )
        {
            fulldump = true;
        }
        else
        {
            wprintf( L"ERROR: Unknown switch '%s'\n", argv[2] );
            return -1;
        }
    }
 
    size_t dataSize = 0;
    std::unique_ptr<uint8_t[]> data;
    HRESULT hr = LoadDataFromFile( argv[1], data, dataSize );
    if(FAILED(hr))
    {
        wprintf( L"ERROR: failed to load %s\n", argv[1] );
        return -1;
    }

    const uint8_t* meshData = data.get();

    auto header = reinterpret_cast<const header_t *>( meshData );
    size_t usedSize = sizeof(header_t);
    
    if ( !header->numVertices || !header->numIndices )
    {
        wprintf( L"ERROR: Needs both verts and indices (verts: %u, indices: %u)\n", header->numVertices, header->numIndices );
        return -1;
    }

    wprintf( L"VBO %s\n", argv[1] );

    if ( header->numVertices >= UINT16_MAX )
        wprintf( L"WARNING: Contains more vertices than can be addresed by a 16-bit index buffer!\n");

    auto vb = reinterpret_cast<const vertex_t *>( meshData + usedSize );
    usedSize += sizeof(vertex_t) * header->numVertices;

    if ( usedSize > dataSize )
    {
        wprintf( L"ERROR: Not enough data in VBO file for vertices\n");
        return -1;
    }

    DumpVB( vb, header->numVertices, fulldump );

    auto ib = reinterpret_cast<const uint16_t *>( meshData + usedSize );
    usedSize += sizeof(uint16_t) * header->numIndices;

    if ( usedSize > dataSize )
    {
        wprintf( L"ERROR: Not enough data in VBO file for indices\n");
        return -1;
    }

    DumpIB( ib, header->numIndices, fulldump );
    
    return 0;
}
