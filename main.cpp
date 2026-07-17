#include <iostream>
#include <limits>
#include "CustomerManager.h"
#include "DealManager.h"
#include "UserManager.h"
#include "Report.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "الرجاء إدخال رقم صحيح.\n";
        clearInput();
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "الرجاء إدخال رقم صحيح.\n";
        clearInput();
    }
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

void customersMenu(CustomerManager& cm) {
    int choice;
    do {
        cout << "\n----- إدارة العملاء -----\n";
        cout << "1. عرض جميع العملاء\n";
        cout << "2. إضافة عميل\n";
        cout << "3. تعديل عميل\n";
        cout << "4. حذف عميل\n";
        cout << "5. بحث بالاسم\n";
        cout << "0. رجوع\n";
        choice = readInt("اختر: ");

        switch (choice) {
            case 1: {
                cout << "\nقائمة العملاء (" << cm.count() << "):\n";
                for (const auto& c : cm.getAll()) {
                    cout << "#" << c.id << " | " << c.name << " | " << c.phone
                         << " | " << c.email << " | " << c.address << " | " << c.notes << "\n";
                }
                break;
            }
            case 2: {
                string name = readLine("الاسم: ");
                string phone = readLine("الهاتف: ");
                string email = readLine("البريد الإلكتروني: ");
                string address = readLine("العنوان: ");
                string notes = readLine("ملاحظات: ");
                Customer c = cm.addCustomer(name, phone, email, address, notes);
                cout << "تمت إضافة العميل برقم #" << c.id << "\n";
                break;
            }
            case 3: {
                int id = readInt("رقم العميل المراد تعديله: ");
                Customer* c = cm.findById(id);
                if (!c) { cout << "لا يوجد عميل بهذا الرقم.\n"; break; }
                string name = readLine("الاسم الجديد [" + c->name + "]: ");
                string phone = readLine("الهاتف الجديد [" + c->phone + "]: ");
                string email = readLine("البريد الجديد [" + c->email + "]: ");
                string address = readLine("العنوان الجديد [" + c->address + "]: ");
                string notes = readLine("ملاحظات جديدة [" + c->notes + "]: ");
                if (name.empty()) name = c->name;
                if (phone.empty()) phone = c->phone;
                if (email.empty()) email = c->email;
                if (address.empty()) address = c->address;
                if (notes.empty()) notes = c->notes;
                cm.editCustomer(id, name, phone, email, address, notes);
                cout << "تم التعديل.\n";
                break;
            }
            case 4: {
                int id = readInt("رقم العميل المراد حذفه: ");
                if (cm.deleteCustomer(id)) cout << "تم الحذف.\n";
                else cout << "لا يوجد عميل بهذا الرقم.\n";
                break;
            }
            case 5: {
                string keyword = readLine("اكتب جزء من الاسم: ");
                auto results = cm.searchByName(keyword);
                cout << "نتائج البحث (" << results.size() << "):\n";
                for (const auto& c : results) {
                    cout << "#" << c.id << " | " << c.name << " | " << c.phone << "\n";
                }
                break;
            }
        }
    } while (choice != 0);
}

void dealsMenu(DealManager& dm, CustomerManager& cm) {
    int choice;
    do {
        cout << "\n----- إدارة الصفقات والمبيعات -----\n";
        cout << "1. عرض جميع الصفقات\n";
        cout << "2. إضافة صفقة\n";
        cout << "3. تعديل صفقة\n";
        cout << "4. حذف صفقة\n";
        cout << "5. عرض صفقات عميل معين\n";
        cout << "0. رجوع\n";
        choice = readInt("اختر: ");

        switch (choice) {
            case 1: {
                cout << "\nقائمة الصفقات (" << dm.count() << "):\n";
                for (const auto& d : dm.getAll()) {
                    cout << "#" << d.id << " | عميل #" << d.customerId << " | " << d.title
                         << " | " << d.amount << " | " << Deal::statusToString(d.status)
                         << " | " << d.date << "\n";
                }
                break;
            }
            case 2: {
                int customerId = readInt("رقم العميل: ");
                if (!cm.findById(customerId)) { cout << "لا يوجد عميل بهذا الرقم.\n"; break; }
                string title = readLine("عنوان الصفقة: ");
                double amount = readDouble("المبلغ: ");
                cout << "الحالة (1=قيد الانتظار, 2=ناجحة, 3=خاسرة): ";
                int st = readInt("");
                DealStatus status = st == 2 ? DealStatus::Won : (st == 3 ? DealStatus::Lost : DealStatus::Pending);
                string date = readLine("التاريخ (YYYY-MM-DD): ");
                Deal d = dm.addDeal(customerId, title, amount, status, date);
                cout << "تمت إضافة الصفقة برقم #" << d.id << "\n";
                break;
            }
            case 3: {
                int id = readInt("رقم الصفقة المراد تعديلها: ");
                Deal* d = dm.findById(id);
                if (!d) { cout << "لا توجد صفقة بهذا الرقم.\n"; break; }
                string title = readLine("العنوان الجديد [" + d->title + "]: ");
                if (title.empty()) title = d->title;
                double amount = readDouble("المبلغ الجديد: ");
                cout << "الحالة (1=قيد الانتظار, 2=ناجحة, 3=خاسرة): ";
                int st = readInt("");
                DealStatus status = st == 2 ? DealStatus::Won : (st == 3 ? DealStatus::Lost : DealStatus::Pending);
                string date = readLine("التاريخ الجديد: ");
                if (date.empty()) date = d->date;
                dm.editDeal(id, title, amount, status, date);
                cout << "تم التعديل.\n";
                break;
            }
            case 4: {
                int id = readInt("رقم الصفقة المراد حذفها: ");
                if (dm.deleteDeal(id)) cout << "تم الحذف.\n";
                else cout << "لا توجد صفقة بهذا الرقم.\n";
                break;
            }
            case 5: {
                int customerId = readInt("رقم العميل: ");
                auto results = dm.getByCustomer(customerId);
                cout << "صفقات العميل (" << results.size() << "):\n";
                for (const auto& d : results) {
                    cout << "#" << d.id << " | " << d.title << " | " << d.amount
                         << " | " << Deal::statusToString(d.status) << "\n";
                }
                break;
            }
        }
    } while (choice != 0);
}

