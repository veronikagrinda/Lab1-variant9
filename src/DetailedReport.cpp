#include "DetailedReport.h"
#include "ReportFactory.h"
#include <sstream>

std::string DetailedReport::name() const {
    return "Detailed";
}

std::string DetailedReport::generate(const std::vector<Order>& orders) {
    std::ostringstream oss;
    oss << "=== DETAILED REPORT ===\n";

    for (const auto& order : orders) {
        oss << "Order #" << order.id
            << " | " << order.customerName
            << " | $" << order.totalAmount
            << " | " << orderStatusToString(order.status)
            << " | " << paymentMethodToString(order.paymentMethod)
            << "\n";

        for (const auto& item : order.items) {
            oss << "  - " << item << "\n";
        }

        oss << "  Created: " << order.createdAt << "\n";
        if (!order.updatedAt.empty()) {
            oss << "  Updated: " << order.updatedAt << "\n";
        }
    }

    return oss.str();
}

namespace {
    const bool registered = []() {
        ReportFactory::instance().registerReport("detailed", []() {
            return std::make_unique<DetailedReport>();
        });
        return true;
    }();
}