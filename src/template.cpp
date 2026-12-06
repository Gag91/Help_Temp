#include "template.hpp"
#include "utils.hpp"

#include <fstream>
#include <iostream>

void Template::create_files() const {
    for (const auto &f : files) {
        if (std::filesystem::exists(f))
            continue;

        std::fstream file(f, std::ios::out);
        if (!file) {
            print_error("Error creating file: " + f.string());
        }
        file.close();
    }
}

void Template::create_folders() const {
    for (const auto &f : folders) {
        if (std::filesystem::exists(f))
            continue;

        if (!std::filesystem::create_directories(f)) {
            print_error("Error creating folder: " + f.string());
        }
    }
}

void Template::create_template() const {
    create_folders();
    create_files();
}

void Template::fill_file(std::filesystem::path &f, const std::string &content) const {
    std::fstream file(f, std::ios::out);
    if (!file) {
        print_error("Error opening file: " + f.string());
        return;
    }

    file << content;
    file.close();
}