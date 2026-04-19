# 🏦 Virtual Bank System - C++ Mini Loyiha

Bu loyiha **C++** dasturlash tilida yozilgan bo'lib, Obyektga Yo'naltirilgan Dasturlash (OOP) tamoyillariga asoslangan zamonaviy bankomat/shaxsiy kabinet tizimidir. Dastur toza arxitektura (Clean Architecture) qoidalariga rioya qilgan holda 3 ta alohida faylga ajratib yozilgan.

## 🚀 Loyiha Imkoniyatlari (Features)

- **Ko'p foydalanuvchili tizim:** Bir nechta mijozlar ro'yxatdan o'tishi va o'z hisoblarini alohida boshqarishi mumkin.
- **Xavfsizlik (Autentifikatsiya):** Tizimga faqat to'g'ri hisob raqami va 4 xonali PIN-kod orqali kiriladi.
- **Tranzaksiyalar:**
  - Balansni ko'rish.
  - Hisobni to'ldirish (Kirim).
  - Pul yechib olish (Chiqim).
- **Tranzaksiyalar tarixi (History):** Har bir kirim va chiqim kompyuterning joriy vaqti (`std::chrono`) bilan birga xotirada saqlanadi.

## 📂 Loyiha Tuzilmasi

Loyiha kodlari oson tushunilishi uchun modullarga ajratilgan:

- `Bank.h` — Header fayli. Barcha sinflar (classes), funksiyalar va ma'lumotlar tuzilmasi (struct) shu yerda e'lon qilingan.
- `Bank.cpp` — Dasturning asosiy mantig'i va funksiyalarning qanday ishlashi shu yerda yozilgan.
- `main.cpp` — Dasturni ishga tushirib beruvchi (Entry point) juda qisqa asosiy fayl.

## 🛠️ Qanday ishga tushiriladi?

Sizda kompyuterda C++ kompilyatori (`g++`) o'rnatilgan bo'lsa, terminalda (CMD/PowerShell) quyidagi ketma-ketlikni bajaring:

**1. Kodlarni kompilyatsiya qilish:**
```bash
g++ main.cpp Bank.cpp -o bank_app