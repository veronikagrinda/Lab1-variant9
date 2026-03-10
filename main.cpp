#include <iostream>
#include <vector>
#include "AppConfig.h"
#include "ConfigManager.h"
#include "EventDispatcher.h"
#include "Logger.h"
#include "Order.h"
#include "OrderProcessor.h"
#include "OrderValidator.h"
#include "ReportFactory.h"
#include "StatisticsCollector.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

static std::string getCurrentTimeForMain() {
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

int main() {
    try {
        ConfigManager::instance().loadDefaults();
        const AppConfig& config = ConfigManager::instance().getConfig();

        Logger::instance().initialize(config.logFileName, config.debugEnabled);

        std::cout << "=== Order Processing System (Lab 01 Variant 09) ===\n";

        Logger::instance().log(LogLevel::Info, "System started");
        Logger::instance().log(LogLevel::Debug, "Config loaded: logFile=" + config.logFileName);
        Logger::instance().audit("SYSTEM_START", "default_report=" + reportTypeToString(config.defaultReportType));

        StatisticsCollector statistics;

        EventDispatcher::instance().subscribe([&statistics](const std::string& event) {
            statistics.recordEvent(event);
            Logger::instance().log(LogLevel::Debug, "Event recorded: " + event);
        });

        std::vector<Order> orders = {
            {1, "Alice Smith", 150.00, OrderStatus::New, {"Widget A", "Widget B"}, getCurrentTimeForMain(), "", PaymentMethod::CreditCard, false},
            {2, "Bob Jones", 320.50, OrderStatus::New, {"Gadget X"}, getCurrentTimeForMain(), "", PaymentMethod::BankTransfer, true},
            {3, "Carol White", 89.99, OrderStatus::New, {"Doohickey", "Thingamajig", "Whatsit"}, getCurrentTimeForMain(), "", PaymentMethod::Cash, false},
            {4, "Dave Brown", 450.00, OrderStatus::New, {"Premium Package"}, getCurrentTimeForMain(), "", PaymentMethod::CreditCard, true},
            {5, "Eve Davis", 275.25, OrderStatus::New, {"Multi Items A", "Multi Items B", "Multi Items C"}, getCurrentTimeForMain(), "", PaymentMethod::BankTransfer, false}
        };

        OrderProcessor processor(config, statistics);

        for (auto& order : orders) {
            if (!OrderValidator::validate(order)) {
                Logger::instance().log(LogLevel::Error,
                    "Order validation failed: " + std::to_string(order.id));
                continue;
            }

            processor.process(order);
        }

        processor.ship(orders[0]);
        processor.ship(orders[2]);

        processor.deliver(orders[0]);

        std::vector<std::string> reportTypes = {
            "summary",
            "detailed",
            "customer",
            "payment"
        };

        std::cout << "\n=== Generating Reports ===\n";
        for (const auto& type : reportTypes) {
            auto report = ReportFactory::instance().create(type);
            std::string content = report->generate(orders);

            std::cout << content << "\n";

            Logger::instance().log(LogLevel::Info, "Generated report: " + type);
            Logger::instance().log(LogLevel::Debug,
                "Report size: " + std::to_string(content.size()) + " bytes");
        }

        std::cout << "\n=== Default Report From Config ===\n";
        auto defaultReport = ReportFactory::instance().create(
            reportTypeToString(config.defaultReportType)
        );
        std::cout << defaultReport->generate(orders) << "\n";

        std::cout << "\n=== Statistics ===\n";
        statistics.printStatistics();

        Logger::instance().log(LogLevel::Info, "System shutdown");
        Logger::instance().audit("SYSTEM_END",
            "orders_processed=" + std::to_string(statistics.getTotalOrdersProcessed()));

        std::cout << "\nDone. Check the log file for details.\n";
    }
    catch (const std::exception& ex) {
        std::cerr << "FATAL ERROR: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}