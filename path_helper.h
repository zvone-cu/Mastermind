#ifndef PATH_HELPER_H
#define PATH_HELPER_H

#include <QString>
#include <QDir>
#include <QFileInfo>
#include <cstdlib>

inline QString getResultsFilePath() {
    const char* appImageEnv = std::getenv("APPIMAGE");
    if (appImageEnv != nullptr) {
        QFileInfo appImageInfo(appImageEnv);
        return appImageInfo.dir().filePath("mastermind_results.csv");
    }
    // Fallback for development or non-appimage execution
    return "mastermind_results.csv";
}

inline QString getPlayersTotalResultsFilePath() {
    const char* appImageEnv = std::getenv("APPIMAGE");
    if (appImageEnv != nullptr) {
        QFileInfo appImageInfo(appImageEnv);
        return appImageInfo.dir().filePath("players_total_results.csv");
    }
    // Fallback for development or non-appimage execution
    return "players_total_results.csv";
}

#endif // PATH_HELPER_H
