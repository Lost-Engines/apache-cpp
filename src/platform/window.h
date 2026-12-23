#pragma once
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <GLFW/glfw3.h>
#include "render/framebuffer.h"

namespace apache::platform {
struct cursor {
  double x{0};
  double y{0};
};
class glfw_runtime {
public:
  glfw_runtime();
  ~glfw_runtime();
  glfw_runtime(glfw_runtime const &) = delete;
  glfw_runtime &operator=(glfw_runtime const &) = delete;
};
class window {
  glfw_runtime runtime;
  std::unique_ptr<GLFWwindow, decltype(&glfwDestroyWindow)> handle;
  unsigned int texture{0};
  int logical_width{640};
  int logical_height{480};

public:
  window(unsigned int scale);
  ~window();
  window(window const &) = delete;
  window &operator=(window const &) = delete;
  GLFWwindow *get() const;
  bool poll();
  bool focused() const;
  std::optional<cursor> logical_cursor(cursor position) const;
  void title(std::string const &text);
  void present(render::framebuffer const &frame);
};
} // namespace apache::platform
