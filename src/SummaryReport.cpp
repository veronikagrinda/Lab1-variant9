#include "SummaryReport.h"
#include "ReportFactory.h"
#include <sstream>

std::string SummaryReport::name() const {
    return "Summary";
}

std::string SummaryReport::generate(const std::vector<Order>& orders) {
    std::ostringstream oss;
    oss << "=== SUMMARY REPORT ===\n";
    oss << "Total orders: " << orders.size() << "\n";

    double total = 0.0;
    int processedCount = 0;

    for (const auto& order : orders) {
        total += order.totalAmount;

        if (order.status == OrderStatus::Processing ||
            order.status == OrderStatus::Shipped ||
            order.status == OrderStatus::Delivered) {
            processedCount++;
        }
    }

    oss << "Total revenue (base amounts): $" << total << "\n";
    oss << "Processed orders: " << processedCount << "\n";

    return oss.str();
}

namespace {
    const bool registered = []() {
        ReportFactory::instance().registerReport("summary", []() {
            return std::make_unique<SummaryReport>();
        });
        return true;
    }();
}