#include "main.h"
#include "generator.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

static void compareConfigurations(const AffixData& data, const vector<GenerationConfig>& configs, int count) {
    for (const auto& config : configs) {
        displayArmorWithStats(data, config, count);
    }
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    
    cout << "\n";
    cout << "========================================\n";
    cout << "   ARMOR AFFIX GENERATOR - EXAMPLES     \n";
    cout << "========================================\n\n";
    
    AffixData affixData = loadAffixData("armor.json");
    
    vector<GenerationConfig> testConfigs = {
        {"common", 0},
        {"uncommon", 25},
        {"rare", 50},
        {"epic", 75},
        {"legendary", 100}
    };
    
    compareConfigurations(affixData, testConfigs, 5);
    
    return 0;
}