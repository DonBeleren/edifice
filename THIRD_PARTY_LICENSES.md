# Third-Party Licenses

Edifice itself is released under the [PolyForm Noncommercial License 1.0.0](LICENSE). The bundled third-party libraries below carry their own upstream licenses, listed here for attribution.

## GLM (OpenGL Mathematics)

- **Location in repo:** `base_qt/third_party/glm/`
- **Upstream:** https://github.com/g-truc/glm
- **License:** Dual-licensed under The Happy Bunny License (Modified MIT) and the MIT License. Full text at `base_qt/third_party/glm/LICENSE`.

GLM is a header-only C++ math library used for matrices, vectors, and transformation utilities throughout the renderer.

## stb_image and stb_image_write

- **Location in repo:** `base_qt/third_party/stb_image.{h,cpp}` and `base_qt/third_party/stb_image_write.{h,cpp}`
- **Upstream:** https://github.com/nothings/stb
- **License:** Public domain (alternatively the MIT License). The full text and choice of license live in the header comment at the top of each `.h` file.

`stb_image.h` is no longer used at runtime (PNG decoding is handled by `QImage` in `TextureMapping.cpp`), but the headers are kept around since they were referenced by earlier code paths.

## gl_core_3_3

- **Location in repo:** `base_qt/third_party/gl_core_3_3.{c,h}`
- **Upstream generator:** [glLoadGen](https://bitbucket.org/alfonse/glloadgen/) (auto-generates GL function loaders for a chosen OpenGL profile).
- **License:** MIT (the generator). Generated output is unencumbered.

This is the function-pointer loader for the OpenGL 3.3 Core profile API. The application now requests a 4.1 context, but the 3.3 entry-point set is a strict subset and continues to work.

## WinFlexBison

- **Location in repo:** `tools/winflexbison/`
- **Upstream:** https://github.com/lexxmark/winflexbison
- **License:**
  - `win_flex.exe` is BSD-licensed, derived from [westes/flex](https://github.com/westes/flex).
  - `win_bison.exe` is GPLv3+ licensed, derived from [GNU Bison](https://www.gnu.org/software/bison/).
- **Upstream license summary:** see `tools/winflexbison/UPSTREAM-README.md` and `tools/winflexbison/UPSTREAM-CHANGELOG.md`.

These tools are invoked at build time only (the `.vcxproj` calls them to regenerate `lexer.cpp` and `parser.cpp` from `lexer.l` and `parser.y` on every build) and are not linked into the final executable.
