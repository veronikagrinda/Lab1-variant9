#pragma once
#include <string>
#include "AppConfig.h"
#include "Order.h"
#include "StatisticsCollector.h"

class OrderProcessor {
private:
    const AppConfig& config;
    StatisticsCollector& statistics;

    std::string currentTime() const;
    bool canTransition(OrderStatus from, OrderStatus to) const;

public:
    OrderProcessor(const AppConfig& cfg, StatisticsCollector& stats);

    double calculateTax(double amount) const;
    double calculateShipping(const Order& order) const;
    double calculateTotalPrice(const Order& order) const;

    void process(Order& order);
    void ship(Order& order);
    void deliver(Order& order);
};