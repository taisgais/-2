#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>
#include <ctime>

enum class AccessLevel { GUEST, USER, ADMIN };

class Resource {
private:
    std::string name;
    AccessLevel accessLevel;
    std::time_t creationTime; // Äîáàâüòå ıòî ïîëå

public:
    Resource(std::string name, AccessLevel level);
    virtual ~Resource() = default;

    std::string getName() const { return name; }
    AccessLevel getAccessLevel() const { return accessLevel; }

    // ÄÎÁÀÂÜÒÅ İÒÈ ÎÁÚßÂËÅÍÈß:
    std::string getCreationTimeStr() const;
    void setAccessLevel(AccessLevel level, AccessLevel userContext);

    static bool isValidName(const std::string& name);
    virtual size_t calculateSize() const = 0;
};

#endif