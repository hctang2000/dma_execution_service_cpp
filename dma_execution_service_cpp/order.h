#pragma once
#include <string>
#include <optional>

enum class OrderType { MARKET, LIMIT };
enum class OrderSide { BUY, SELL };
enum class OrderState { NEW, PENDING, PARTIALLY_FILLED, FILLED, REJECTED, CANCELLED };

class Order {
public:
    std::string order_id;
    std::string symbol;
    int quantity = 0;
    OrderType order_type = OrderType::MARKET;
    OrderSide side = OrderSide::BUY;
    std::optional<double> price;
    std::optional<double> reference_price;
    OrderState state = OrderState::NEW;
    int filled_quantity = 0;
    std::optional<double> filled_price;
    std::optional<std::string> rejection_reason;

    Order() = default;
    Order(const std::string& id, const std::string& sym, int qty, OrderType type, OrderSide s,
          std::optional<double> p = std::nullopt, std::optional<double> ref_price = std::nullopt);
};
