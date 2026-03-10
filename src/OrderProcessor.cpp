#include "OrderProcessor.h"
#include "EventDispatcher.h"
#include "Logger.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

OrderProcessor::OrderProcessor(const AppConfig& cfg, StatisticsCollector& stats)
    : config(cfg), statistics(stats) {}

std::string OrderProcessor::currentTime() const {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};

#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%a %b %d %H:%M:%S %Y");
    return oss.str();
}

bool OrderProcessor::canTransition(OrderStatus from, OrderStatus to) const {
    if (from == OrderStatus::New && to == OrderStatus::Processing) return true;
    if (from == OrderStatus::Processing && to == OrderStatus::Shipped) return true;
    if (from == OrderStatus::Shipped && to == OrderStatus::Delivered) return true;
    return false;
}

double OrderProcessor::calculateTax(double amount) const {
    return amount * config.taxRate;
}

double OrderProcessor::calculateShipping(const Order& order) const {
    double shipping = config.shippingFee;

    if (order.isExpressShipping) {
        shipping *= config.expressMultiplier;
    }

    if (order.totalAmount > config.largeOrderThreshold) {
        shipping *= config.largeOrderShippingDiscount;
    }

    return shipping;
}

double OrderProcessor::calculateTotalPrice(const Order& order) const {
    return order.totalAmount + calculateTax(order.totalAmount) + calculateShipping(order);
}

void OrderProcessor::process(Order& order) {
    Logger::instance().log(LogLevel::Info, "Processing order " + std::to_string(order.id));
    Logger::instance().log(LogLevel::Debug, "Order customer: " + order.customerName);
    Logger::instance().audit("PROCESS_START", "order_id=" + std::to_string(order.id));

    if (!canTransition(order.status, OrderStatus::Processing)) {
        throw std::runtime_error("Invalid status transition to processing");
    }

    order.status = OrderStatus::Processing;
    order.updatedAt = currentTime();

    double total = calculateTotalPrice(order);

    Logger::instance().orderEvent(order.id, "Status changed to: processing");
    Logger::instance().log(LogLevel::Info,
        "Order " + std::to_string(order.id) + " total with tax and shipping: " + std::to_string(total));

    statistics.recordProcessedOrder(total);
    Logger::instance().stat("orders_processed", statistics.getTotalOrdersProcessed());
    Logger::instance().stat("total_revenue", statistics.getTotalRevenue());

    EventDispatcher::instance().notify("order_processed_" + std::to_string(order.id));
    Logger::instance().audit("PROCESS_END", "status=success");
}

void OrderProcessor::ship(Order& order) {
    Logger::instance().audit("SHIP_START", "order_id=" + std::to_string(order.id));

    if (!canTransition(order.status, OrderStatus::Shipped)) {
        Logger::instance().log(LogLevel::Error,
            "Cannot ship order " + std::to_string(order.id) + " - invalid status");
        throw std::runtime_error("Invalid status transition to shipped");
    }

    order.status = OrderStatus::Shipped;
    order.updatedAt = currentTime();

    Logger::instance().orderEvent(order.id, "Status changed to: shipped");
    Logger::instance().log(LogLevel::Debug,
        "Shipped order " + std::to_string(order.id) + " to " + order.customerName);

    double shippingCost = calculateShipping(order);
    Logger::instance().stat("shipping_cost", shippingCost);

    EventDispatcher::instance().notify("order_shipped_" + std::to_string(order.id));
    Logger::instance().audit("SHIP_SUCCESS", "order_id=" + std::to_string(order.id));
}

void OrderProcessor::deliver(Order& order) {
    Logger::instance().audit("DELIVERY_START", "order_id=" + std::to_string(order.id));

    if (!canTransition(order.status, OrderStatus::Delivered)) {
        Logger::instance().log(LogLevel::Error,
            "Cannot deliver order " + std::to_string(order.id) + " - invalid status");
        throw std::runtime_error("Invalid status transition to delivered");
    }

    order.status = OrderStatus::Delivered;
    order.updatedAt = currentTime();

    Logger::instance().orderEvent(order.id, "Status changed to: delivered");
    Logger::instance().log(LogLevel::Debug,
        "Delivered order " + std::to_string(order.id) + " to " + order.customerName);

    EventDispatcher::instance().notify("order_delivered_" + std::to_string(order.id));
    Logger::instance().audit("DELIVERY_SUCCESS", "customer=" + order.customerName);
}