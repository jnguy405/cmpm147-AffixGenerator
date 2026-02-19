#ifndef GENERATOR_H
#define GENERATOR_H

#include "main.h"
#include <string>
#include <vector>
#include <map>

AffixData loadAffixData(const std::string& filename);
std::string getRandom(const std::vector<std::string>& items);
std::string selectWeightedAffix(const std::map<std::string, std::vector<std::string>>& affixMap, const std::string& baseRarity, int powerBias);
std::string generateArmorName(const AffixData& data, const GenerationConfig& config);
std::vector<std::string> generateArmorSet(const AffixData& data, const GenerationConfig& config, int count);
void displayArmorWithStats(const AffixData& data, const GenerationConfig& config, int count);

#endif