#include <iostream>
#include <string>
using namespace std;

// المرحلة 1: الأحمر (Red)
// دالة مبدئية فارغة: ترجع false دائماً، فيفشل أول اختبار
bool isValidEmail(string email) {
    return false;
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

    cout << "كل الاختبارات نجحت" << endl;
    return 0;
}
