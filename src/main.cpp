#include "simulator/Exchange.h"
#include "strategy/MarketMaker.h"
#include <iostream>
#include <memory>

int main(int argc, char *argv[]) {
  std::string input_file = "market_data.csv";
  std::string output_file = "simulation_results.json";

  if (argc > 1)
    input_file = argv[1];
  if (argc > 2)
    output_file = argv[2];

  std::cout << "--- HFT Simulator C++20 ---" << std::endl;
  std::cout << "Input:  " << input_file << std::endl;
  std::cout << "Output: " << output_file << std::endl;

  try {
    hft::Exchange exchange;

    // Add strategies
    exchange.add_strategy(std::make_unique<hft::MarketMaker>());

    // Load data
    exchange.load_market_data(input_file);

    // Run simulation
    exchange.run();

    // Export results for UI dashboard
    exchange.export_results(output_file);

  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
