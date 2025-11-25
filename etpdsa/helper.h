// helper.h
#ifndef HELPER_H
#define HELPER_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    std::stringstream buffer;
    if (file.is_open()) {
        buffer << file.rdbuf();
        file.close();
    }
    return buffer.str();
}

unsigned long simpleHash(const std::string& text) {
    unsigned long hash = 5381;
    for (char c : text) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash;
}

bool isFakeDocument(const std::string& docText, const std::vector<unsigned long>& knownHashes) {
    unsigned long docHash = simpleHash(docText);
    for (auto hash : knownHashes) {
        if (hash == docHash) {
            return false; // Original
        }
    }
    return true; // Fake
}

#endif
