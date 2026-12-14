# WatanShield IDS

National Intrusion Detection System - C++ Project

by Saud Abdullah Almasoodi

## الفكرة

سويت هالمشروع عشان اتعلم كيف نحمي الشبكات في السعودية من الهجمات.
النظام يراقب الباكتات اللي تدخل الشبكة، واذا شاف شي مشبوه، يحظره تلقائيا.

## وش يكشف؟

- Brute Force Attack - اذا احد جرب كلمة سر 5 مرات ورا بعض
- Port Scan Attack - اذا احد فحص اكثر من 10 بورتات
- SQL Injection - اذا احد ارسل payload خبيث زي `DROP TABLE`
- DDoS Attack - اذا احد ارسل اكثر من 20 طلب ورا بعض

## الملفات

- `main.cpp` - القائمة الرئيسية والمحاكاة
- `Packet.h / Packet.cpp` - تعريف الباكت
- `RuleEngine.h / RuleEngine.cpp` - قوانين الكشف والحظر
- `Logger.h / Logger.cpp` - تسجيل الهجمات في ملف

## كيف تشغله؟

1. افتح المشروع في Visual Studio
2. اضغط Build > Rebuild Solution
3. اضغط Play
4. اختار 1 عشان تشغل المحاكاة

## ملاحظة

الـ IPs اللي في المحاكاة هي TEST IPs للتدريب فقط، مو هجمات حقيقية.
في التطبيق الحقيقي، الـ IPs تنجاب من الشبكة الحية.

## المطور

Saud Abdullah Almasoodi