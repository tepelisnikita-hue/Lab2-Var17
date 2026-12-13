#pragma once
#include <string>
#include "SignException.h"

class TextProcessor {
public:
    TextProcessor();
    TextProcessor(const TextProcessor& other);
    ~TextProcessor();

    void processFileWithWordCount(const std::string& filePath, const std::string& targetWord) const;
};