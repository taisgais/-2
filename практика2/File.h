
#include "Resource.h"

class File : public Resource {
private:
    std::string extension;
    size_t size;

public:
    File(std::string name, std::string ext, size_t sz, AccessLevel level)
        : Resource(name, level), extension(ext), size(sz) {
    }

    size_t calculateSize() const override { return size; }
    std::string getExtension() const { return extension; }
};