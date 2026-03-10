#include "CustomerReport.h"
#include "ReportFactory.h"
#include <map>
#include <sstream>

std::string CustomerReport::name() const {
    return "Customer";
}

std::string CustomerReport::generate(const std::vector<Order>& orders) {
    std::ostringstream oss;
    oss << "=== CUSTOMER REPORT ===\n";

    std::map<std::string, double> customerTotals;
    std::map<std::string, int> customerOrderCount;

    for (const auto& order : orders) {
        customerTotals[order.customerName] += order.totalAmount;
        customerOrderCount[order.customerName]++;
    }

    for (const auto& entry : customerTotals) {
        oss << entry.first << ": $" << entry.second
            << " (" << customerOrderCount[entry.first] << " orders)\n";
    }

    return oss.str();
}

namespace {
    const bool registered = []() {
        ReportFactory::instance().registerReport("customer", []() {
            return std::make_unique<CustomerReport>();
        });
        return true;
    }();
}