void reportsMenu(CustomerManager& cm, DealManager& dm) {
    int choice;
    do {
        cout << "\n----- التقارير والإحصائيات -----\n";
        cout << "1. ملخص عام\n";
        cout << "2. الصفقات حسب الحالة\n";
        cout << "3. أفضل العملاء\n";
        cout << "0. رجوع\n";
        choice = readInt("اختر: ");

        switch (choice) {
            case 1: Report::printSummary(cm, dm); break;
            case 2: Report::printDealsByStatus(dm); break;
            case 3: Report::printTopCustomers(cm, dm); break;
        }
    } while (choice != 0);
}

void usersMenu(UserManager& um) {
    int choice;
    do {
        cout << "\n----- إدارة المستخدمين -----\n";
        cout << "1. عرض المستخدمين\n";
        cout << "2. إضافة مستخدم\n";
        cout << "0. رجوع\n";
        choice = readInt("اختر: ");

        switch (choice) {
            case 1: {
                for (const auto& u : um.getAll()) {
                    cout << "#" << u.id << " | " << u.username << " | " << User::roleToString(u.role) << "\n";
                }
                break;
            }
            case 2: {
                string username = readLine("اسم المستخدم: ");
                if (um.usernameExists(username)) { cout << "اسم المستخدم موجود مسبقاً.\n"; break; }
                string password = readLine("كلمة المرور: ");
                cout << "الصلاحية (1=مدير, 2=موظف): ";
                int r = readInt("");
                UserRole role = r == 1 ? UserRole::Admin : UserRole::Employee;
                um.addUser(username, password, role);
                cout << "تمت إضافة المستخدم.\n";
                break;
            }
        }
    } while (choice != 0);
}

User* loginScreen(UserManager& um) {
    cout << "===== تسجيل الدخول =====\n";
    cout << "(بيانات المدير الافتراضي: admin / admin123)\n";
    for (int attempts = 0; attempts < 3; attempts++) {
        string username = readLine("اسم المستخدم: ");
        string password = readLine("كلمة المرور: ");
        User* u = um.login(username, password);
        if (u) {
            cout << "\nمرحباً " << u->username << "! (" << User::roleToString(u->role) << ")\n";
            return u;
        }
        cout << "بيانات الدخول غير صحيحة. حاول مرة أخرى.\n";
    }
    return nullptr;
}

int main() {
    CustomerManager customerManager("data/customers.csv");
    DealManager dealManager("data/deals.csv");
    UserManager userManager("data/users.csv");

    User* currentUser = loginScreen(userManager);
    if (!currentUser) {
        cout << "تم تجاوز عدد محاولات الدخول المسموحة. إغلاق البرنامج.\n";
        return 0;
    }

    int choice;
    do {
        cout << "\n========= نظام إدارة علاقات العملاء (CRM) =========\n";
        cout << "1. إدارة العملاء\n";
        cout << "2. إدارة الصفقات والمبيعات\n";
        cout << "3. التقارير والإحصائيات\n";
        if (currentUser->role == UserRole::Admin) {
            cout << "4. إدارة المستخدمين\n";
        }
        cout << "0. تسجيل الخروج والإنهاء\n";
        choice = readInt("اختر: ");

        switch (choice) {
            case 1: customersMenu(customerManager); break;
            case 2: dealsMenu(dealManager, customerManager); break;
            case 3: reportsMenu(customerManager, dealManager); break;
            case 4:
                if (currentUser->role == UserRole::Admin) usersMenu(userManager);
                else cout << "غير مصرح لك بهذا الخيار.\n";
                break;
        }
    } while (choice != 0);

    cout << "شكراً لاستخدامك النظام. إلى اللقاء!\n";
    return 0;
}
