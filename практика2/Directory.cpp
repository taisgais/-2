#include "Directory.h"
#include "File.h"
#include "ArchiveManager.h"
#include "FileSystemException.h"
#include <iostream>
#include <algorithm>
#include <fstream>

// Расчет размера всех вложенных файлов (Рекурсия)
size_t Directory::calculateSize() const {
    size_t total = 0;
    for (const auto& child : children) {
        total += child->calculateSize();
    }
    return total;
}

// Добавление ресурса (unique_ptr + std::move)
void Directory::addResource(std::unique_ptr<Resource> res) {
    if (res) {
        children.push_back(std::move(res));
    }
}

// Визуализация дерева (Псевдографика)
void Directory::displayTree(int depth) const {
    for (int i = 0; i < depth; ++i) std::cout << "  ";
    std::cout << "|-- [DIR] " << getName() << " (Access: " << (int)getAccessLevel() << ")" << std::endl;

    for (const auto& child : children) {
        Directory* subDir = dynamic_cast<Directory*>(child.get());
        if (subDir) {
            subDir->displayTree(depth + 1);
        }
        else {
            for (int i = 0; i < depth + 1; ++i) std::cout << "  ";
            std::cout << "|-- [FILE] " << child->getName() << " (" << child->calculateSize() << " bytes)" << std::endl;
        }
    }
}

// Удаление ресурса
void Directory::removeResource(const std::string& targetName) {
    auto it = std::remove_if(children.begin(), children.end(), [&](const std::unique_ptr<Resource>& res) {
        return res->getName() == targetName;
        });

    if (it != children.end()) {
        children.erase(it, children.end());
    }
    else {
        throw FileSystemException("Ресурс с именем '" + targetName + "' не найден.");
    }
}

// Глобальный аудит
ArchiveStats Directory::getGlobalStats() const {
    return ArchiveManager::performAudit(*this);
}

// --- РЕАЛИЗАЦИЯ ЭКСПОРТА В CSV (исправляет LNK2019) ---
void Directory::exportToCSV(const std::string& filename) const {
    std::ofstream csvFile(filename);
    if (!csvFile.is_open()) {
        throw FileSystemException("Не удалось создать CSV файл: " + filename);
    }

    // Заголовок CSV
    csvFile << "Type,Path,Name,Extension,Size\n";

    // Запускаем рекурсивный обход
    flattenToCSV(*this, csvFile, "");

    csvFile.close();
    ArchiveManager::logOperation("Выполнен экспорт в CSV: " + filename);
}

// Вспомогательный метод для рекурсивного обхода при экспорте
void Directory::flattenToCSV(const Directory& dir, std::ofstream& ofs, std::string path) const {
    std::string currentPath = path + dir.getName() + "/";

    for (const auto& child : dir.children) {
        Directory* subDir = dynamic_cast<Directory*>(child.get());
        File* file = dynamic_cast<File*>(child.get());

        if (subDir) {
            ofs << "DIR," << currentPath << "," << subDir->getName() << ",-," << subDir->calculateSize() << "\n";
            flattenToCSV(*subDir, ofs, currentPath); // Рекурсия
        }
        else if (file) {
            ofs << "FILE," << currentPath << "," << file->getName() << "," << file->getExtension() << "," << file->calculateSize() << "\n";
        }
    }
}