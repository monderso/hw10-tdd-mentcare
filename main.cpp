#include <iostream>
#include <string>
using namespace std;

// المرحلة 3: إعادة التنظيم (Refactor)
// نفس الدالة بعد تقسيم الشروط إلى متغيرات واضحة ومعالجة الحالات الدقيقة
bool isValidEmail(string email) {
    int length = email.length();   // طول النص

    // النص الفارغ غير صحيح
    if (length == 0) {
        return false;
    }

    int atPosition = -1;       // مكان آخر @
    int atCount = 0;           // عدد علامات @
    int lastDotPosition = -1;  // مكان آخر نقطة
    bool hasSpace = false;     // هل يوجد مسافة؟

    // نمر على النص حرفاً حرفاً ونجمع المعلومات
    for (int i = 0; i < length; i++) {
        if (email[i] == ' ') {
            hasSpace = true;
        }
        if (email[i] == '@') {
            atCount++;
            atPosition = i;
        }
        if (email[i] == '.') {
            lastDotPosition = i;
        }
    }

    // نقسم الشروط إلى متغيرات واضحة
    bool hasOneAt = (atCount == 1);                   // @ واحدة فقط
    bool atNotAtStart = (atPosition > 0);             // @ ليست في البداية
    bool dotAfterAt = (lastDotPosition > atPosition); // النقطة بعد @
    bool dotNotAtEnd = (lastDotPosition < length - 1);// النقطة ليست في النهاية

    // البريد صحيح إذا تحققت كل الشروط ولا توجد مسافة
    return !hasSpace && hasOneAt && atNotAtStart && dotAfterAt && dotNotAtEnd;
}

// دالة اختبار: تقارن النتيجة الفعلية بالنتيجة المتوقعة
bool check(string email, bool expected) {
    bool actual = isValidEmail(email);
    if (actual != expected) {
        cout << "Assertion failed: isValidEmail(\"" << email
             << "\"), expected " << expected << endl;
        return false;   // الاختبار فشل
    }
    return true;        // الاختبار نجح
}

int main() {
    // الحالات الأساسية (إذا فشل اختبار نتوقف مباشرة)
    if (!check("ahmed@mentcare.com", true)) return 1;   // بريد صحيح
    if (!check("", false)) return 1;                    // نص فارغ
    if (!check("ahmedmentcare.com", false)) return 1;   // بدون @
    if (!check("ahmed@mentcare", false)) return 1;      // بدون نقطة بعد @
    if (!check("ahmed @mentcare.com", false)) return 1; // يحتوي مسافة

    // الحالات الدقيقة (أضيفت في مرحلة إعادة التنظيم)
    if (!check("@mentcare.com", false)) return 1;       // @ في البداية
    if (!check("ahmed@mentcare.", false)) return 1;     // النقطة في النهاية
    if (!check("ahmed@@mentcare.com", false)) return 1; // أكثر من @

    cout << "كل الاختبارات نجحت" << endl;
    return 0;
}
