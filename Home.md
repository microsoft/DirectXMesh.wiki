http://go.microsoft.com/fwlink/?LinkID=324981

[![GitHub All Releases](https://img.shields.io/github/downloads/Microsoft/DirectXMesh/total?style=for-the-badge) ![GitHub Release Date](https://img.shields.io/github/release-date/Microsoft/DirectXMesh?style=for-the-badge)](https://github.com/microsoft/DirectXMesh/releases/latest)

[![Nuget UWP](https://img.shields.io/nuget/dt/directxmesh_uwp?label=NuGet%20%28UWP%29&style=for-the-badge)](https://www.nuget.org/packages/directxmesh_uwp/) [![Nuget Win32](https://img.shields.io/nuget/dt/directxmesh_desktop_2017?label=NuGet%20%28Win32%29&style=for-the-badge)](https://www.nuget.org/packages/directxmesh_desktop_2017/) [![Nuget Win10](https://img.shields.io/nuget/dt/directxmesh_desktop_win10?label=NuGet%20%28Win10%29&style=for-the-badge)](https://www.nuget.org/packages/directxmesh_desktop_win10/) [![Nuget VS2015](https://img.shields.io/nuget/dt/directxmesh_desktop_2015?label=NuGet%20%28VS2015%29&style=for-the-badge)](https://www.nuget.org/packages/directxmesh_desktop_2015/)

![GitHub last commit](https://img.shields.io/github/last-commit/Microsoft/DirectXMesh?style=for-the-badge)
![Azure DevOps build](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/1142?style=for-the-badge)
![Azure DevOps test suite build](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/1153?label=BUILD%20%28TEST%20SUITE%29&style=for-the-badge)

![DirectX Logo](https://github.com/Microsoft/DirectXMesh/wiki/X_jpg.jpg) **DirectXMesh**, a shared source library for performing various geometry content processing operations including generating normals and tangent frames, triangle adjacency computations, vertex cache optimization, and meshlet generation.

See this [blog post](https://walbourn.github.io/directxmesh/) for an overview

[[DirectXMesh]] library

[[Meshconvert]] utility

[[Geometry formats]]

[[Resources]]

# CodePlex
DirectXMesh was formerly hosted on [CodePlex](https://directxmesh.codeplex.com/).

# NuGet
DirectXMesh is also available on NuGet
* [Universal Windows Platform apps](https://www.nuget.org/packages/directxmesh_uwp)
* [Windows desktop app using VS 2017 or VS 2019](https://www.nuget.org/packages/directxmesh_desktop_2017)
* [Windows desktop app using VS 2017 or VS 2019 for Windows 10](https://www.nuget.org/packages/directxmesh_desktop_win10)

# Porting from D3DX
See [this post](https://aka.ms/Kfsdiu) for a complete listing of D3DX equivalents.

# Credits

The DirectXMesh library is the work of Chuck Walbourn, with contributions from Dr. Hugues Hoppe, Alex Nankervis, James Stanard, Craig Peeper, and the numerous other Microsoft engineers who developed the D3DX utility library over the years.

Thanks to Matt Hurliman for his contribution of the meshlet generation functions.

Thanks to Adrian Stone (Game Angst) for the public domain implementation of Tom Forsyth's linear-speed vertex cache optimization, and thanks to Tom Forsyth for his contribution.
