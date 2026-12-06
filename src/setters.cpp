#include "template.hpp"

void Template::set_language(const std::string &lang) {
    language = lang;
}

void Template::set_files(const std::vector<std::filesystem::path> &fs) {
    files = fs;
}

void Template::set_folders(const std::vector<std::filesystem::path> &dirs) {
    folders = dirs;
}