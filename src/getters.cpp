#include "template.hpp"

const std::string Template::get_language() const noexcept {
    return language;
}

const std::vector<std::filesystem::path> &Template::get_folders() const noexcept {
    return folders;
}

const std::vector<std::filesystem::path> &Template::get_files() const noexcept {
    return files;
}