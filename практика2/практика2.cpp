#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <fstream>


#include "Resource.h"
#include "File.h"
#include "Directory.h"
#include "FileSystemException.h"
#include "ArchiveManager.h"

void showMenu() {
    std::cout << "\n--- СИСТЕМА ВИРТУАЛЬНОГО АРХИВА ---\n"
        << "1. Создать папку\n"
        << "2. Создать файл\n"
        << "3. Визуализация (Дерево)\n"
        << "4. Удалить ресурс (Рекурсивно)\n"
        << "5. Глобальный аудит (Статистика)\n"
        << "6. Поиск по маске (Regex)\n"
        << "7. Сортировка (Имя/Размер/Дата)\n"
        << "8. Сохранить в archive.dat (Бинарно)\n"
        << "9. Загрузить из archive.dat\n"
        << "10. Экспорт в CSV\n"
        << "0. Выход\n"
        << "Выберите действие: ";
}

int main() {
    setlocale(LC_ALL, "Russian");

    AccessLevel currentUserLevel = AccessLevel::ADMIN;

  
    auto root = std::make_unique<Directory>("root", AccessLevel::ADMIN);

    int choice;
    bool running = true;

    while (running) {
        showMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        try {
            switch (choice) {
            case 1: { // Создание папки
                std::string name;
                int levelInt;
                std::cout << "Введите имя папки: ";
                std::cin >> name;
                std::cout << "Уровень доступа (0-Guest, 1-User, 2-Admin): ";
                std::cin >> levelInt;

                auto newDir = std::make_unique<Directory>(name, static_cast<AccessLevel>(levelInt));
                root->addResource(std::move(newDir));
                std::cout << "[Успех] Папка создана.\n";
                break;
            }
            case 2: { // Создание файла
                std::string name, ext;
                size_t size;
                std::cout << "Имя файла: "; std::cin >> name;
                std::cout << "Расширение: "; std::cin >> ext;
                std::cout << "Размер (байт): "; std::cin >> size;

                auto newFile = std::make_unique<File>(name, ext, size, AccessLevel::USER);
                root->addResource(std::move(newFile));
                std::cout << "[Успех] Файл добавлен.\n";
                break;
            }
            case 3: { // Визуализация "Дерево"
                std::cout << "\nСтруктура архива:\n";
                root->displayTree(0); // Рекурсивная функция с отступами
                break;
            }
            case 4: { // Удаление с проверкой прав
                std::string target;
                std::cout << "Введите имя для удаления: ";
                std::cin >> target;

                if (currentUserLevel != AccessLevel::ADMIN) {
                    throw FileSystemException("Отказ в доступе: Недостаточно прав для удаления.");
                }

                root->removeResource(target);
                std::cout << "[Успех] Ресурс удален.\n";
                break;
            }
            case 5: { // Глобальный аудит
                auto stats = root->getGlobalStats();
                std::cout << "--- Статистика ---\n"
                    << "Файлов: " << stats.fileCount << "\n"
                    << "Папок: " << stats.dirCount << "\n"
                    << "Общий объем: " << root->calculateSize() << " байт\n"
                    << "Средний размер файла: " << stats.avgSize << " байт\n";
                break;
            }
            case 8: { // Бинарная сериализация
                ArchiveManager::saveToBinary(*root, "archive.dat");
                std::cout << "[Успех] Данные сохранены в бинарный файл.\n";
                break;
            }
            case 9: { // Загрузка и проверка целостности
                root = ArchiveManager::loadFromBinary("archive.dat");
                std::cout << "[Успех] Архив загружен. Целостность проверена (Magic Number OK).\n";
                break;
            }
            case 10: { // Экспорт в CSV
                root->exportToCSV("report.csv");
                std::cout << "[Успех] Данные выгружены в report.csv\n";
                break;
            }
            case 0:
                running = false;
                break;
            default:
                std::cout << "Неверный пункт меню.\n";
            }
        }
        catch (const FileSystemException& e) {
            std::cerr << "\n[ОШИБКА СИСТЕМЫ]: " << e.what() << std::endl;
            // Логирование ошибки в history.log
            ArchiveManager::logOperation("Error: " + std::string(e.what()));
        }
        catch (const std::exception& e) {
            std::cerr << "\n[КРИТИЧЕСКАЯ ОШИБКА]: " << e.what() << std::endl;
        }
    }

    return 0;
}