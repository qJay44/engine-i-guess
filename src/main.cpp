#include "app.hpp"

int main(int argc, char* argv[]) {
  LOG_INFO("Main start");
  LOG_DEBUGf("Argument count: [%d]", argc);

  RendererBackend backend;

  // TODO: Theres probably a better way to do this
  if (argc > 1) {
    if (strcmp(argv[1], "--vulkan") == 0) {
      LOG_INFO("Using OpenGL backend");
      backend = RendererBackend_Vulkan;
    } else if (strcmp(argv[1], "--opengl") == 0) {
      LOG_INFO("Using OpenGL backend");
      backend = RendererBackend_OpenGL;
    } else {
      LOG_WARNING("No backend argument, using OpenGL as backend");
      backend = RendererBackend_OpenGL;
    }
  } else {
    LOG_WARNING("No backend argument, using OpenGL as backend");
    backend = RendererBackend_OpenGL;
  }

  LOG_DEBUG("All arguments");
  for (int i = 0; i < argc; i++)
    LOG_DEBUGf("\t[%d]: [%s]", i, argv[i]);

  App app(1600, 900, backend);
  app.render();
  app.destroy();

  LOG_INFO("Main exit");

  return EXIT_SUCCESS;
}

