# RmlUi SDL3 + SDL_gpu backend

This directory contains the SDL3 + SDL_gpu backend copied from
[RmlUi](https://github.com/mikke89/RmlUi) commit
`c77e89e5b3e82f9eba7586b53787645da3493916`.

The accessibility example owns the SDL callback lifecycle, window, and
command-buffer loop in `examples/accessibility/main.cpp`. It reuses this backend's `SystemInterface_SDL`,
`RenderInterface_SDL_GPU`, and SDL event translation directly. This avoids the
backend's sample-oriented polling loop while retaining its platform, input, and
RmlUi rendering implementations.

See [LICENSE.txt](LICENSE.txt) for the upstream MIT license.
