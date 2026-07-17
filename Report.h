#pragma once
#include "CustomerManager.h"
#include "DealManager.h"

class Report {
public:
    static void printSummary(const CustomerManager& cm, const DealManager& dm);
    static void printDealsByStatus(const DealManager& dm);
    static void printTopCustomers(const CustomerManager& cm, const DealManager& dm, int topN = 3);
};
