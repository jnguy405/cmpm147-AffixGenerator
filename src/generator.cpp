#include "generator.h"
#include <iostream>
#include <algorithm>

using namespace std;

AffixData loadAffixData(const string& filename) {
    AffixData data;
    
    // Hardcoded armor bases
    data.armorBases = {
        "Helmet", "Cuirass", "Gauntlets", "Greaves", "Pauldrons",
        "Boots", "Shield", "Bracers", "Helm", "Breastplate",
        "Chainmail", "Platemail", "Scale Armor", "Leather Armor",
        "Hide Armor", "Cloak", "Cape", "Mantle", "Crown", "Circlet"
    };
    
    // Hardcoded prefixes by rarity
    data.prefixes["common"] = {
        "Simple", "Plain", "Rusty", "Old", "Worn", "Basic", "Standard",
        "Iron", "Steel", "Leather", "Chain", "Plate", "Bronze", "Copper",
        "Tin", "Rough", "Crude", "Patchwork", "Mended", "Scratched"
    };
    
    data.prefixes["uncommon"] = {
        "Sturdy", "Reinforced", "Hardened", "Tempered", "Polished",
        "Quality", "Superior", "Battle-hardened", "Veteran's", "Soldier's",
        "Knight's", "Guard's", "Fortified", "Strengthened", "Riveted",
        "Studded", "Padded", "Quilted", "Banded", "Layered"
    };
    
    data.prefixes["rare"] = {
        "Gleaming", "Enchanted", "Rune-etched", "Blessed", "Guardian's",
        "Valorous", "Heroic", "Knight's", "Champion's", "Holy",
        "Consecrated", "Hallowed", "Sanctified", "Divine", "Mystic",
        "Arcane", "Spell-forged", "Glyph-covered", "Runic", "Sigiled"
    };
    
    data.prefixes["epic"] = {
        "Ancient", "Mythril", "Adamantine", "Crystal", "Obsidian",
        "Dragon-forged", "Phoenix-feather", "Storm-forged", "Soul-bound",
        "Blood-forged", "Demon-hide", "Angel-wing", "Titan's", "Giant's",
        "Elemental", "Frost-forged", "Flame-tempered", "Thunder-forged",
        "Earth-bound", "Sky-forged"
    };
    
    data.prefixes["legendary"] = {
        "Godslayer's", "Immortal", "Eternal", "Twilight", "Doom-forged",
        "Celestial", "Infernal", "Void-touched", "Primordial", "Aetherial",
        "Cosmic", "Multiversal", "Paradox", "Infinity", "Oblivion",
        "Genesis", "Apocalypse", "Ragnarok", "Armageddon", "Reality-forged"
    };
    
    // Hardcoded suffixes by rarity
    data.suffixes["common"] = {
        "of Defense", "of Protection", "of the Soldier", "of the Guard",
        "of Fortitude", "of Endurance", "of the Sentinel", "of the Watchman",
        "of the Footman", "of the Grunt", "of Safety", "of Shelter",
        "of the Wall", "of the Shield", "of the Bulwark", "of Warding",
        "of Shielding", "of the Barricade"
    };
    
    data.suffixes["uncommon"] = {
        "of the Knight", "of the Paladin", "of Resilience", "of the Guardian",
        "of Shielding", "of Warding", "of the Bulwark", "of Stoicism",
        "of the Cavalier", "of the Templar", "of the Vanguard", "of the Bastion",
        "of the Rampart", "of the Citadel", "of Fortification", "of Iron Will",
        "of Steel Spirit", "of Unyielding"
    };
    
    data.suffixes["rare"] = {
        "of Invulnerability", "of the Juggernaut", "of Aegis", "of the Bastion",
        "of Stonehide", "of Iron Will", "of the Mountain", "of the Colossus",
        "of the Behemoth", "of the Leviathan", "of the Goliath", "of the Titan",
        "of the Giant", "of the Cyclops", "of the Monolith", "of Bedrock",
        "of Granite", "of Diamond"
    };
    
    data.suffixes["epic"] = {
        "of the Ancients", "of Legends", "of Titans", "of Immortals",
        "of the First Age", "of Eternal Vigil", "of the World Tree",
        "of the Sun King", "of the Moon Queen", "of the Star Prince",
        "of the Dragon Lord", "of the Phoenix King", "of the Gryphon Rider",
        "of the Chimera Slayer", "of the Kraken Hunter", "of Timeless Battle",
        "of Ages Past", "of Forgotten Wars"
    };
    
    data.suffixes["legendary"] = {
        "of Godhood", "of the Void", "of Annihilation", "of Transcendence",
        "of the End Times", "of Creation", "of Infinite Souls", "of the Abyss",
        "of the Beyond", "of Eternal Darkness", "of Infinite Light",
        "of Absolute Power", "of Divine Right", "of Cosmic Balance",
        "of Universal Harmony", "of Multiversal Truth", "of Reality's Edge",
        "of Existence Itself"
    };
    
    // Hardcoded name patterns
    data.namePatterns = {
        "[prefix] [base]",
        "[base] [suffix]",
        "[prefix] [base] [suffix]",
        "[suffix] [base]",
        "[base]",
        "[prefix] [base]"
    };
    
    return data;
}

