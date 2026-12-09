#include "SIGN.h"

void SIGN::checkDate(int day, int month, int year) const {
    if (month < 1 || month > 12) {
        throw SignException("Месяц рождения должен быть в диапазоне от 1 до 12.");
    }
    if (year < 1900 || year > 2026) {
        throw SignException("Год рождения должен быть в диапазоне от 1900 до 2026.");
    }

    int maxDays = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        maxDays = 30;
    } else if (month == 2) {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        maxDays = isLeap ? 29 : 28;
    }

    if (day < 1 || day > maxDays) {
        throw SignException("Некорректный день рождения для выбранного месяца и года.");
    }
}

SIGN::SIGN() : fullName("Не указано"), zodiac("Не указан") {
    birthday = new int[3];
    birthday[0] = 1;
    birthday[1] = 1;
    birthday[2] = 2000;
    std::cout << "[Конструктор по умолчанию SIGN]\n";
}

SIGN::SIGN(const std::string& name, const std::string& sign, int day, int month, int year)
    : fullName(name), zodiac(sign) {
    if (fullName.empty()) {
        throw SignException("Фамилия и имя не могут быть пустыми.");
    }
    if (zodiac.empty()) {
        throw SignException("Знак зодиака не может быть пустым.");
    }
    checkDate(day, month, year);

    birthday = new int[3];
    birthday[0] = day;
    birthday[1] = month;
    birthday[2] = year;
    std::cout << "[Конструктор с параметрами SIGN: " << fullName << "]\n";
}

SIGN::SIGN(const SIGN& other) : fullName(other.fullName), zodiac(other.zodiac) {
    birthday = new int[3];
    for (int i = 0; i < 3; ++i) {
        birthday[i] = other.birthday[i];
    }
    std::cout << "[Конструктор копирования SIGN: " << fullName << "]\n";
}

SIGN::~SIGN() {
    delete[] birthday;
    std::cout << "[Деструктор SIGN: " << fullName << "]\n";
}

SIGN& SIGN::operator=(const SIGN& other) {
    if (this != &other) {
        fullName = other.fullName;
        zodiac = other.zodiac;
        for (int i = 0; i < 3; ++i) {
            birthday[i] = other.birthday[i];
        }
    }
    return *this;
}

std::string SIGN::getFullName() const { return fullName; }
std::string SIGN::getZodiac() const { return zodiac; }
int SIGN::getDay() const { return birthday[0]; }
int SIGN::getMonth() const { return birthday[1]; }
int SIGN::getYear() const { return birthday[2]; }

void SIGN::setFullName(const std::string& name) {
    if (name.empty()) {
        throw SignException("Фамилия и имя не могут быть пустыми.");
    }
    fullName = name;
}

void SIGN::setZodiac(const std::string& sign) {
    if (sign.empty()) {
        throw SignException("Знак зодиака не может быть пустым.");
    }
    zodiac = sign;
}

void SIGN::setBirthday(int day, int month, int year) {
    checkDate(day, month, year);
    birthday[0] = day;
    birthday[1] = month;
    birthday[2] = year;
}

void SIGN::editField() {
    std::cout << "\nВыберите поле для редактирования:\n";
    std::cout << "1. Фамилия и имя\n";
    std::cout << "2. Знак зодиака\n";
    std::cout << "3. День рождения (день, месяц, год)\n";
    std::cout << "Ваш выбор: ";

    int fieldChoice = 0;
    std::cin >> fieldChoice;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw SignException("Некорректный ввод номера поля.");
    }
    std::cin.ignore(10000, '\n');

    if (fieldChoice == 1) {
        std::string newName;
        std::cout << "Введите новые фамилию и имя: ";
        std::getline(std::cin, newName);
        setFullName(newName);
    } else if (fieldChoice == 2) {
        std::string newZodiac;
        std::cout << "Введите новый знак зодиака: ";
        std::getline(std::cin, newZodiac);
        setZodiac(newZodiac);
    } else if (fieldChoice == 3) {
        int d, m, y;
        std::cout << "Введите новые день, месяц и год через пробел: ";
        std::cin >> d >> m >> y;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            throw SignException("Дата рождения должна состоять из трех целых чисел.");
        }
        std::cin.ignore(10000, '\n');
        setBirthday(d, m, y);
    } else {
        throw SignException("Выбран несуществующий пункт редактирования.");
    }
}

std::ostream& operator<<(std::ostream& os, const SIGN& s) {
    os << "ФИО: " << s.fullName
       << " | Знак зодиака: " << s.zodiac
       << " | Дата рождения: ";
    if (s.birthday[0] < 10) os << "0";
    os << s.birthday[0] << ".";
    if (s.birthday[1] < 10) os << "0";
    os << s.birthday[1] << "." << s.birthday[2];
    return os;
}

std::istream& operator>>(std::istream& is, SIGN& s) {
    std::string tempName;
    std::string tempZodiac;
    int d = 0, m = 0, y = 0;

    std::cout << "Введите фамилию и имя: ";
    std::getline(is, tempName);
    if (tempName.empty()) {
        throw SignException("Фамилия и имя не могут быть пустыми.");
    }

    std::cout << "Введите знак зодиака: ";
    std::getline(is, tempZodiac);
    if (tempZodiac.empty()) {
        throw SignException("Знак зодиака не может быть пустым.");
    }

    std::cout << "Введите день, месяц и год рождения (через пробел): ";
    is >> d >> m >> y;
    if (is.fail()) {
        is.clear();
        is.ignore(10000, '\n');
        throw SignException("Ошибка ввода даты рождения. Ожидались три числа.");
    }
    is.ignore(10000, '\n');

    s.checkDate(d, m, y);
    s.fullName = tempName;
    s.zodiac = tempZodiac;
    s.birthday[0] = d;
    s.birthday[1] = m;
    s.birthday[2] = y;
    return is;
}