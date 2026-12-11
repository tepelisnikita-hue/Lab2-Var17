#include "SignManager.h"

SignManager::SignManager() : items(nullptr), count(0) {
    std::cout << "[Конструктор по умолчанию SignManager]\n";
}

SignManager::SignManager(const SignManager& other) : items(nullptr), count(other.count) {
    if (count > 0) {
        items = new SIGN*[count];
        for (int i = 0; i < count; ++i) {
            items[i] = new SIGN(*other.items[i]);
        }
    }
    std::cout << "[Конструктор копирования SignManager]\n";
}

SignManager::~SignManager() {
    for (int i = 0; i < count; ++i) {
        delete items[i];
    }
    delete[] items;
    std::cout << "[Деструктор SignManager]\n";
}

int SignManager::getCount() const {
    return count;
}

void SignManager::insertAt(SIGN* obj, int pos) {
    if (obj == nullptr) {
        throw SignException("Передан пустой указатель на объект SIGN.");
    }
    if (pos < 0 || pos > count) {
        throw SignException("Некорректная позиция для добавления объекта.");
    }

    SIGN** newItems = new SIGN*[count + 1];
    for (int i = 0; i < pos; ++i) {
        newItems[i] = items[i];
    }
    newItems[pos] = obj;
    for (int i = pos; i < count; ++i) {
        newItems[i + 1] = items[i];
    }

    delete[] items;
    items = newItems;
    count++;
}

void SignManager::removeAt(int pos) {
    if (count == 0) {
        throw SignException("Список пуст, удалять нечего.");
    }
    if (pos < 0 || pos >= count) {
        throw SignException("Некорректный индекс объекта для удаления.");
    }

    delete items[pos];

    if (count == 1) {
        delete[] items;
        items = nullptr;
        count = 0;
        return;
    }

    SIGN** newItems = new SIGN*[count - 1];
    for (int i = 0; i < pos; ++i) {
        newItems[i] = items[i];
    }
    for (int i = pos + 1; i < count; ++i) {
        newItems[i - 1] = items[i];
    }

    delete[] items;
    items = newItems;
    count--;
}

void SignManager::editAt(int pos) {
    if (pos < 0 || pos >= count) {
        throw SignException("Некорректный индекс объекта для редактирования.");
    }
    items[pos]->editField();
}

void SignManager::printAll() const {
    if (count == 0) {
        std::cout << "Список записей пуст.\n";
        return;
    }
    std::cout << "\n--- Список записей (всего: " << count << ") ---\n";
    for (int i = 0; i < count; ++i) {
        std::cout << "[" << i << "] " << *items[i] << "\n";
    }
}

void SignManager::sortByZodiac() {
    if (count < 2) {
        std::cout << "Недостаточно записей для сортировки.\n";
        return;
    }
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (items[j]->getZodiac() > items[j + 1]->getZodiac()) {
                SIGN* temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
    std::cout << "Записи отсортированы по знаку зодиака.\n";
}

void SignManager::printByMonth(int month) const {
    if (month < 1 || month > 12) {
        throw SignException("Номер месяца должен быть от 1 до 12.");
    }

    bool found = false;
    std::cout << "\n--- Люди, родившиеся в месяце №" << month << " ---\n";
    for (int i = 0; i < count; ++i) {
        if (items[i]->getMonth() == month) {
            std::cout << *items[i] << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Записей с днем рождения в указанном месяце не найдено.\n";
    }
}