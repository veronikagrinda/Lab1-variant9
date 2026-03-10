#pragma once
#include <string>
#include <vector>
#include "Order.h"

class Report {
public:
    virtual ~Report() = default;
    virtual std::string generate(const std::vector<Order>& orders) = 0;
    virtual std::string name() const = 0;
};