The DirectXMesh library includes various geometry processing functions. This is intended primarily for tool usage.

# Headers
The majority of the header files here are intended for internal implementation of the library only (DirectXMeshP.h and scoped.h). Only **DirectXMesh.h** (and **DirectXMesh.inl**) is meant as a 'public' header for the library.

# Namespace
All the functions in the library are in the **DirectX** C++ namespace.

# Adding to a VS solution
In your application's solution, right-click on the Solution and use "Add \ Existing Project..." to add the appropriate .vcxproj file to your solution.

* _DirectXMesh_Desktop_2015_ is for Windows desktop applications building with VS 2015. 
* _DirectXMesh_Desktop_2013_ is for Windows desktop applications building with VS 2013 Express for Desktop, VS 2013 Community, VS 2013 Professional or higher. 
* _DirectXMesh_Desktop_2012_ is for Windows desktop applications building with VS 2012 Express for Desktop, VS 2012 Professional or higher 
* _DirectXMesh_Desktop_2010_ is for Windows desktop applications building with VS 2010 using the Windows 8.1 SDK 
* _DirectXMesh_Windows10_ is for universal Windows apps building with VS 2015 targeting Windows  10
* _DirectXMesh_Windows81_ is for Windows Store apps building with VS 2013 targeting Windows 8.1 
* _DirectXMesh_Windows8_ is for Windows Store apps building with VS 2012 targeting Windows 8 
* _DirectXMesh_WindowsPhone81_ is for Windows phone 8.1 apps building with VS 2013 Update 2 or later. 
* _DirectXMesh_XboxOneXDK_ is for Xbox One exclusive applications building with VS 2012 using the Xbox One XDK 
* _DirectXMesh_XboxOneADK_ is for Xbox One hub apps building with VS 2012 using the Xbox One ADK

In your application's project, right-click on the Project and use "References...", then "Add New Reference...", and then check the DirectXMesh project name and click OK. For a Windows Store app, Windows phone, or Xbox One solution, you need to set Reference Assembly Output to false since DirectXMesh is a static C++ library and not a WinRT component.

In your application's project settings, on the "C++ / General" page set Configuration to "All Configurations", set Platform to "All Platforms", and then add the relative path to `DirectXMesh;`--assuming you have the DirectXMesh folder in the same directory as your sln file, it should be `$(SolutionDir$)\DirectXMesh;`--to the Additional Include Directories properties. Click Apply.

When using VS 2010 with the [Windows 8.1 SDK](http://go.microsoft.com/fwlink/?LinkID=323507), you'll need to apply the [correct .props files](http://blogs.msdn.com/b/vcblog/archive/2012/11/23/using-the-windows-8-sdk-with-visual-studio-2010-configuring-multiple-projects.aspx) to your projects as well as use the correct DirectXMesh project.  

See the [Visual C++ Team Blog](http://blogs.msdn.com/b/vcblog/archive/2010/05/03/flexible-project-to-project-references.aspx)