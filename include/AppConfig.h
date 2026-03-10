#pragma once
#include <string>

enum class ReportType {
    Summary,
    Detailed,
    Customer,
    PaymentMethod
};

struct AppConfig {
    std::string logFileName = "orders.log";
    bool debugEnabled = true;
    double taxRate = 0.20;
    double shippingFee = 10.0;
    double expressMultiplier = 2.5;
    double largeOrderThreshold = 500.0;
    double largeOrderShippingDiscount = 0.5;
    ReportType defaultReportType = ReportType::Summary;
};

inline std::string reportTypeToString(ReportType type) {
    switch (type) {
        case ReportType::Summary: return "summary";
        case ReportType::Detailed: return "detailed";
        case ReportType::Customer: return "customer";
        case ReportType::PaymentMethod: return "payment";
        default: return "summary";
    }
}