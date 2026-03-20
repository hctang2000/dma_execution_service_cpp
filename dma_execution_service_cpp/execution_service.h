#pragma once
#include "order.h"
#include "market_gateway.h"
#include "risk_control.h"
#include <unordered_map>
#include <memory>
#include <mutex>

class ExecutionService {
public:
    ExecutionService(std::shared_ptr<MarketGateway> gateway, std::shared_ptr<RiskControl> risk)
        : market_gateway(gateway), risk_control(risk) {}

    ExecutionService(const ExecutionService&) = delete;
    ExecutionService& operator=(const ExecutionService&) = delete;
    ExecutionService(ExecutionService&&) = delete;
    ExecutionService& operator=(ExecutionService&&) = delete;

    Order submit_order(Order order);
    void fill_order(const std::string& order_id, int filled_quantity, double filled_price);
    bool cancel_order(const std::string& order_id);
    std::optional<Order> get_order(const std::string& order_id);

private:
    std::shared_ptr<MarketGateway> market_gateway;
    std::shared_ptr<RiskControl> risk_control;
    std::unordered_map<std::string, Order> orders;
    std::mutex mtx;
};
