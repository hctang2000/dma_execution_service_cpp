#include "execution_service.h"
#include <iostream>
#include <stdexcept>

static const char* order_type_str(OrderType t) {
    return t == OrderType::MARKET ? "MARKET" : "LIMIT";
}

static const char* order_side_str(OrderSide s) {
    return s == OrderSide::BUY ? "BUY" : "SELL";
}

static const char* order_state_str(OrderState s) {
    switch(s) {
        case OrderState::NEW: return "NEW";
        case OrderState::PENDING: return "PENDING";
        case OrderState::PARTIALLY_FILLED: return "PARTIALLY_FILLED";
        case OrderState::FILLED: return "FILLED";
        case OrderState::REJECTED: return "REJECTED";
        case OrderState::CANCELLED: return "CANCELLED";
    }
    return "UNKNOWN";
}

Order ExecutionService::submit_order(Order order) {
    std::cout << "Submitting order " << order.order_id << ": " << order_side_str(order.side)
              << " " << order.symbol << " " << order.quantity << " @ " 
              << order_type_str(order.order_type) << std::endl;

    auto [is_valid, reason] = risk_control->validate_order(order);
    if (!is_valid) {
        order.state = OrderState::REJECTED;
        order.rejection_reason = reason;
        std::cout << "Order " << order.order_id << " rejected: " << reason << std::endl;
        std::lock_guard<std::mutex> lock(mtx);
        orders[order.order_id] = order;
        return order;
    }

    order.state = OrderState::PENDING;
    try {
        bool accepted = market_gateway->submit_order(order);
        if (accepted) {
            std::cout << "Order " << order.order_id << " accepted by market" << std::endl;
        } else {
            order.state = OrderState::REJECTED;
            order.rejection_reason = "Market rejected";
            std::cout << "Order " << order.order_id << " rejected by market" << std::endl;
        }
    } catch (const std::runtime_error& e) {
        order.state = OrderState::REJECTED;
        order.rejection_reason = std::string("Connection failed: ") + e.what();
        std::cerr << "Order " << order.order_id << " connection error: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        order.state = OrderState::REJECTED;
        order.rejection_reason = std::string("Unexpected error: ") + e.what();
        std::cerr << "Order " << order.order_id << " unexpected error: " << e.what() << std::endl;
    }

    std::lock_guard<std::mutex> lock(mtx);
    orders[order.order_id] = order;
    return order;
}

void ExecutionService::fill_order(const std::string& order_id, int filled_quantity, double filled_price) {
    std::string symbol;
    OrderSide side;
    
    {
        std::lock_guard<std::mutex> lock(mtx);
        
        auto it = orders.find(order_id);
        if (it == orders.end()) {
            std::cerr << "Unknown order " << order_id << std::endl;
            return;
        }

        Order& order = it->second;

        if (order.state != OrderState::PENDING && order.state != OrderState::PARTIALLY_FILLED) {
            std::cerr << "Cannot fill order " << order_id << " in state " 
                      << order_state_str(order.state) << std::endl;
            return;
        }

        if (filled_quantity <= 0 || order.filled_quantity + filled_quantity > order.quantity) {
            std::cerr << "Invalid fill quantity " << filled_quantity << " for order " << order_id << std::endl;
            return;
        }

        order.filled_quantity += filled_quantity;
        order.filled_price = filled_price;

        if (order.filled_quantity >= order.quantity) {
            order.state = OrderState::FILLED;
        } else {
            order.state = OrderState::PARTIALLY_FILLED;
        }

        std::cout << "Order " << order_id << " filled: " << filled_quantity << " @ " << filled_price
                  << " (total: " << order.filled_quantity << "/" << order.quantity << ")" << std::endl;
        
        symbol = order.symbol;
        side = order.side;
    }
    
    risk_control->update_position(symbol, filled_quantity, side);
}

bool ExecutionService::cancel_order(const std::string& order_id) {
    std::lock_guard<std::mutex> lock(mtx);
    
    auto it = orders.find(order_id);
    if (it == orders.end()) {
        std::cerr << "Unknown order " << order_id << std::endl;
        return false;
    }

    if (it->second.state != OrderState::PENDING) {
        std::cout << "Cannot cancel order " << order_id << " in state " 
                  << order_state_str(it->second.state) << std::endl;
        return false;
    }

    bool success = market_gateway->cancel_order(order_id);
    if (success) {
        orders[order_id].state = OrderState::CANCELLED;
        std::cout << "Order " << order_id << " cancelled" << std::endl;
    }

    return success;
}

std::optional<Order> ExecutionService::get_order(const std::string& order_id) {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = orders.find(order_id);
    if (it != orders.end()) {
        return it->second;
    }
    return std::nullopt;
}
