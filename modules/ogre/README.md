# OGRE (Object-Oriented Graphics Rendering Engine)

This module packages [OGRE 1.12](https://github.com/OGRECave/ogre) for the Bazel Central Registry using a Bazel overlay that mirrors upstream's CMake directory layout.

## Overlay Structure

Each OGRE subsystem has its own `BUILD.bazel` under `overlay/`:

- `BUILD.bazel`: Package metadata (`MIT`), `:ogre` shorthand alias (pointing to `//OgreMain:OgreMain_library`), and top-level public aliases for all components, render systems, plugins, and header `filegroup`s.
- `OgreMain/BUILD.bazel`: Core `OgreMain` library (`OgreMain_library` + `OgreMain` `cc_shared_library`) and generated `OgreBuildSettings.h`, `OgreExports.h`, and `OgreComponents.h` headers.
- `Components/*/BUILD.bazel`: `MeshLodGenerator`, `Overlay` (with `OgreImGuiOverlay` using `@imgui` and `@freetype`), `Paging`, `Property`, `RTShaderSystem`, `Terrain`, and `Volume`.
- `RenderSystems/*/BUILD.bazel`: `GLSupport`, `GL` (using upstream's bundled static GLEW with `GLEW_NO_GLU`), and `GL3Plus`.
- `PlugIns/STBICodec/BUILD.bazel`: `Codec_STBI` image codec plugin.

## Maintenance Notes

- Generated config/export headers (`OgreBuildSettings.h`, `OgreExports.h`, `OgreComponents.h`, and per-component prerequisite/export headers) replace CMake's `configure_file` and `generate_export_header` outputs.
- `Components/Overlay/BUILD.bazel` injects a small `char_traits_patch.h` header to restore `std::char_traits<unsigned short>` / `std::char_traits<unsigned int>` specializations removed in libc++ 19+.
- Zip archive support is disabled (`OGRE_NO_ZIP_ARCHIVE = 1`).
