#pragma once
#include "order.h"

class MarketGateway {
public:
    virtual ~MarketGateway() = default;
    virtual bool submit_order(const Order& order) = 0;
    virtual bool cancel_order(const std::string& order_id) = 0;
};

class MockMarketGateway : public MarketGateway {
public:
    bool submit_order(const Order&) override { return true; }
    bool cancel_order(const std::string&) override { return true; }
};
