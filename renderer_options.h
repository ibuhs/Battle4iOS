// Metal renderer options Battlefield 4 needs on every host.
#pragma once

#include <cstdlib>
#include <string>

namespace bf4 {

// With asynchronous shader compilation, a draw whose vertex shader is still building is skipped
// and one whose pixel shader is still building goes through a vertex-only placeholder. On a cold
// shader cache this made outdoor scenes flash black (a skipped full-screen pass) and objects
// blink. Compiling at first use removed both, and its hitches on entering the level were shorter
// (412 ms worst against 1008 ms).
//
// Everything already in the shader store (shaders and pipelines recorded in earlier sessions, or
// shipped with the app) is rebuilt before the first draw instead, on all the compile threads, so
// recorded areas have no first-use pauses at all; the app shows the progress meanwhile.
//
// Call before the app initializes, so the driver sees it; options already in REX_METAL_OPTIONS
// are kept and come after, so they can override these.
inline void PreferSynchronousShaderCompilation() {
  std::string options =
      "--async_shader_compilation=false --metal_prebuild_stored_pipelines=true";
  if (const char* given = std::getenv("REX_METAL_OPTIONS"); given && *given) {
    options += std::string(" ") + given;
  }
  setenv("REX_METAL_OPTIONS", options.c_str(), 1);
}

}  // namespace bf4
