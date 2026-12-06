SHA-1 implementation  as part of the EE 298K requirements
====================

Requirements: CMake 3.13 or newer, a C++ compiler, Make, and Git.

Build
-----

From the project directory, fetch the pinned GoogleTest dependency once:

    sh ./download-ext

Configure and build the Release binaries:

    sh ./build.sh

Run
---

The build outputs are in `build-release`. Run either executable from that
directory:

    cd build-release
    ./ut
    ./sha1 ../DummyFile.txt

`ut` runs the unit tests. `sha1` prints the SHA-1 digest of the supplied file.

References
----------

- http://en.wikipedia.org/wiki/SHA-1
- http://tools.ietf.org/html/rfc3174
