#include "SignException.h"

SignException::SignException(const std::string& msg) : message(msg) {
    std::cout << "[Конструктор с параметрами SignException]\n";
}

SignException::SignException(const SignException& other) : message(other.message) {
    std::cout << "[Конструктор копирования SignException]\n";
}

SignException::~SignException() {
    std::cout << "[Деструктор SignException]\n";
}

void SignException::printError() const {
    std::cerr << "\n[Ошибка]: " << message << "\n";
}

std::string SignException::getMessage() const {
    return message;
}