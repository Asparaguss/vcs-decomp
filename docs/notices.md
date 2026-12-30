# Credits and notices

## Lua

The embedded scripting system follows [Lua 5.0](https://www.lua.org/source/5.0/). The [API](../src/script_api/api.hpp), [auxiliary library](../src/script_auxiliary/auxiliary.hpp) and [table](../src/script_nodes/nodes.hpp) headers carry the project’s Lua attribution. The following [MIT notice](https://www.lua.org/license.html) applies to Lua.

```text
Copyright (C) 1994-2004 Tecgraf, PUC-Rio

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to
deal in the Software without restriction, including without limitation the
rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
sell copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
IN THE SOFTWARE.
```

## Research and tools

The project’s distinction between executable coverage and distinct matched functions draws on the [Ridge Racer PSP matching standard](https://github.com/jeff-strutb/ridgeracerpsp/blob/main/docs/STANDARD.md) and its [denominator methodology](https://github.com/jeff-strutb/ridgeracerpsp/blob/main/docs/DENOMINATOR.md). This project uses its own target layout and measurements.

The checkpoint verification environment uses [objdiff](https://github.com/encounter/objdiff), [Zig](https://ziglang.org/) and [PPSSPP](https://github.com/hrydgard/ppsspp), alongside SN Systems PSP tools. The [pinned PPSSPPHeadless runtime](../verification/ppsspp/) is included with its [source archive](../verification/ppsspp/source.tar.gz), [upstream revisions](../verification/ppsspp/sources.json), [build script](../verification/ppsspp/build.sh) and [license and notices](../verification/ppsspp/LICENSE.TXT). The other tools are supplied separately.

This repository contains independent reconstruction work. The Lua notice applies only to Lua. PPSSPP and its dependencies retain their upstream licenses. No project-wide license has been selected.
