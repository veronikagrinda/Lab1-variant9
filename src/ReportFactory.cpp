#include "ReportFactory.h"

ReportFactory& ReportFactory::instance() {
    static ReportFactory inst;
    return inst;
}

void ReportFactory::registerReport(const std::string& type, Creator creator) {
    creators[type] = std::move(creator);
}

std::unique_ptr<Report> ReportFactory::create(const std::string& type) const {
    auto it = creators.find(type);
    if (it == creators.end()) {
        throw std::runtime_error("Unknown report type: " + type);
    }
    return (it->second)();
}