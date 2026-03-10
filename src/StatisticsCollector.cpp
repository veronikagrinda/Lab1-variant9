#include "StatisticsCollector.h"
#include <iostream>

void StatisticsCollector::recordProcessedOrder(double revenue) {
    totalOrdersProcessed++;
    totalRevenue += revenue;
}

void StatisticsCollector::recordEvent(const std::string& event) {
    eventLog.push_back(event);
}

int StatisticsCollector::getTotalOrdersProcessed() const {
    return totalOrdersProcessed;
}

double StatisticsCollector::getTotalRevenue() const {
    return totalRevenue;
}

std::size_t StatisticsCollector::getEventCount() const {
    return eventLog.size();
}

void StatisticsCollector::printStatistics() const {
    std::cout << "Total orders processed: " << totalOrdersProcessed << "\n";
    std::cout << "Total revenue: $" << totalRevenue << "\n";
    std::cout << "Events logged: " << eventLog.size() << "\n";
}