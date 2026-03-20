# DMA Execution Service - C++ Implementation

Minimal, thread-safe Direct Market Access execution service system in C++17.

## Features

- **Order Management**: Market and Limit orders with BUY/SELL sides
- **Thread-Safe**: All shared state protected with std::mutex
- **Risk Controls**: Pre-trade validation (quantity, value, position limits)
- **Partial Fills**: Support for multiple partial fills per order
- **State Machine**: Proper order state transitions and validation
- **Market Orders**: Risk checks using reference price

## Components

- `order.h/cpp` - Order model with validation
- `market_gateway.h` - Gateway interface and mock implementation
- `risk_control.h/cpp` - Thread-safe risk validation and position tracking
- `execution_service.h/cpp` - Core execution engine
- `example.cpp` - Usage demonstration

## Build

### Using Make (Recommended)
```bash
make
```

### Using CMake
```bash
mkdir build && cd build
cmake ..
make
```

### Manual Compilation
```bash
c++ -std=c++17 -Wall -Wextra -pedantic -c order.cpp
c++ -std=c++17 -Wall -Wextra -pedantic -c risk_control.cpp
c++ -std=c++17 -Wall -Wextra -pedantic -c execution_service.cpp
c++ -std=c++17 -Wall -Wextra -pedantic example.cpp order.o risk_control.o execution_service.o -o example
```

## Run Example

```bash
./example
```

## Usage

```cpp
#include "execution_service.h"

// Initialize
auto gateway = std::make_shared<MockMarketGateway>();
auto risk = std::make_shared<RiskControl>(10000, 1000000.0, 50000);
ExecutionService service(gateway, risk);

// Submit limit order
Order order("ORD001", "AAPL", 100, OrderType::LIMIT, OrderSide::BUY, 150.0);
auto result = service.submit_order(order);

// Fill order
service.fill_order("ORD001", 100, 150.0);

// Check position
int position = risk->get_position("AAPL");
```

## Thread Safety

All public methods are thread-safe:
- `RiskControl::validate_order()` - Atomic validation with position check
- `RiskControl::update_position()` - Thread-safe position updates
- `ExecutionService::submit_order()` - Thread-safe order submission
- `ExecutionService::fill_order()` - Thread-safe fill processing
- `ExecutionService::cancel_order()` - Thread-safe cancellation

## Risk Controls

- **Quantity Limit**: Max order quantity (default: 10,000)
- **Value Limit**: Max order value (default: $1,000,000)
- **Position Limit**: Max absolute position (default: 50,000)
- **Market Orders**: Require reference price for risk check

## Order States

```
NEW → PENDING → PARTIALLY_FILLED → FILLED
NEW → PENDING → CANCELLED
NEW → REJECTED
```

## Requirements

- C++17 or later
- CMake 3.14+
- No external dependencies (STL only)
