#pragma once
#include <iostream>
#include <string>
#include "SignException.h"

class SIGN {
private:
    std::string fullName; // Фамилия и имя
    std::string zodiac;   // Знак зодиака
    int* birthday;        // Динамический массив из 3 чисел: [0]-день, [1]-месяц, [2]-год

    void checkDate(int day, int month, int year) const;

public:
    SIGN(); // Конструктор по умолчанию
    SIGN(const std::string& name, const std::string& sign, int day, int month, int year); // С параметрами
    SIGN(const SIGN& other); // Конструктор копирования
    ~SIGN(); // Деструктор

    SIGN& operator=(const SIGN& other); // Оператор присваивания

    // Геттеры
    std::string getFullName() const;
    std::string getZodiac() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    // Сеттеры
    void setFullName(const std::string& name);
    void setZodiac(const std::string& sign);
    void setBirthday(int day, int month, int year);

    // Редактирование выбранного поля
    void editField();

    // Перегрузка операторов ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const SIGN& s);
    friend std::istream& operator>>(std::istream& is, SIGN& s);
};