#include "backtester/config.hpp"
#include "backtester/fair_price_strategy.hpp"

#include <cmath>
#include <cstddef>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

std::string Trim(const std::string &value) {

    const std::size_t first = value.find_first_not_of(" \t\r\n");

    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

std::string ConfigLocation(const std::string &path, int lineNumber) {

    return path + ":" + std::to_string(lineNumber);
}

template <typename Integer = int>
Integer ParseInt(const ExtractedEntry &entry, Integer minimum = std::numeric_limits<Integer>::lowest()) {

    std::size_t parsedCharacters = 0;

    try {
        const long long result = std::stoll(entry.value, &parsedCharacters);

        if (parsedCharacters != entry.value.size() || result < minimum ||
            result > std::numeric_limits<Integer>::max()) {

            throw std::invalid_argument("invalid integer");
        }

        return static_cast<Integer>(result);

    } catch (const std::logic_error &) {

        throw std::runtime_error(entry.location + ": invalid integer for " + entry.key + ": " + entry.value);
    }
}

double ParseDouble(const ExtractedEntry &entry, double minimum = std::numeric_limits<double>::lowest()) {

    std::size_t parsedCharacters = 0;

    try {
        const double result = std::stod(entry.value, &parsedCharacters);

        if (parsedCharacters != entry.value.size() || !std::isfinite(result) || result < minimum) {

            throw std::invalid_argument("invalid number");
        }

        return result;

    } catch (const std::logic_error &) {

        throw std::runtime_error(entry.location + ": invalid number for " + entry.key + ": " + entry.value);
    }
}

} // namespace

// FILE FORMAT:
//
// key = value
//
// Empty lines and lines beginning with # are ignored.

ConfigMap LoadConfigFromFile(const std::string &path) {

    std::ifstream input(path);

    if (!input) {
        throw std::runtime_error("could not open config file: " + path);
    }

    ConfigMap config;

    std::string line;
    int lineNumber = 0;

    while (std::getline(input, line)) {

        lineNumber++;

        const std::string trimmedLine = Trim(line);

        if (trimmedLine.empty() || trimmedLine.front() == '#') {
            continue;
        }

        const std::size_t separator = trimmedLine.find('=');

        const std::string location = ConfigLocation(path, lineNumber);

        if (separator == std::string::npos || trimmedLine.find('=', separator + 1) != std::string::npos) {

            throw std::runtime_error(location + ": expected key = value");
        }

        const std::string key = Trim(trimmedLine.substr(0, separator));

        const std::string value = Trim(trimmedLine.substr(separator + 1));

        if (key.empty() || value.empty()) {

            throw std::runtime_error(location + ": expected non-empty key and value");
        }

        if (!config.emplace(key, ConfigEntry{value, location}).second) {

            throw std::runtime_error(location + ": duplicate config key: " + key);
        }
    }

    if (!input.eof()) {

        throw std::runtime_error("could not read config file: " + path);
    }

    return config;
}

ExtractedEntry ExtractValue(ConfigMap &config, const std::string key) {

    auto node = config.extract(key);

    if (node.empty()) {
        throw std::runtime_error("Missing config key: " + key);
    }

    return {std::move(node.key()), std::move(node.mapped().value), std::move(node.mapped().location)};
}

void CheckUnknownKeys(const ConfigMap &config) {

    if (config.empty()) {
        return;
    }

    std::string message = "Unknown config keys:\n";

    for (const auto &[key, entry] : config) {

        message += entry.location + ": " + key + "\n";
    }

    throw std::runtime_error(message);
}

const BacktestConfig GetBacktestConfig(ConfigMap &config) {

    BacktestConfig result;

    result.maxTime =
        ParseInt(ExtractValue(config, "max_time"), 0);

    result.strategyOwnerId =
        ParseInt(ExtractValue(config, "strategy_owner_id"), 0);

    result.feeTicks =
        ParseDouble(ExtractValue(config, "fee_ticks"), 0.0);

    result.latency.marketCommunicationLatencyTicks =
        ParseInt(ExtractValue(config, "market_communication_latency_ticks"), 0);

    result.latency.predictionGenerationLatencyTicks =
        ParseInt(ExtractValue(config, "prediction_generation_latency_ticks"), 0);

    result.latency.predictionTransferLatencyTicks =
        ParseInt(ExtractValue(config, "prediction_transfer_latency_ticks"), 0);

    return result;
}

const FairPriceStrategyConfig GetStrategyConfig(ConfigMap &config) {

    FairPriceStrategyConfig result;

    result.symbol = ExtractValue(config, "symbol").value;

    result.bias =
        ParseDouble(ExtractValue(config, "bias"));

    result.imbalanceWeight =
        ParseDouble(ExtractValue(config, "imbalance_weight"));

    result.baseEdge =
        ParseDouble(ExtractValue(config, "base_edge"));

    result.inventoryPenalty =
        ParseDouble(ExtractValue(config, "inventory_penalty"), 0.0);

    result.maxPosition =
        ParseInt<long long>(ExtractValue(config, "max_position"), 0);

    return result;
}

const std :: string GetEventsPath(ConfigMap & config){

    std :: string events_path = ExtractValue(config, "events_path").value;
    return events_path;
}
