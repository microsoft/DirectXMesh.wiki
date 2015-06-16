The DirectXMesh library does not include file I/O operations for reading or writing geometry, and is focused on processing memory buffers of indices and vertices. The primary reason for this design decision is that there are numerous geometry formats all of which have various pros and cons, and it is extremely difficult to write a policy-neutral, generally useful mesh library that presumes specific formats are in use.

There are a number of geometry container formats that are in common use with Direct3D:

# Autodesk FBX
# CMO
# Collada DAE
# SDKMesh
# VBO
# Wavefront OBJ
# X File