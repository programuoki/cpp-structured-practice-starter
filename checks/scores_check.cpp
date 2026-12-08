// scores_check.cpp - the check scores_survive_broken_files (from M5).
//
// Calls your load_scores and save_scores (src/scores.h) without a window:
//   1. no scores file yet (the first game ever): load_scores returns true;
//   2. those scores are saved and loaded again: both return true;
//   3. each file of checks/broken-scores/: load_scores must not crash, and
//      when it returns false it must say why in error.
//
//   bool load_scores(const std::string &path, Scores &scores, std::string &error);
//   bool save_scores(const std::string &path, const Scores &scores, std::string &error);
//
// Usage: scores_check <checks/broken-scores> <a work folder>
#include "scores.h"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

void failed(const std::string &what, const std::string &problem, const std::string &fix) {
    std::cout << "FAILED: " << what << "\n"
              << "Problem: " << problem << "\n"
              << "How to fix: " << fix << "\n";
}

} // namespace

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cerr << "usage: scores_check <broken-scores folder> <work folder>\n";
        return 2;
    }
    const fs::path cases = argv[1];
    const fs::path work = argv[2];
    fs::remove_all(work);
    fs::create_directories(work);
    const std::string path = (work / "scores.txt").string();
    bool ok = true;

    Scores scores;
    std::string error;
    std::cout << "load_scores(no file yet): " << std::flush;
    if (!load_scores(path, scores, error)) {
        std::cout << "false\n";
        failed("load_scores refuses to start without a scores file",
               "the very first game has no scores file yet, and that is not an error: the table "
               "is just empty. (It said: " +
                   error + ")",
               "when the file can't be opened, leave scores empty and return true. Return false "
               "only when the file exists but is broken.");
        ok = false;
    } else {
        std::cout << "true\n";
    }

    error.clear();
    std::cout << "save_scores, then load_scores again: " << std::flush;
    if (!save_scores(path, scores, error)) {
        std::cout << "save failed\n";
        failed("save_scores can't write " + path, "it returned false: " + error,
               "open the file with std::ofstream, check is_open(), write each score on its own "
               "line, then check the stream after writing.");
        ok = false;
    } else {
        Scores again;
        error.clear();
        if (!load_scores(path, again, error)) {
            std::cout << "load failed\n";
            failed("load_scores refuses the file save_scores wrote", "it returned false: " + error,
                   "read exactly the format save_scores writes. Save an empty table, open "
                   "scores.txt and look at it.");
            ok = false;
        } else {
            std::cout << "true\n";
        }
    }

    std::vector<fs::path> files;
    for (const auto &entry : fs::directory_iterator(cases)) {
        files.push_back(entry.path());
    }
    std::sort(files.begin(), files.end());
    for (const auto &file : files) {
        const std::string name = "checks/" + file.generic_string();
        Scores broken;
        error.clear();
        std::cout << "load_scores(" << name << "): " << std::flush;
        const bool loaded = load_scores(file.generic_string(), broken, error);
        if (!loaded && error.empty()) {
            std::cout << "false, error is empty\n";
            failed("load_scores refused " + name + " without a message",
                   "it returned false but left error empty: the player wouldn't know why the "
                   "table is gone.",
                   "before every return false, set error, e.g. error = path + \": line 2 is not "
                   "a number\";");
            ok = false;
            continue;
        }
        std::cout << (loaded ? "loaded" : "refused: " + error) << "\n";
    }
    if (!ok) {
        return 1;
    }
    std::cout << "ok: the scores file is optional, survives a restart and a broken file\n";
    return 0;
}
