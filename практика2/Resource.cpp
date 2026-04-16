#define _CRT_SECURE_NO_WARNINGS

#include "Resource.h"
#include "FileSystemException.h"
#include <iostream>
#include <regex>
#include <ctime>

// Конструктор базового класса
Resource::Resource(std::string name, AccessLevel level)
    : name(name), accessLevel(level) {

    // 9. Валидация имен через Regex
    if (!isValidName(name)) {
        throw FileSystemException("Критическая ошибка: Имя '" + name + "' содержит запрещенные символы (\\ / : * ? \" < > |)");
    }

    // Автоматическая установка времени создания
    this->creationTime = std::time(nullptr);
}

// Статический метод валидации (пункт 9 ТЗ)
bool Resource::isValidName(const std::string& name) {
    // Регулярное выражение исключает символы \ / : * ? " < > |
    // ^ - начало строки, [^...] - отрицание набора, + - один и более символов, $ - конец строки
    std::regex pattern(R"(^[^\\/:*?"<>|]+$)");
    return std::regex_match(name, pattern);
}

// Геттер для форматированного вывода времени
std::string Resource::getCreationTimeStr() const {
    char buf[20];
    std::tm* tm_ptr = std::localtime(&creationTime);
    std::strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M", tm_ptr);
    return std::string(buf);
}

// Метод для изменения уровня доступа (пункт 10 ТЗ - Инкапсуляция)
void Resource::setAccessLevel(AccessLevel level, AccessLevel userContext) {
    // 10. Система уровней доступа (ACL)
    if (userContext != AccessLevel::ADMIN) {
        throw FileSystemException("Отказ в доступе: Только ADMIN может изменять права ресурса.");
    }
    this->accessLevel = level;
}