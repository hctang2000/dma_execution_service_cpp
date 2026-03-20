#include "risk_control.h"
#include <iostream>
#include <sstream>

std::tuple<bool, std::string> RiskControl::validate_order(const Order& order) {
    std::lock_guard<std::mutex> lock(mtx);

    if (order.quantity <= 0) {
        return {false, "Invalid quantity"};
    }
    if (order.quantity > max_order_quantity) {
        return {false, "Quantity exceeds limit of " + std::to_string(max_order_quantity)};
    }

    double order_value;
    if (order.order_type == OrderType::LIMIT) {
        if (!order.price || *order.price <= 0) {
            return {false, "Invalid limit price"};
        }
        order_value = *order.price * order.quantity;
    } else {
        if (!order.reference_price || *order.reference_price <= 0) {
            return {false, "Market orders require reference price for risk check"};
        }
        order_value = *order.reference_price * order.quantity;
    }

    if (order_value > max_order_value) {
        return {false, "Order value exceeds limit of " + std::to_string(max_order_value)};
    }

    int current_position = positions[order.symbol];
    int quantity_delta = (order.side == OrderSide::BUY) ? order.quantity : -order.quantity;
    int new_position = current_position + quantity_delta;

    if (std::abs(new_position) > max_position) {
        return {false, "Position would exceed limit of " + std::to_string(max_position)};
    }

    return {true, ""};
}

void RiskControl::update_position(const std::string& symbol, int quantity, OrderSide side) {
    std::lock_guard<std::mutex> lock(mtx);
    int old_position = positions[symbol];
    int quantity_delta = (side == OrderSide::BUY) ? quantity : -quantity;
    positions[symbol] = old_position + quantity_delta;
    std::cout << "Position updated: " << symbol << " " << old_position 
              << " → " << positions[symbol] << std::endl;
}

int RiskControl::get_position(const std::string& symbol) {
    std::lock_guard<std::mutex> lock(mtx);
    return positions[symbol];
}
