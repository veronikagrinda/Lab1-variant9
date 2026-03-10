#include "PaymentMethodReport.h"
#include "ReportFactory.h"
#include <map>
#include <sstream>

std::string PaymentMethodReport::name() const {
    return "PaymentMethod";
}

std::string PaymentMethodReport::generate(const std::vector<Order>& orders) {
    std::ostringstream oss;
    oss << "=== PAYMENT METHOD REPORT ===\n";

    std::map<std::string, double> methodTotals;
    std::map<std::string, int> methodCounts;

    for (const auto& order : orders) {
        std::string method = paymentMethodToString(order.paymentMethod);
        methodTotals[method] += order.totalAmount;
        methodCounts[method]++;
    }

    for (const auto& entry : methodTotals) {
        oss << entry.first << ": $" << entry.second
            << " (" << methodCounts[entry.first] << " orders)\n";
    }

    return oss.str();
}

namespace {
    const bool registered = []() {
        ReportFactory::instance().registerReport("payment", []() {
            return std::make_unique<PaymentMethodReport>();
        });
        return true;
    }();
}