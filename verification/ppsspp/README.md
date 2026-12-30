# PPSSPPHeadless

The Linux x86-64 executable is the unmodified headless build used for the checkpoint. Its SHA-256 is `607c909e19130801fa42ba3445ea3c7b16cd553ddf33f10749809ed4081a6711`. The binary retains upstream build paths. The runtime archive contains 164 PPSSPP files checked against [upstream revision 29f0a23](https://github.com/hrydgard/ppsspp/tree/29f0a23d470b160606fe0c25f0f663baa3b8d226).

PPSSPP is distributed under the GNU GPL. See [LICENSE.TXT](LICENSE.TXT) and the component notices in [source.tar.gz](source.tar.gz). The archive includes the headless source, build files and dependency sources from the [pinned revisions](sources.json). Unused platform packages, prebuilt libraries and unrelated media are omitted.

For an optional source build, copy this folder to a separate Linux directory. Install the C++ toolchain, OpenGL and zlib development headers, Python 3, CMake and Ninja. CMake 3.31.6 and Ninja 1.13.2 were used. Run `bash build.sh` there. Output goes to `build/PPSSPPHeadless`. Build paths and host tools can change the binary hash. Verification always requires the supplied binary's exact digest.