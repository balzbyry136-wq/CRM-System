#include "Report.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <algorithm>

void Report::printSummary(const CustomerManager& cm, const DealManager& dm) {
    std::cout << "\n===== ملخص عام =====\n";
    std::cout << "عدد العملاء: " << cm.count() << "\n";
    std::cout << "عدد الصفقات: " << dm.count() << "\n";
    std::cout << "إجمالي المبيعات المكتملة: " << std::fixed << std::setprecision(2)
               << dm.totalAmountWon() << "\n";
}

void Report::printDealsByStatus(const DealManager& dm) {
    std::cout << "\n===== الصفقات حسب الحالة =====\n";
    auto pending = dm.getByStatus(DealStatus::Pending);
    auto won = dm.getByStatus(DealStatus::Won);
    auto lost = dm.getByStatus(DealStatus::Lost);
    std::cout << "قيد الانتظار: " << pending.size() << "\n";
    std::cout << "مكتملة (ناجحة): " << won.size() << "\n";
    std::cout << "خاسرة: " << lost.size() << "\n";
}

void Report::printTopCustomers(const CustomerManager& cm, const DealManager& dm, int topN) {
    std::cout << "\n===== أفضل العملاء (حسب إجمالي الصفقات الناجحة) =====\n";
    std::map<int, double> totals;
    for (const auto& d : dm.getAll()) {
        if (d.status == DealStatus::Won) {
            totals[d.customerId] += d.amount;
        }
    }

    std::vector<std::pair<int, double>> sorted(totals.begin(), totals.end());
    std::sort(sorted.begin(), sorted.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    int shown = 0;
    for (const auto& [customerId, total] : sorted) {
        if (shown >= topN) break;
        Customer* c = const_cast<CustomerManager&>(cm).findById(customerId);
        std::string name = c ? c->name : "غير معروف";
        std::cout << shown + 1 << ". " << name << " - " << std::fixed << std::setprecision(2)
                   << total << "\n";
        shown++;
    }
    if (shown == 0) {
        std::cout << "لا توجد صفقات ناجحة بعد.\n";
    }
}
