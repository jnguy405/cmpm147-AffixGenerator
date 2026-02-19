#ifndef MAIN_H
#define MAIN_H

#include <string>
#include <vector>
#include <map>

struct AffixData {
    std::vector<std::string> armorBases;
    std::map<std::string, std::vector<std::string>> prefixes;
    std::map<std::string, std::vector<std::string>> suffixes;
    std::vector<std::string> namePatterns;
};

struct GenerationConfig {
    std::string rarityTier;
    int powerBias;
};

#endif