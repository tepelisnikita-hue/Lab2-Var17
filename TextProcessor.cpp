#include "TextProcessor.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

TextProcessor::TextProcessor() {
    std::cout << "[Конструктор по умолчанию TextProcessor]\n";
}

TextProcessor::TextProcessor(const TextProcessor& other) {
    (void)other;
    std::cout << "[Конструктор копирования TextProcessor]\n";
}

TextProcessor::~TextProcessor() {
    std::cout << "[Деструктор TextProcessor]\n";
}

static std::string cleanWord(const std::string& raw) {
    size_t start = 0;
    while (start < raw.size() && std::ispunct(static_cast<unsigned char>(raw[start]))) {
        start++;
    }
    size_t end = raw.size();
    while (end > start && std::ispunct(static_cast<unsigned char>(raw[end - 1]))) {
        end--;
    }
    return raw.substr(start, end - start);
}

static int countWordInSentence(const std::string& sentence, const std::string& targetWord) {
    std::istringstream iss(sentence);
    std::string token;
    int wordCount = 0;

    while (iss >> token) {
        if (cleanWord(token) == targetWord) {
            wordCount++;
        }
    }
    return wordCount;
}

void TextProcessor::processFileWithWordCount(const std::string& filePath, const std::string& targetWord) const {
    if (filePath.empty()) {
        throw SignException("Имя файла не может быть пустым.");
    }
    if (targetWord.empty()) {
        throw SignException("Искомое слово не может быть пустым.");
    }

    std::ifstream inFile(filePath);
    if (!inFile.is_open()) {
        throw SignException("Не удалось открыть файл: " + filePath);
    }

    std::ostringstream buffer;
    buffer << inFile.rdbuf();
    inFile.close();

    std::string fullText = buffer.str();
    if (fullText.empty()) {
        throw SignException("Файл пуст.");
    }

    std::string currentSentence;
    std::cout << "\n--- Результат обработки текста ---\n";
    for (size_t i = 0; i < fullText.size(); ++i) {
        char ch = fullText[i];
        currentSentence += ch;

        if (ch == '.' || ch == '!' || ch == '?') {
            // Убираем ведущие пробелы и переносы строк в начале предложения
            size_t firstNonSpace = 0;
            while (firstNonSpace < currentSentence.size() &&
                   (currentSentence[firstNonSpace] == ' ' ||
                    currentSentence[firstNonSpace] == '\n' ||
                    currentSentence[firstNonSpace] == '\r' ||
                    currentSentence[firstNonSpace] == '\t')) {
                firstNonSpace++;
            }
            std::string trimmed = currentSentence.substr(firstNonSpace);
            if (!trimmed.empty()) {
                int occurrences = countWordInSentence(trimmed, targetWord);
                std::cout << trimmed << " [слово \"" << targetWord << "\" встретилось: " << occurrences << "]\n";
            }
            currentSentence.clear();
        }
    }
}