string getRandom(const vector<string>& items) {
    if (items.empty()) return "";
    int index = rand() % items.size();
    return items[index];
}

string selectWeightedAffix(const map<string, vector<string>>& affixMap, 
                          const string& baseRarity, 
                          int powerBias) {
    
    vector<string> rarityOrder = {"common", "uncommon", "rare", "epic", "legendary"};
    vector<string> allAffixes;
    vector<int> weights;
    
    int baseRarityIndex = find(rarityOrder.begin(), rarityOrder.end(), baseRarity) - rarityOrder.begin();
    
    for (size_t i = 0; i < rarityOrder.size(); i++) {
        const string& rarity = rarityOrder[i];
        
        if (affixMap.find(rarity) == affixMap.end()) continue;
        
        int weight = 0;
        int distance = abs(static_cast<int>(i) - baseRarityIndex);
        
        if (static_cast<int>(i) == baseRarityIndex) {
            weight = 100 + powerBias;
        } else if (distance == 1) {
            weight = 50 + (powerBias / 2);
        } else if (distance == 2) {
            weight = 20 + (powerBias / 4);
        } else {
            weight = 5 + (powerBias / 10);
        }
        
        weight = max(1, weight);
        
        for (const string& affix : affixMap.at(rarity)) {
            allAffixes.push_back(affix);
            weights.push_back(weight);
        }
    }
    
    if (allAffixes.empty()) return "";
    
    int totalWeight = 0;
    for (int w : weights) totalWeight += w;
    
    int randomValue = rand() % totalWeight;
    int cumulative = 0;
    
    for (size_t i = 0; i < allAffixes.size(); i++) {
        cumulative += weights[i];
        if (randomValue < cumulative) {
            return allAffixes[i];
        }
    }
    
    return allAffixes.back();
}

string generateArmorName(const AffixData& data, const GenerationConfig& config) {
    string base = getRandom(data.armorBases);
    string prefix = selectWeightedAffix(data.prefixes, config.rarityTier, config.powerBias);
    string suffix = selectWeightedAffix(data.suffixes, config.rarityTier, config.powerBias);
    
    // Choose pattern
    string pattern = getRandom(data.namePatterns);
    string result = pattern;
    
    // For patterns that put suffix first, skip if suffix starts with "of"
    if (pattern.find("[suffix]") == 0 && (suffix.find("of ") == 0 || suffix.find("of the ") == 0)) {
        // Use a different pattern
        vector<string> safePatterns;
        for (const auto& p : data.namePatterns) {
            if (p.find("[suffix]") != 0) {
                safePatterns.push_back(p);
            }
        }
        if (!safePatterns.empty()) {
            pattern = getRandom(safePatterns);
            result = pattern;
        }
    }
    
    size_t pos;
    
    while ((pos = result.find("[prefix]")) != string::npos) {
        result.replace(pos, 8, prefix);
    }
    
    while ((pos = result.find("[base]")) != string::npos) {
        result.replace(pos, 6, base);
    }
    
    while ((pos = result.find("[suffix]")) != string::npos) {
        result.replace(pos, 8, suffix);
    }
    
    return result;
}

vector<string> generateArmorSet(const AffixData& data, const GenerationConfig& config, int count) {
    vector<string> results;
    
    for (int i = 0; i < count; i++) {
        results.push_back(generateArmorName(data, config));
    }
    
    return results;
}

void displayArmorWithStats(const AffixData& data, const GenerationConfig& config, int count) {
    cout << "\n===== ARMOR GENERATOR =====\n";
    cout << "Rarity Tier: " << config.rarityTier << " | Power Bias: " << config.powerBias << "\n";
    cout << "===========================\n\n";
    
    vector<string> armorNames = generateArmorSet(data, config, count);
    
    for (size_t i = 0; i < armorNames.size(); i++) {
        cout << i+1 << ". " << armorNames[i] << "\n";
        
        int defenseBonus = 10 + (rand() % 20) + (config.powerBias / 5);
        int durabilityBonus = 50 + (rand() % 50) + (config.powerBias / 2);
        
        if (config.rarityTier == "legendary") {
            defenseBonus += 50;
            durabilityBonus += 100;
        } else if (config.rarityTier == "epic") {
            defenseBonus += 30;
            durabilityBonus += 75;
        } else if (config.rarityTier == "rare") {
            defenseBonus += 15;
            durabilityBonus += 50;
        } else if (config.rarityTier == "uncommon") {
            defenseBonus += 5;
            durabilityBonus += 25;
        }
        
        cout << "   Defense: +" << defenseBonus << " | Durability: " << durabilityBonus << "\n";
    }
    
    cout << "\n";
}