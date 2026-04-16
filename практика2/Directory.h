#ifndef DIRECTORY_H
#define DIRECTORY_H

#include "Resource.h"
#include <vector>
#include <memory>
#include <string>
#include <fstream> // Обязательно добавьте этот инклуд здесь

struct ArchiveStats;

class Directory : public Resource {
private:
    std::vector<std::unique_ptr<Resource>> children;

    // ДОБАВЬТЕ ЭТУ СТРОКУ ЗДЕСЬ (Решает C2039, C2270 и C2248)
    void flattenToCSV(const Directory& dir, std::ofstream& ofs, std::string path) const;

public:
    using Resource::Resource;
    virtual ~Directory() override = default;

    void addResource(std::unique_ptr<Resource> res);
    void removeResource(const std::string& targetName);
    size_t calculateSize() const override;
    void displayTree(int depth) const;

    void exportToCSV(const std::string& filename) const;
    ArchiveStats getGlobalStats() const;

    const std::vector<std::unique_ptr<Resource>>& getChildren() const { return children; }
};

#endif