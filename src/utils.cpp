#include "utils.hpp"

namespace utils {

std::string readFile(const fspath& path) {
  std::ifstream ifs(path);
  if (!ifs.is_open()) {
    LOG_ERRORf("Can't open [%s]", path.string().c_str());
  }

  std::ostringstream oss;
  oss << ifs.rdbuf();
  std::string entireFile = oss.str();

  return entireFile;
}

void writeFile(const fspath& path, const char* data, size_t dataSize) {
  std::ofstream ofs(path);
  if (!ofs.is_open()) {
    LOG_ERRORf("Can't open [%s]", path.string().c_str());
  }

  ofs.write(data, dataSize);
}

} // namespace utils

