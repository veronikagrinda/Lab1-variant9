#include "OrderValidator.h"

bool OrderValidator::validate(const Order& order) {
    if (order.id <= 0) return false;
    if (order.customerName.empty()) return false;
    if (order.totalAmount <= 0) return false;
    if (order.items.empty()) return false;
    return true;
}