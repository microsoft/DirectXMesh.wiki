# Adding to a VS solution
## Using project-to-project references
In your application's solution, right-click on the Solution and use **Add \ Existing Project...** to add the appropriate ``.vcxproj`` file to your solution.

<table>
 <tr>
  <td>DirectXMesh_Desktop_2026</td>
  <td>Windows desktop applications for Windows 8.1 or later building with VS 2026 Community, Professional or higher with latest installed Windows 10 SDK.</td>
 </tr>
</table>

<table>
 <tr>
  <td>DirectXMesh_Desktop_2022</td>
  <td>Windows desktop applications for Windows 8.1 or later building with VS 2022 Community, Professional or higher with latest installed Windows SDK.</td>
 </tr>
 <tr>
  <td>DirectXMesh_Desktop_2022_Win10</td>
  <td>Windows desktop applications for Windows 10 / Windows 11 building with VS 2022 Community, Professional or higher with the latest installed Windows SDK. <I>This includes DirectX 12 support.</I></td>
 </tr>
 <tr>
  <td>DirectXMesh_Windows10_2022</td>
  <td>Universal Windows Platform (UWP) apps building with VS 2022 with the latest installed Windows SDK. <I>This includes DirectX 12 support.</I</td>
 </tr>
 <tr>
  <td>DirectXMesh_GDK_2022</td>
  <td>Windows 10, Windows 11, and Xbox games building with VS 2022 using the <a href="https://aka.ms/gamedevdocs">Microsoft GDK</a>.</td>
 </tr>
 <tr>
  <td>DirectXMesh_GDKX_2022</td>
  <td>Xbox games building with VS 2022 using the <a href="https://aka.ms/gamedevdocs">Microsoft GDK</a>.</td>
 </tr>
</table>

