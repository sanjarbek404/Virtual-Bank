#include "Bank.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

// --- BankAccount sinfi metodlari ---

BankAccount::BankAccount(string accNum, string pin, string name) {
    accountNumber = accNum;
    pinCode = pin;
    ownerName = name;
    balance = 0.0;
}

// Vaqtni olish uchun zamonaviy chrono kutubxonasidan foydalanamiz
string BankAccount::getCurrentTime() {
    auto now = chrono::system_clock::now();
    time_t now_c = chrono::system_clock::to_time_t(now);
    stringstream ss;
    // Vaqt formatini YYYY-MM-DD HH:MM:SS ko'rinishida saqlaymiz
    ss << put_time(localtime(&now_c), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

bool BankAccount::authenticate(string enteredPin) {
    return pinCode == enteredPin;
}

void BankAccount::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        history.push_back({"Kirim 🟢", amount, getCurrentTime()});
        cout << "\n✅ Muvaffaqiyatli! Hisobingizga " << amount << " so'm qo'shildi.\n";
    } else {
        cout << "\n❌ Xatolik! Noto'g'ri summa.\n";
    }
}

void BankAccount::withdraw(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        history.push_back({"Chiqim 🔴", amount, getCurrentTime()});
        cout << "\n✅ Muvaffaqiyatli! " << amount << " so'm yechildi.\n";
    } else {
        cout << "\n❌ Xatolik! Mablag' yetarli emas yoki summa xato kiritildi.\n";
    }
}

void BankAccount::checkBalance() {
    cout << "\n💰 Joriy balans: " << balance << " so'm\n";
}

void BankAccount::showHistory() {
    cout << "\n=== 📜 TRANZAKSIYALAR TARIXI ===\n";
    if (history.empty()) {
        cout << "Hali hech qanday amaliyot bajarilmagan.\n";
    } else {
        for (const auto& t : history) { // Range-based for loop
            cout << "[" << t.date << "] " << t.type << " -> " << t.amount << " so'm\n";
        }
    }
    cout << "================================\n";
}

string BankAccount::getAccountNumber() { return accountNumber; }
string BankAccount::getOwnerName() { return ownerName; }


// --- BankManager sinfi metodlari ---

BankManager::BankManager() {
    loggedInAccount = nullptr;
}

void BankManager::createAccount() {
    string name, accNum, pin;
    cout << "\n--- 📝 YANGI HISOB OCHISH ---\n";
    cout << "Ism-sharifingizni kiriting: ";
    cin.ignore();
    getline(cin, name);
    cout << "Yangi hisob raqami o'ylab toping (masalan, 86001122): ";
    cin >> accNum;
    cout << "4 xonali maxfiy PIN kodni o'rnating: ";
    cin >> pin;

    // Yangi ob'ektni vektorga qo'shamiz
    accounts.push_back(BankAccount(accNum, pin, name));
    cout << "✅ Hisob muvaffaqiyatli yaratildi!\n";
}

bool BankManager::login() {
    string accNum, pin;
    cout << "\n--- 🔐 TIZIMGA KIRISH ---\n";
    cout << "Hisob raqamingiz: ";
    cin >> accNum;
    cout << "PIN kod: ";
    cin >> pin;

    // Barcha hisoblar ichidan qidiramiz
    for (auto& acc : accounts) {
        if (acc.getAccountNumber() == accNum) {
            if (acc.authenticate(pin)) {
                loggedInAccount = &acc; // Pointer orqali faol hisobni belgilaymiz
                cout << "\n🔓 Tizimga xush kelibsiz, " << acc.getOwnerName() << "!\n";
                return true;
            } else {
                cout << "❌ PIN kod noto'g'ri!\n";
                return false;
            }
        }
    }
    cout << "❌ Bunday hisob raqami topilmadi!\n";
    return false;
}

void BankManager::logout() {
    loggedInAccount = nullptr;
    cout << "🔒 Tizimdan muvaffaqiyatli chiqildi.\n";
}

void BankManager::accountMenu() {
    int choice;
    double amount;
    do {
        cout << "\n--- 👤 SHAXSIY KABINET ---\n";
        cout << "1. Balansni ko'rish\n";
        cout << "2. Pul kiritish\n";
        cout << "3. Pul yechish\n";
        cout << "4. Tranzaksiyalar tarixi\n";
        cout << "5. Tizimdan chiqish (Logout)\n";
        cout << "Tanlovingiz: ";
        cin >> choice;

        switch (choice) {
            case 1: loggedInAccount->checkBalance(); break;
            case 2:
                cout << "Kiritiladigan summani yozing (so'm): ";
                cin >> amount;
                loggedInAccount->deposit(amount);
                break;
            case 3:
                cout << "Yechib olinadigan summani yozing (so'm): ";
                cin >> amount;
                loggedInAccount->withdraw(amount);
                break;
            case 4: loggedInAccount->showHistory(); break;
            case 5: logout(); break;
            default: cout << "❌ Noto'g'ri tanlov!\n";
        }
    } while (loggedInAccount != nullptr);
}

void BankManager::run() {
    int choice;
    do {
        cout << "\n====== 🏦 VIRTUAL BANK ======\n";
        cout << "1. Tizimga kirish (Login)\n";
        cout << "2. Yangi hisob ochish (Ro'yxatdan o'tish)\n";
        cout << "3. Dasturni yopish\n";
        cout << "Tanlovingiz: ";
        cin >> choice;

        switch (choice) {
            case 1:
                if (login()) {
                    accountMenu(); // Agar login muvaffaqiyatli bo'lsa shaxsiy kabinet ochiladi
                }
                break;
            case 2: createAccount(); break;
            case 3: cout << "Dastur yopilmoqda. Xayr!\n"; break;
            default: cout << "❌ Noto'g'ri tanlov!\n";
        }
    } while (choice != 3);
}