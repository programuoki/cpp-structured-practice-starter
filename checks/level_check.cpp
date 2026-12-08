// level_check.cpp - the check levels_reject_broken_files (from M4).
//
// Calls your load_level (src/level.h) the way the game does, without a
// window: first with a file that doesn't exist, then with each file of
// checks/broken-levels/. load_level must never crash; when it returns false
// it must say why in error. A missing or empty file must be refused.
//
//   bool load_level(const std::string &path, Level &level, std::string &error);
//
// Usage: level_check <checks/broken-levels> <a work folder>
#include "level.h"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

// Loads one file; prints what happened. Returns false when the check fails.
bool try_level(const fs::path &path, const std::string &what, bool must_refuse) {
    Level level;
    std::string error;
    std::cout << "load_level(" << what << "): " << std::flush;
    const bool loaded = load_level(path.generic_string(), level, error);
    if (loaded && must_refuse) {
        std::cout << "loaded\n"
                  << "FAILED: load_level accepted " << what << "\n"
                  << "Problem: it returned true, so the game would start with an empty level.\n"
                  << "How to fix: return false when the file can't be opened (is_open()) or has "
                     "no rows, and put the reason into error.\n";
        return false;
    }
    if (!loaded && error.empty()) {
        std::cout << "refused, error is empty\n"
                  << "FAILED: load_level refused " << what << " without a message\n"
                  << "Problem: it returned false but left error empty: the player wouldn't know "
                     "what is wrong.\n"
                  << "How to fix: before every return false, set error, e.g. "
                     "error = path + \": line 3 is longer than the first line\";\n";
        return false;
    }
    std::cout << (loaded ? "loaded" : "refused: " + error) << "\n";
    return true;
}

} // namespace

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cerr << "usage: level_check <broken-levels folder> <work folder>\n";
        return 2;
    }
    const fs::path cases = argv[1];
    const fs::path work = argv[2];
    fs::remove_all(work);
    fs::create_directories(work);

    bool ok = try_level(work / "no-such-level.txt", "a file that doesn't exist", true);

    std::vector<fs::path> files;
    for (const auto &entry : fs::directory_iterator(cases)) {
        files.push_back(entry.path());
    }
    std::sort(files.begin(), files.end());
    for (const auto &file : files) {
        const std::string name = file.filename().string();
        ok = try_level(file, "checks/" + file.generic_string(), name == "empty.txt") && ok;
    }
    if (!ok) {
        return 1;
    }
    std::cout << "ok: load_level survives every broken file and explains each refusal\n";
    return 0;
}