> For VS 2022, use of the [17.12](https://walbourn.github.io/vs-2022-update-12/) is required as all previous versions are no longer supported.

In your application's project, right-click on the **Project** and use "References...", then "Add New Reference...", and then check the _DirectXMesh_ project name and click OK. For a Universal Windows Platform (UWP) app or Xbox One solution, you need to set _Reference Assembly Output_ to false since DirectXMesh is a static C++ library and not a WinRT component.

In your application's project settings, on the "C++ / General" page set Configuration to "All Configurations", set Platform to "All Platforms", and then add the relative path to `DirectXMesh;`--assuming you have the DirectXMesh folder in the same directory as your ``sln`` file, it should be `$(SolutionDir$)\DirectXMesh;`--to the _Additional Include Directories_ properties. Click Apply.

See the [Visual C++ Team Blog](https://devblogs.microsoft.com/cppblog/flexible-project-to-project-references/)

## Using NuGet package manager
Alternatively you can use [NuGet](https://learn.microsoft.com/nuget/what-is-nuget) to install one of the DirectXMesh packages. Use *Project / Manage NuGet Packages...* then select "Online" and search for "DirectXMesh".

<table>
 <tr>
  <td><a href="https://www.nuget.org/packages/directxmesh_desktop_win10/">directxmesh_desktop_win10</a></td>
  <td>This NuGet package is configured for Windows desktop C++ applications building with VS 2022 or VS 2026 Community/Professional or higher for Windows 10 / Windows 11. <I>This includes DirectX 12 support and ARM64 binaries.</I></td>
 </tr>
 <tr>
  <td><a href="https://www.nuget.org/packages/directxmesh_uwp/">directxmesh_uwp</a></td>
  <td>This NuGet package is configured for Universal Windows Platform apps for Windows 10 / Windows 11 building with VS 2022 Community/Professional or higher. <I>This includes DirectX 12 support and ARM64 binaries.</I></td>
 </tr>
</table>

You should use the NuGet interface to check for updates if you have an older version installed.

### Archived
These packages are no longer supported:

* [Windows desktop app using VS 2019](https://www.nuget.org/packages/directxmesh_desktop_2019/)
* [Windows desktop app using VS 2017](https://www.nuget.org/packages/directxmesh_desktop_2017/)
* [Windows desktop app using VS 2015](https://www.nuget.org/packages/directxmesh_desktop_2015/)

## Using the vcpkg C++ library manager
_DirectXMesh_ is also available through the [vcpkg](https://github.com/microsoft/vcpkg) C++ Library Manager.

Using 'manifest-mode' is the recommended way to integrate VCPKG into your project.

For 'system-wide' access, use:

```
vcpkg install directxmesh
```

For the 64-bit version of the library, use:

```
vcpkg install directxmesh:x64-windows
```

For the Universal Windows Platform (UWP) versions, use:

```
vcpkg install directxmesh:x64-uwp
```

> ``arm``, ``arm64``, ``x86``, ``x64``, ``windows``, ``windows-static``, ``windows-static-md``, and ``uwp`` triplets are supported.

The **vcpkg** port supports three optional features. The default is to build without *DirectX 12* support except for UWP which always includes it.

* ``tools``: Installs meshconvert.exe command-line tool
* ``spectre``: Builds the library with Spectre-mitigation enabled
* ``dx12``: Adds DirectX 12 API support functions for Windows 10/Windows 11.

For [Windows Subsystem for Linux](https://learn.microsoft.com/windows/wsl/install-win10), use:

```
./vcpkg install directxmesh:x64-linux
```

```
./vcpkg install directxmesh:arm64-linux
```

> Non-Win32 support requires a C++17 conformant compiler & library. GNUC 9 will work; GNUC 11.3 or later is recommended.

For Xbox Series X|S with the *Microsoft GDK with Xbox Extensions* installed:

```
./vcpkg install directxmesh:x64-xbox-scarlett
```

For Xbox One with the *Microsoft GDK with Xbox Extensions* installed:

```
./vcpkg install directxmesh:x64-xbox-xboxone
```

> If using vcpkg+MSBuild integration and the DLL versions of the libraries (i.e. not the *-static* triplets), you will need to manually define the preprocessor symbol `DIRECTX_MESH_IMPORT` or you will get link errors. This is automatically set for CMake integration when using CMake targets.

# CMake

Building from source requires CMake 3.21 or later and uses C++17. The library target advertises C++11 for consumers of the public headers.

The principal build options are:

| Option | Default | Purpose |
|---|---|---|
| `BUILD_TOOLS` | `ON` | Build meshconvert; forced off for UWP and Xbox console targets. |
| `BUILD_DX12` | `ON` | Enable Direct3D 12 input-layout support on Windows; forced on for UWP and Xbox console targets. |
| `BUILD_SHARED_LIBS` | `OFF` | Build a shared library instead of the default static library. On Windows this builds a DLL. |

For Windows DLL builds, `DIRECTX_MESH_EXPORT` is private to the library target and `DIRECTX_MESH_IMPORT` is propagated to clients that link the CMake target. Do not define either symbol for static-library usage.

You can reference the *DirectXMesh* CMake package using:

```
find_package(directxmesh CONFIG REQUIRED)

target_link_libraries(foo Microsoft::DirectXMesh)
```

The [[Utilities]] folder with ``WaveFrontReader.h`` et al is also available in the CMake package as an opt-in component:

```
find_package(directxmesh CONFIG REQUIRED COMPONENTS library utils)

target_link_libraries(foo Microsoft::DirectXMesh Microsoft::DirectXMesh::Utilities)
```

If using ``CMakePresets.json`` set the environment variable ``VCPKG_ROOT`` and add:

```
"cacheVariables": {
  "CMAKE_TOOLCHAIN_FILE": {
    "value": "$env{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake",
    "type": "FILEPATH"
  }
},
```

If not using **vcpkg**, you have to provide a per-configuration path to the individual installed package in the ``directxmesh_DIR`` variable. Otherwise the ``find_package`` will fail.

With Visual Studio 2022 Update 6 or later, VCPKG is available via **Microsoft.VisualStudio.Component.Vcpkg**. Use of 'manifest-mode' is recommended.
