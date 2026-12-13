#include <iostream>
#include <string>
#include <clocale>
#include <windows.h>
#include "SignManager.h"
#include "TextProcessor.h"

static void initRussianConsole() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::setlocale(LC_ALL, "Russian");
}

static void printMenu() {
    std::cout << "\nМеню Вариант 17\n";
    std::cout << "1. Добавить запись SIGN на указанную позицию\n";
    std::cout << "2. Редактировать поле выбранной записи SIGN\n";
    std::cout << "3. Удалить запись SIGN с указанной позиции\n";
    std::cout << "4. Показать все записи SIGN\n";
    std::cout << "5. Отсортировать записи по знаку зодиака\n";
    std::cout << "6. Вывести людей, родившихся в заданном месяце\n";
    std::cout << "7. Обработать текст из файла (подсчет слова в каждом предложении)\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите пункт: ";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(65001);
    std::setlocale(LC_ALL, "Russian");

    SignManager manager;
    TextProcessor textProcessor;

    int choice = -1;
    while (choice != 0) {
        printMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "[Ошибка]: Введите целое число для выбора пункта меню.\n";
            choice = -1;
            continue;
        }
        std::cin.ignore(10000, '\n');

        try {
            switch (choice) {
                case 1: {
                    int pos = 0;
                    std::cout << "Введите позицию для добавления (от 0 до " << manager.getCount() << "): ";
                    std::cin >> pos;
                    if (std::cin.fail()) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        throw SignException("Позиция должна быть целым числом.");
                    }
                    std::cin.ignore(10000, '\n');

                    SIGN* newSign = new SIGN();
                    try {
                        std::cin >> *newSign;
                        manager.insertAt(newSign, pos);
                        std::cout << "Запись добавлена на позицию " << pos << ".\n";
                    } catch (...) {
                        delete newSign;
                        throw;
                    }
                    break;
                }
                case 2: {
                    int idx = 0;
                    std::cout << "Введите индекс записи для редактирования (0.." << manager.getCount() - 1 << "): ";
                    std::cin >> idx;
                    if (std::cin.fail()) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        throw SignException("Индекс должен быть целым числом.");
                    }
                    std::cin.ignore(10000, '\n');
                    manager.editAt(idx);
                    std::cout << "Запись обновлена.\n";
                    break;
                }
                case 3: {
                    int idx = 0;
                    std::cout << "Введите индекс записи для удаления (0.." << manager.getCount() - 1 << "): ";
                    std::cin >> idx;
                    if (std::cin.fail()) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        throw SignException("Индекс должен быть целым числом.");
                    }
                    std::cin.ignore(10000, '\n');
                    manager.removeAt(idx);
                    std::cout << "Запись удалена.\n";
                    break;
                }
                case 4:
                    manager.printAll();
                    break;
                case 5:
                    manager.sortByZodiac();
                    break;
                case 6: {
                    int month = 0;
                    std::cout << "Введите номер месяца (1-12): ";
                    std::cin >> month;
                    if (std::cin.fail()) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        throw SignException("Номер месяца должен быть целым числом.");
                    }
                    std::cin.ignore(10000, '\n');
                    manager.printByMonth(month);
                    break;
                }
                case 7: {
                    std::string filePath;
                    std::string targetWord;
                    std::cout << "Введите путь к текстовому файлу: ";
                    std::getline(std::cin, filePath);
                    std::cout << "Введите слово для подсчета в каждом предложении: ";
                    std::getline(std::cin, targetWord);
                    textProcessor.processFileWithWordCount(filePath, targetWord);
                    break;
                }
                case 0:
                    std::cout << "Завершение работы программы...\n";
                    break;
                default:
                    std::cout << "Неизвестный пункт меню. Выберите от 0 до 7.\n";
                    break;
            }
        } catch (const SignException& ex) {
            ex.printError();
        }
    }

    return 0;
}