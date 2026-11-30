#include <iostream>
#include <string>
using namespace std;

// المرحلة 2: الأخضر (Green)
// أبسط كود يمر على الحروف ويجتاز الاختبارات الخمسة
bool isValidEmail(string email) {
    int length = email.length();   // طول النص
    int atPosition = -1;           // مكان @ (-1 تعني لم نجدها بعد)
    bool hasDotAfterAt = false;    // هل جاءت نقطة بعد @؟

    for (int i = 0; i < length; i++) {
        // أي مسافة تجعل البريد غير صحيح
        if (email[i] == ' ') {
            return false;
        }
        // نحفظ مكان @
        if (email[i] == '@') {
            atPosition = i;
        }
        // نقطة جاءت بعد @
        if (email[i] == '.' && atPosition != -1) {
            hasDotAfterAt = true;
        }
    }

    // إذا لم توجد @ فالبريد خاطئ
    if (atPosition == -1) {
        return false;
    }

    return hasDotAfterAt;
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
