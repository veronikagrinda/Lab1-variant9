#pragma once
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <stdexcept>
#include "Report.h"

class ReportFactory {
public:
    using Creator = std::function<std::unique_ptr<Report>()>;

private:
    std::map<std::string, Creator> creators;

    ReportFactory() = default;

public:
    ReportFactory(const ReportFactory&) = delete;
    ReportFactory& operator=(const ReportFactory&) = delete;

    static ReportFactory& instance();

    void registerReport(const std::string& type, Creator creator);
    std::unique_ptr<Report> create(const std::string& type) const;
};