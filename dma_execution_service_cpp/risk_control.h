#pragma once
#include "order.h"
#include <unordered_map>
#include <mutex>
#include <tuple>

class RiskControl {
public:
    RiskControl(int max_qty = 10000, double max_val = 1000000.0, int max_pos = 50000)
        : max_order_quantity(max_qty), max_order_value(max_val), max_position(max_pos) {}

    RiskControl(const RiskControl&) = delete;
    RiskControl& operator=(const RiskControl&) = delete;
    RiskControl(RiskControl&&) = delete;
    RiskControl& operator=(RiskControl&&) = delete;

    std::tuple<bool, std::string> validate_order(const Order& order);
    void update_position(const std::string& symbol, int quantity, OrderSide side);
    int get_position(const std::string& symbol);

private:
    int max_order_quantity;
    double max_order_value;
    int max_position;
    std::unordered_map<std::string, int> positions;
    std::mutex mtx;
};
