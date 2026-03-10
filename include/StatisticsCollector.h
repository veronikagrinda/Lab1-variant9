#pragma once
#include <string>
#include <vector>

class StatisticsCollector {
private:
    int totalOrdersProcessed = 0;
    double totalRevenue = 0.0;
    std::vector<std::string> eventLog;

public:
    void recordProcessedOrder(double revenue);
    void recordEvent(const std::string& event);

    int getTotalOrdersProcessed() const;
    double getTotalRevenue() const;
    std::size_t getEventCount() const;

    void printStatistics() const;
};