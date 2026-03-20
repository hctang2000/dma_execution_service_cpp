#include "order.h"
#include <stdexcept>

Order::Order(const std::string& id, const std::string& sym, int qty, OrderType type, OrderSide s,
             std::optional<double> p, std::optional<double> ref_price)
    : order_id(id), symbol(sym), quantity(qty), order_type(type), side(s), 
      price(p), reference_price(ref_price) {
    if (quantity <= 0) {
        throw std::invalid_argument("Quantity must be positive");
    }
    if (order_type == OrderType::LIMIT && (!price || *price <= 0)) {
        throw std::invalid_argument("Limit orders require positive price");
    }
}
