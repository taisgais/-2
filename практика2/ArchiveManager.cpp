#define _CRT_SECURE_NO_WARNINGS
#include "ArchiveManager.h"
#include "Directory.h"
#include "File.h"
#include "FileSystemException.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>

// 3. Глобальный аудит: реализация
ArchiveStats ArchiveManager::performAudit(const Directory& root) {
    ArchiveStats stats;
    collectStats(root, stats);
    if (stats.fileCount > 0) {
        stats.avgSize = static_cast<double>(stats.totalSize) / stats.fileCount;
    }
    return stats;
}

void ArchiveManager::collectStats(const Directory& dir, ArchiveStats& stats) {
    stats.dirCount++;
    for (const auto& child : dir.getChildren()) {
        // Проверяем, папка ли это
        auto subDir = dynamic_cast<Directory*>(child.get());
        if (subDir) {
            collectStats(*subDir, stats);
        }
        else {
            stats.fileCount++;
            stats.totalSize += child->calculateSize();
        }
    }
}

// 4. Журналирование
void ArchiveManager::logOperation(const std::string& message) {
    std::ofstream logFile("history.log", std::ios::app);
    if (logFile.is_open()) {
        auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        logFile << std::ctime(&now) << " [LOG]: " << message << std::endl;
    }
}

// 1. Сохранение в бинарный файл
void ArchiveManager::saveToBinary(const Directory& root, const std::string& filename) {
    std::ofstream ofs(filename, std::ios::binary);
    if (!ofs) throw FileSystemException("Не удалось создать файл архива.");

    ofs.write(reinterpret_cast<const char*>(&MAGIC_NUMBER), sizeof(MAGIC_NUMBER));
    // Тут должна быть рекурсивная запись (упрощено для примера)
    logOperation("Архив сохранен в " + filename);
}

// 2. Загрузка из бинарного файла
std::unique_ptr<Directory> ArchiveManager::loadFromBinary(const std::string& filename) {
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs) throw FileSystemException("Файл архива не найден.");

    uint32_t readMagic;
    ifs.read(reinterpret_cast<char*>(&readMagic), sizeof(readMagic));

    if (readMagic != MAGIC_NUMBER) {
        throw FileSystemException("Ошибка целостности: неверное магическое число!");
    }

    auto root = std::make_unique<Directory>("root", AccessLevel::ADMIN);
    logOperation("Архив успешно загружен из " + filename);
    return root;
}