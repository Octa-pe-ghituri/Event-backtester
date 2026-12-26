#pragma once

#include <string>
#include <map>

#include "backtester/fair_price_strategy.hpp"

//Sstruct FairPriceStrategyConfig;

struct ConfigEntry {
    std::string value;
    std::string location;
};

struct ExtractedEntry {

    std::string key;

    std::string value;

    std::string location;
};

using ConfigMap = std::map<std::string, ConfigEntry>;

struct LatencyConfig {

        int marketCommunicationLatencyTicks = 0;

        int predictionGenerationLatencyTicks = 0;

        int predictionTransferLatencyTicks = 0;
};

struct BacktestConfig {

        int maxTime = 0;

        int strategyOwnerId = 1;

        double feeTicks = 0.0;

        LatencyConfig latency;
};

struct StrategyConfig {

    std :: string strategy;

    std :: string symbol;

    double bias;

    double imbalance_weight;

    double base_edge;

    double inventory_penalty;

    int max_position;
};

BacktestConfig LoadBacktestConfigFromFile(const std::string &path);

ConfigMap LoadConfigFromFile(const std::string &path);

const BacktestConfig GetBacktestConfig(ConfigMap & config);

const FairPriceStrategyConfig GetStrategyConfig(ConfigMap & config);

void CheckUnknownKeys(const ConfigMap &config);

ExtractedEntry ExtractValue(ConfigMap & config,const std :: string key);
