#pragma once
#include <string>
#include <vector>

enum class OrderStatus {
    New,
    Processing,
    Shipped,
    Delivered
};

enum class PaymentMethod {
    CreditCard,
    BankTransfer,
    Cash
};

struct Order {
    int id;
    std::string customerName;
    double totalAmount;
    OrderStatus status;
    std::vector<std::string> items;
    std::string createdAt;
    std::string updatedAt;
    PaymentMethod paymentMethod;
    bool isExpressShipping = false;
};

inline std::string orderStatusToString(OrderStatus status) {
    switch (status) {
        case OrderStatus::New: return "new";
        case OrderStatus::Processing: return "processing";
        case OrderStatus::Shipped: return "shipped";
        case OrderStatus::Delivered: return "delivered";
        default: return "unknown";
    }
}

inline std::string paymentMethodToString(PaymentMethod method) {
    switch (method) {
        case PaymentMethod::CreditCard: return "credit_card";
        case PaymentMethod::BankTransfer: return "bank_transfer";
        case PaymentMethod::Cash: return "cash";
        default: return "unknown";
    }
}