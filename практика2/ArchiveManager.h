#ifndef ARCHIVEMANAGER_H
#define ARCHIVEMANAGER_H

#pragma once
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <cstdint>
#include "Resource.h"

// Оставляем структуру ТОЛЬКО ЗДЕСЬ
struct ArchiveStats {
    size_t fileCount = 0;
    size_t dirCount = 0;
    size_t totalSize = 0;
    double avgSize = 0.0;
};

class Directory; // Предварительное объявление

class ArchiveManager {
private:
    // Константа "Магическое число" для проверки целостности бинарного файла
    static const uint32_t MAGIC_NUMBER = 0xABCDEF12;

    // Вспомогательные приватные методы
    static void collectStats(const Directory& dir, ArchiveStats& stats);
    static void writeResource(std::ofstream& ofs, const Resource* res);
    static std::unique_ptr<Resource> readResource(std::ifstream& ifs);

public:
    // 1. Бинарная сериализация
    static void saveToBinary(const Directory& root, const std::string& filename);

    // 2. Загрузка из бинарного файла
    static std::unique_ptr<Directory> loadFromBinary(const std::string& filename);

    // 3. Глобальный аудит (ОСТАВЛЕН ОДИН РАЗ)
    static ArchiveStats performAudit(const Directory& root);

    // 4. Журналирование (ОСТАВЛЕН ОДИН РАЗ)
    static void logOperation(const std::string& message);

    // 5. Экспорт в CSV
    static void exportToCSV(const Directory& root, const std::string& filename);

    // Вспомогательный метод для CSV
    static void flattenToCSV(const Directory& dir, std::ofstream& ofs, const std::string& path);
};

#endif // ARCHIVEMANAGER_H