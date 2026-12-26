#include "backtester/backtest.hpp"
#include "backtester/config.hpp"
#include "backtester/fair_price_strategy.hpp"

#include <string>

int main(int argc, char *argv[]) {

    const std::string configPath = argc > 1 ? argv[1] : "config/backtest.cfg";

    auto config = LoadConfigFromFile(configPath);

    const BacktestConfig backtestConfig = GetBacktestConfig(config);

    const FairPriceStrategyConfig strategyConfig = GetStrategyConfig(config);

    auto strategy = std::make_unique<FairPriceStrategy>(strategyConfig);

    auto events_path = GetEventsPath(config);

    CheckUnknownKeys(config);

    Backtest backtest(

        events_path,

        std::move(strategy),

        backtestConfig);

    backtest.run();

    backtest.printSummary();
}
