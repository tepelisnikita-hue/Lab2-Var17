#pragma once
#include "SIGN.h"

class SignManager {
private:
    SIGN** items; // Динамический массив указателей на SIGN
    int count;    // Текущее количество элементов

public:
    SignManager();
    SignManager(const SignManager& other);
    ~SignManager();

    int getCount() const;

    void insertAt(SIGN* obj, int pos); // Добавление на любую позицию (0..count)
    void removeAt(int pos);           // Удаление с любой позиции (0..count-1)
    void editAt(int pos);             // Редактирование объекта на позиции pos
    void printAll() const;            // Вывод всех записей
    void sortByZodiac();              // Сортировка по знаку зодиака
    void printByMonth(int month) const; // Поиск и вывод по месяцу рождения
};