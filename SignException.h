#pragma once
#include <iostream>
#include <string>

class SignException {
private:
    std::string message; // Текст пояснения ошибки

public:
    explicit SignException(const std::string& msg);
    SignException(const SignException& other);
    ~SignException();

    void printError() const;
    std::string getMessage() const;
};