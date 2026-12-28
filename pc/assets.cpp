// Finds the original game's files, and copies them in the first time.

#include "assets.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>

namespace files = std::filesystem;

static const char MODULE_NAME[] = "bio3d.mod";
static const char *const other_names[] = {"bio3d.idx", "bio1.dat", "bio2.dat", "bio3.dat",
                                          "bio4.dat",  "bio5.dat", "bio6.dat", "bio7.dat"};

// The one version of the game that this program knows, by its size and checksum.
const size_t MODULE_SIZE = 1238336;
const unsigned long long MODULE_CHECKSUM = 0x87b3db081780d0a9ull;

static bool IsFile(const files::path &path) {
  std::error_code problem;
  return files::is_regular_file(path, problem) && files::file_size(path, problem) > 0;
}

static bool IsRightModule(const files::path &path) {
  std::ifstream file(path, std::ios::binary);
  std::vector<char> data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  unsigned long long checksum = 0xcbf29ce484222325ull;
  for (char part : data) {
    checksum = (checksum ^ (unsigned char)part) * 0x100000001b3ull;
  }
  return data.size() == MODULE_SIZE && checksum == MODULE_CHECKSUM;
}

bool Assets_AreHere(const std::string &folder) {
  for (const char *name : other_names) {
    if (!IsFile(files::path(folder) / name)) {
      return false;
    }
  }
  return IsRightModule(files::path(folder) / MODULE_NAME);
}

bool Assets_Import(const std::string &from, const std::string &folder, std::string *message) {
  std::error_code problem;
  files::path module = from;
  if (files::is_directory(module, problem)) {
    module /= MODULE_NAME;
  } else if (module.filename() != MODULE_NAME && !IsRightModule(module)) {
    module = module.parent_path() / MODULE_NAME;
  }
  if (!IsFile(module)) {
    *message = "There's no bio3d.mod there.";
    return false;
  }
  if (!IsRightModule(module)) {
    *message = "This bio3d.mod is damaged, or a different version of the game.";
    return false;
  }

  std::string missing;
  for (const char *name : other_names) {
    if (!IsFile(module.parent_path() / name)) {
      missing += (missing.empty() ? "" : ", ") + std::string(name);
    }
  }
  if (!missing.empty()) {
    *message = "These files have to be in the same folder as bio3d.mod: " + missing;
    return false;
  }

  files::create_directories(folder, problem);
  files::path target = folder;
  bool is_same_folder = files::equivalent(module.parent_path(), target, problem);
  for (const char *name : other_names) {
    if (!is_same_folder && !files::copy_file(module.parent_path() / name, target / name,
                                             files::copy_options::overwrite_existing, problem)) {
      *message = "Couldn't copy " + std::string(name) + ": " + problem.message();
      return false;
    }
  }
  // The module goes last, so a copy that was cut short is noticed the next time.
  if (!is_same_folder &&
      !files::copy_file(module, target / MODULE_NAME, files::copy_options::overwrite_existing, problem)) {
    *message = "Couldn't copy bio3d.mod: " + problem.message();
    return false;
  }
  return true;
}
