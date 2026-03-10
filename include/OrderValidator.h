#pragma once
#include "Order.h"

class OrderValidator {
public:
    static bool validate(const Order& order);
};