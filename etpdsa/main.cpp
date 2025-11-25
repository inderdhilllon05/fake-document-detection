#include <iostream>
#include <vector>
#include "helper.h"

int main() {
    std::vector<std::string> originalFiles = {
        "documents/original1.txt",
        "documents/original2.txt"
    };

    std::vector<unsigned long> knownHashes;

    for (const auto& file : originalFiles) {
        std::string content = readFile(file);
        knownHashes.push_back(simpleHash(content));
    }

    std::string testFile;
    std::cout << "Enter the filename to test (e.g., test.txt): ";
    std::cin >> testFile;

    std::string testContent = readFile(testFile);

    if (testContent.empty()) {
        std::cout << "File not found or empty.\n";
        return 1;
    }

    if (isFakeDocument(testContent, knownHashes)) {
        std::cout << "🚫 This document is FAKE!\n";
    } else {
        std::cout << "✅ This document is ORIGINAL.\n";
    }

    return 0;
}
