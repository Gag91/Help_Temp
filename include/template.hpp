#pragma once

#include <filesystem>
#include <string>
#include <vector>

class Template {
  private:
    std::string language;
    std::vector<std::filesystem::path> folders;
    std::vector<std::filesystem::path> files;

  public:
    Template(std::string lang, std::vector<std::filesystem::path> dirs, std::vector<std::filesystem::path> fs) : language(lang), folders(dirs), files(fs) {}
    ~Template() = default;

    void create_files() const;
    void create_folders() const;
    void create_template() const;

    void set_language(const std::string &lang);
    void set_files(const std::vector<std::filesystem::path> &fs);
    void set_folders(const std::vector<std::filesystem::path> &dirs);

    void fill_file(std::filesystem::path &f, const std::string &content) const;

    const std::string get_language() const noexcept;
    const std::vector<std::filesystem::path> &get_folders() const noexcept;
    const std::vector<std::filesystem::path> &get_files() const noexcept;
};