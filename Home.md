https://go.microsoft.com/fwlink/?LinkID=324981

[![OpenSSF Best Practices](https://www.bestpractices.dev/projects/8938/badge)](https://www.bestpractices.dev/projects/8938)

[![GitHub All Releases](https://img.shields.io/github/downloads/Microsoft/DirectXMesh/total?style=for-the-badge) ![GitHub Release Date](https://img.shields.io/github/release-date/Microsoft/DirectXMesh?style=for-the-badge)](https://github.com/microsoft/DirectXMesh/releases/latest)

[![Nuget UWP](https://img.shields.io/nuget/dt/directxmesh_uwp?label=NuGet%20%28UWP%29&style=for-the-badge)](https://www.nuget.org/packages/directxmesh_uwp/) [![Nuget Win10](https://img.shields.io/nuget/dt/directxmesh_desktop_win10?label=NuGet%20%28Win10%29&style=for-the-badge)](https://www.nuget.org/packages/directxmesh_desktop_win10/)

![GitHub last commit](https://img.shields.io/github/last-commit/Microsoft/DirectXMesh?style=for-the-badge)
![Code size](https://img.shields.io/github/languages/code-size/Microsoft/DirectXMesh?style=for-the-badge)
![Vcpkg Version](https://img.shields.io/vcpkg/v/directxmesh?style=for-the-badge)
![WinGet Package Version](https://img.shields.io/winget/v/Microsoft.DirectX.Mesh?style=for-the-badge&label=winget)

![Azure DevOps VS 2022](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/2189?label=BUILD%20%28VS%202022%29&style=for-the-badge)
![Azure DevOps GDK VS 2022](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/2191?label=BUILD%20%28GDK%28VS%202022%29&&style=for-the-badge)

![Azure DevOps CMake](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/2192?label=BUILD%20%28CMake%29&style=for-the-badge)
![Azure DevOps CMake Latest](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/2193?label=BUILD%20%28CMake%20VS%202022%29&style=for-the-badge)

![GitHub Actions Workflow Ubuntu](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXMesh/wsl.yml?style=for-the-badge&label=WSL%20(GCC%2012%2F13%2F14%20CLANG%2016%2F17%2F18))
![Azure DevOps WSL](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/2195?label=BUILD%20%28WSL%20GCC%2011%29&style=for-the-badge)
![Azure DevOps MinGW](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/2196?label=BUILD%20%28MinGW%29&style=for-the-badge)

![Azure DevOps test suite build VS 2022](https://img.shields.io/azure-devops/build/mscodehub/c083e54b-cdc7-4b8b-8bf6-0d874500b610/2198?label=BUILD%20%28TEST%20SUITE%20VS%202022%29&style=for-the-badge)
![GitHub Actions test suite VS 2022/VS2026](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXMesh/test.yml?style=for-the-badge&label=TEST%20SUITE%20(VS%202026))
![GitHub Actions native arm64 build](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXMesh/arm64.yml?style=for-the-badge&label=TEST%20SUITE%20(ARM64))

![GitHub Actions Workflow Build Verification Test x64](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXMesh/bvt.yml?style=for-the-badge&label=BVT%20(x64))
![GitHub Actions Workflow Build Verification Test arm64](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXMesh/arm64bvt.yml?style=for-the-badge&label=BVT%20(ARM64))
![GitHub Actions Workflow using VCPKG](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXMesh/vcpkg.yml?style=for-the-badge&label=VCPKG)
![GitHub Actions Workflow Super-Linter](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXMesh/lint.yml?style=for-the-badge&label=LINT)

![DirectX Logo](https://github.com/Microsoft/DirectXMesh/wiki/X_jpg.jpg) **DirectXMesh**, a shared source library for performing various geometry content processing operations including generating normals and tangent frames, triangle adjacency computations, vertex cache optimization, and meshlet generation.

See this [blog post](https://walbourn.github.io/directxmesh/) for an overview. For some recent changes, see [this blog post](https://walbourn.github.io/github-project-updates-2025/).

[[Getting Started]]

[[Integration]]

[[DirectXMesh]] library

[[Utilities]]

[[Meshconvert]] tool

[[Geometry formats]]

[[Resources]]

# NuGet

DirectXMesh is also available from the NuGet Gallery:
- [Windows desktop app using VS 2022 or VS 2026 for Windows 10 / DX 12](https://www.nuget.org/packages/directxmesh_desktop_win10/) *includes ARM64*
- [Universal Windows Platform apps using VS 2022](https://www.nuget.org/packages/directxmesh_uwp/)

# vcpkg C++ Package Manager

DirectXMesh has a vcpkg installation [port](https://github.com/microsoft/vcpkg/tree/master/ports/directxmesh) as well.

# Porting from D3DX
See [this post](https://aka.ms/Kfsdiu) for a complete listing of D3DX equivalents.

# Support

For questions, consider using [Stack Overflow](https://stackoverflow.com/questions/tagged/directxtk) with the *directxtk* tag, or the [DirectX Discord Server](https://discord.gg/directx) in the *dx12-developers* or *dx9-dx11-developers* channel.

For bug reports and feature requests, please use GitHub [issues](https://github.com/microsoft/DirectXMesh/issues) for this project.

# Security

The DirectXMesh library functions are invoked by client code. While effort is made to validate parameters and arguments in code, the client code is responsible for validating any relevant user-input. The `WaveFrontReader.h` parser is subjected to fuzz testing.

This project is subject to Microsoft's Open Source [Security Policy](https://github.com/microsoft/DirectXMesh/blob/main/SECURITY.md).

For a list of known vulnerabilities, see [GitHub](https://github.com/microsoft/DirectXMesh/security/advisories).

A [minisign](https://jedisct1.github.io/minisign/) signature file is attached to the GitHub release. To verify the signature, download the `.minisig` file and `.zip` and run:

```
winget install --id jedisct1.minisign -e
minisign -Vm DirectXMesh-???.zip -P RWTzwEYN1MsFqkM7jZSD40qno+B4scRpbEYkiAvP6fpEE1D+r/IA9Dqc
```

The pre-built binaries attached to the release are Authenticode signed with the *Microsoft 3rd Party Application Component* certificate.

# Contributing

This project welcomes contributions and suggestions. Most contributions require you to agree to a Contributor License Agreement (CLA) declaring that you have the right to, and actually do, grant us the rights to use your contribution. For details, visit https://cla.opensource.microsoft.com.

When you submit a pull request, a CLA bot will automatically determine whether you need to provide a CLA and decorate the PR appropriately (e.g., status check, comment). Simply follow the instructions provided by the bot. You will only need to do this once across all repos using our CLA.

Tests for new features should also be submitted as a PR to the [Test Suite](https://github.com/walbourn/directxmeshtest/wiki) repository.

Information on coding-style can be found [here](https://github.com/microsoft/DirectXTK/wiki/Implementation).

# Code of Conduct

This project has adopted the [Microsoft Open Source Code of Conduct](https://opensource.microsoft.com/codeofconduct/). For more information see the [Code of Conduct FAQ](https://opensource.microsoft.com/codeofconduct/faq/) or contact [opencode@microsoft.com](mailto:opencode@microsoft.com) with any additional questions or comments.

# Trademarks

This project may contain trademarks or logos for projects, products, or services. Authorized use of Microsoft trademarks or logos is subject to and must follow [Microsoft's Trademark & Brand Guidelines](https://www.microsoft.com/en-us/legal/intellectualproperty/trademarks/usage/general). Use of Microsoft trademarks or logos in modified versions of this project must not cause confusion or imply Microsoft sponsorship. Any use of third-party trademarks or logos are subject to those third-party's policies.

# Governance

This project currently runs on a 'single-maintainer' governance model run by Chuck Walbourn. Contributions and participation from others is encouraged, but over the years it's mostly been a solo project.

# Credits

The DirectXMesh library is the work of Chuck Walbourn, with contributions from Dr. Hugues Hoppe, Alex Nankervis, James Stanard, Craig Peeper, and the numerous other Microsoft engineers who developed the D3DX utility library over the years.

Thanks to Matt Hurliman for his contribution of the meshlet generation functions.

Thanks to Adrian Stone (Game Angst) for the public domain implementation of Tom Forsyth's linear-speed vertex cache optimization, and thanks to Tom Forsyth for his contribution.

Thanks to Andrew Farrier and Scott Matloff for their on-going help with code reviews.


