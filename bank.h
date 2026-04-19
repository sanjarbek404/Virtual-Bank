#ifndef BANK_H
#define BANK_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Tranzaksiyalar tarixini saqlash uchun maxsus tuzilma
struct Transaction {
    string type;     // Kirim yoki Chiqim
    double amount;   // Summa
    string date;     // Bajarilgan vaqti
};

// Bitta foydalanuvchi hisobi uchun sinf
class BankAccount {
private:
    string accountNumber;
    string pinCode;
    string ownerName;
    double balance;
    vector<Transaction> history; // Tarixni saqlash uchun vektor (dinamik massiv)

    string getCurrentTime(); // Hozirgi vaqtni avtomatik aniqlash uchun

public:
    // Konstruktor
    BankAccount(string accNum, string pin, string name);
    
    // Funksiyalar
    bool authenticate(string enteredPin);
    void deposit(double amount);
    void withdraw(double amount);
    void checkBalance();
    void showHistory();
    string getAccountNumber();
    string getOwnerName();
};

// Butun bank tizimini boshqaruvchi sinf
class BankManager {
private:
    vector<BankAccount> accounts;   // Barcha mijozlar ro'yxati
    BankAccount* loggedInAccount;   // Tizimga kirgan foydalanuvchini ushlab turish uchun ko'rsatgich (pointer)

public:
    BankManager();
    void createAccount();
    bool login();
    void logout();
    void accountMenu();
    void run();
};

#endif