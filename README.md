# MCWJson

> **Attribution:** MCWJson is a fork of an xComp originally created by **David McKeone** ([@dmckeone](https://github.com/dmckeone)). The architecture, structure, and foundational design of this component derive directly from his work. The original repository is no longer available, but his contribution is the basis upon which this project was built.

MCWJson is an **Omnis Studio external component (xComp)** that wraps the [jsoncpp](https://github.com/open-source-parsers/jsoncpp) library, providing full JSON parsing, manipulation, and serialisation capabilities directly within Omnis Studio.


## Features

- Parse JSON strings into structured **Value** objects
- Inspect and navigate JSON trees (objects, arrays, primitives)
- Read and write individual values by key or index
- Serialise Value objects back to formatted JSON strings
- Convert between Omnis **List**, **Row**, and JSON structures
- Type-checking methods for all JSON value types (null, bool, int, real, string, array, object, date/time)
- Error reporting on parse and write operations
- Support for ISO 8601 date, time, and datetime values


## Requirements

- **Omnis Studio** (and the Omnis xComp SDK for the target version)
- **Visual Studio 2022** (C++17) on Windows, or a C++17 compiler (GCC 11+ or Clang) on Linux
- **[jsoncpp](https://github.com/open-source-parsers/jsoncpp) 1.9.5 or later**: external dependency, see below
- **[Boost](https://www.boost.org)** (header-only parts: `smart_ptr` and `lexical_cast`)


## Dependencies

Since version **1.96**, MCWJson no longer embeds its own copy of jsoncpp (an old 0.5 release). It uses the jsoncpp library installed on the build machine, which brings 64-bit integer support and reports errors that are returned to Omnis through `$getError` / `$getErrorMessage`.

The JSON text written by `JsonWriter.$write` is unchanged: MCWJson keeps its own compact writer, so numbers such as `9.36` are written with the shortest exact representation and UTF-8 text is not escaped.

### Windows (vcpkg)

The Visual Studio project uses the [vcpkg](https://vcpkg.io) MSBuild integration with static linking (`VcpkgUseStatic`), so the DLL has no extra runtime dependencies:

```
vcpkg install jsoncpp:x64-windows-static boost-smart-ptr:x64-windows-static boost-lexical-cast:x64-windows-static
vcpkg integrate install
```

`jsoncpp.lib` is then linked automatically and the headers are found as `<json/json.h>`.

### Linux

Install jsoncpp 1.9.5 or later (for example with vcpkg, triplet `x64-linux`, or the distribution package `jsoncpp-devel` / `libjsoncpp-dev`) and link it in CMake. With vcpkg:

```cmake
find_package(jsoncpp CONFIG REQUIRED)
target_link_libraries(MCWJson PRIVATE JsonCpp::JsonCpp)
```

Linking jsoncpp statically avoids having to ship `libjsoncpp.so` together with the xComp.


## Acknowledgements

- [jsoncpp](https://github.com/open-source-parsers/jsoncpp) — JSON parser/writer for C++
- [Omnis Studio](https://www.omnis.net) — RAD platform
- [David McKeone](https://github.com/dmckeone) — Original xComp author; MCWJson is a direct fork of his work (original repository no longer available)
