// Copyright (c) Microsoft Corporation. All rights reserved.
// Licensed under the MIT License.

#include <windows.h>

#include <stdio.h>

#include <d3d9.h>

#pragma comment(lib,"user32.lib")
#pragma comment(lib,"d3d9.lib")

int main()
{
    auto pDirect3D = Direct3DCreate9( D3D_SDK_VERSION );
    if ( !pDirect3D )
    {
        printf("ERROR\n");
        return 1;
    }

    D3DPRESENT_PARAMETERS d3dpp; 
    ZeroMemory( &d3dpp, sizeof(d3dpp) );
    d3dpp.Windowed   = TRUE;
    d3dpp.SwapEffect = D3DSWAPEFFECT_COPY;

    LPDIRECT3DDEVICE9 pDevice = nullptr;
    if( FAILED( pDirect3D->CreateDevice( D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, GetDesktopWindow(),
                                         D3DCREATE_SOFTWARE_VERTEXPROCESSING,
                                         &d3dpp, &pDevice ) ) )
    {
        printf("ERROR\n");
        return 1;
    }

    if ( FAILED( pDevice->CreateQuery(D3DQUERYTYPE_VCACHE, NULL) ) )
    {
        printf("ERROR - VCACHE query not supported\n");
        return 1;
    }

    IDirect3DQuery9* pQuery = nullptr;
    if ( FAILED( pDevice->CreateQuery(D3DQUERYTYPE_VCACHE, &pQuery) ) )
    {
        printf("ERROR\n");
        return 1;
    }

    pQuery->Issue(D3DISSUE_END);

    D3DDEVINFO_VCACHE vcache;
    while(S_FALSE == pQuery->GetData( &vcache, sizeof(vcache), D3DGETDATA_FLUSH ))
        ;

    printf( (vcache.OptMethod == 1)
            ? "vertexCache (size %u, magic %u)" : "stripOrder",
            vcache.CacheSize, vcache.MagicNumber);

    pQuery->Release();
    pDevice->Release();
    pDirect3D->Release();

    return 0;
}
