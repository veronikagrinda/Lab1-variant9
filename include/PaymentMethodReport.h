#pragma once
#include "Report.h"

class PaymentMethodReport : public Report {
public:
    std::string name() const override;
    std::string generate(const std::vector<Order>& orders) override;
};