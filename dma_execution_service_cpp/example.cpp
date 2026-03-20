#include "execution_service.h"
#include <iostream>
#include <memory>

int main() {
    auto gateway = std::make_shared<MockMarketGateway>();
    auto risk = std::make_shared<RiskControl>(10000, 1000000.0, 50000);
    ExecutionService service(gateway, risk);

    std::cout << "=== DMA Execution Service Demo ===" << std::endl << std::endl;

    // Test 1: Limit order
    std::cout << "Test 1: Limit order" << std::endl;
    Order limit_order("ORD001", "AAPL", 100, OrderType::LIMIT, OrderSide::BUY, 150.0);
    auto result1 = service.submit_order(limit_order);
    service.fill_order("ORD001", 100, 150.0);
    std::cout << "Position: " << risk->get_position("AAPL") << std::endl << std::endl;

    // Test 2: Market order with reference price
    std::cout << "Test 2: Market order with reference price" << std::endl;
    Order market_order("ORD002", "AAPL", 50, OrderType::MARKET, OrderSide::BUY, std::nullopt, 151.0);
    auto result2 = service.submit_order(market_order);
    service.fill_order("ORD002", 50, 151.5);
    std::cout << "Position: " << risk->get_position("AAPL") << std::endl << std::endl;

    // Test 3: Partial fills
    std::cout << "Test 3: Partial fills" << std::endl;
    Order partial_order("ORD003", "AAPL", 100, OrderType::LIMIT, OrderSide::BUY, 149.0);
    auto result3 = service.submit_order(partial_order);
    service.fill_order("ORD003", 30, 149.0);
    service.fill_order("ORD003", 70, 149.0);
    std::cout << "Position: " << risk->get_position("AAPL") << std::endl << std::endl;

    // Test 4: Sell order
    std::cout << "Test 4: Sell order" << std::endl;
    Order sell_order("ORD004", "AAPL", 50, OrderType::LIMIT, OrderSide::SELL, 152.0);
    auto result4 = service.submit_order(sell_order);
    service.fill_order("ORD004", 50, 152.0);
    std::cout << "Position: " << risk->get_position("AAPL") << std::endl << std::endl;

    // Test 5: Order rejection (quantity limit)
    std::cout << "Test 5: Order rejection (quantity limit)" << std::endl;
    Order large_order("ORD005", "AAPL", 20000, OrderType::LIMIT, OrderSide::BUY, 150.0);
    auto result5 = service.submit_order(large_order);
    std::cout << std::endl;

    // Test 6: Market order without reference price
    std::cout << "Test 6: Market order without reference price (should reject)" << std::endl;
    Order bad_market("ORD006", "AAPL", 100, OrderType::MARKET, OrderSide::BUY);
    auto result6 = service.submit_order(bad_market);
    std::cout << std::endl;

    // Test 7: Order cancellation
    std::cout << "Test 7: Order cancellation" << std::endl;
    Order cancel_order("ORD007", "AAPL", 100, OrderType::LIMIT, OrderSide::BUY, 150.0);
    auto result7 = service.submit_order(cancel_order);
    service.cancel_order("ORD007");
    std::cout << std::endl;

    std::cout << "Final position: " << risk->get_position("AAPL") << std::endl;

    return 0;
}
