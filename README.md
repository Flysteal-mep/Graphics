[![Build](https://github.com/Flysteal-mep/Graphics/actions/workflows/main.yml/badge.svg?branch=main)](https://github.com/Flysteal-mep/Graphics/actions/workflows/main.yml)

# What is it?
A simple app for rendering shader code and recording the results.

The project is currently in **alpha** and ***prebuilt executables*** are available for Windows and Linux.

## How to use it
Visit the [Releases page](https://github.com/Flysteal-mep/Graphics/releases) and download the archive for your Operating System, sorry mac. Unzip it, make sure the `rsc` folder exists and its files are included, then run the app, enjoy :>

To build it yourself, follow the instructions below.


> [!Caution]
> This is tested to be built only on Linux (arch & ubuntu) 
## How to build
You need:
- `cmake`
- `make` or `ninja`
- `gcc` or `clang` or `x86_64-w64-mingw32`(for windows)
- `ffmpeg`

#### In the project folder:

1. Make sure `build.sh` has run permission
```bash
chmod +x ./build.sh --build
```

2. Then run it by:
```bash
./build.sh --run
```

This will build and run with the default settings.
For more info please:
```bash
./build.sh --help
```

### Project naming conventions

- Function and class names: *PascalCase*
- Variable names: *camelCase*
- Constants and macros: *UPPER_SNAKE_CASE*
- For private class members I might use: `m_`
- Instead of naming things with “test”, I'll use random words :>

I'd say good luck, but.. no luck from now on.
