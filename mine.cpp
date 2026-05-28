+#include <fstream>
#include <iostream>
#include <vector>
#include <string>

struct GreetingEntry {
    std::string name;
    std::string message;
};

int main() {
    std::vector<GreetingEntry> greetings = {
        {"علي هاني عبد", u8R"(علي الغالي كل عام وأنت بخير بمناسبة عيد الأضحى! نسأل الله أن يعيده عليك وعلى أهلك باليمن والبركات وأن يحقق لك كل أمانيك.)"},
        {"احمد", u8R"(يا احمد عيد أضحى مبارك! جعله الله عيد فرح وصحة وسعادة وأسعد قلبك وحقق لك كل ما تتمنى.)"},
        {"حسين", u8R"(حسين العزيز تقبل الله منا ومنك صالح الأعمال. عيد أضحى مبارك وأدام عليك الفرح والسلام والعافية.)"},
        {"فاطمة", u8R"(فاطمة الغالية كل عام وأنت بخير في عيد الأضحى. أسأل الله أن يملأ أيامك بالسرور ويجعل هذا العيد بداية لكل خير.)"},
        {"زينب", u8R"(زينب الغالية عيد أضحى مبارك وكل عام وأنت بألف خير. أتمنى لك أياما مليئة بالحب والسعادة والنجاح.)"}
    };

    // اختبار: تعليق تجريبي لإثبات عمل المراقب - لا يؤثر على المخرجات
    // watch-test

    std::ofstream jsFile("mine.js", std::ios::binary);
    if (!jsFile) {
        std::cerr << "خطأ: لم أتمكن من فتح الملف mine.js للكتابة." << std::endl;
        return 1;
    }

    jsFile << "const greetings = {\n";

    for (size_t i = 0; i < greetings.size(); ++i) {
        const auto &entry = greetings[i];
        jsFile << "  '" << entry.name << "': `";
        jsFile << entry.message;
        jsFile << '`';
        if (i + 1 < greetings.size()) {
            jsFile << ",\n";
        }
    }

    jsFile << "\n};\n\n";
    jsFile << "const guestNameInput = document.getElementById('guestName');\n";
    jsFile << "const loginButton = document.getElementById('loginButton');\n";
    jsFile << "const resultCard = document.getElementById('resultCard');\n";
    jsFile << "const resultTitle = document.getElementById('resultTitle');\n";
    jsFile << "const resultText = document.getElementById('resultText');\n\n";
    jsFile << "function showResult(name, message) {\n";
    jsFile << "  if (message) {\n";
    jsFile << "    resultTitle.textContent = `معايدة خاصة لـ ${name}`;\n";
    jsFile << "    resultText.textContent = message;\n";
    jsFile << "    resultCard.classList.add('show');\n";
    jsFile << "  } else {\n";
    jsFile << "    resultTitle.textContent = 'عذرا';\n";
    jsFile << "    resultText.textContent = 'الاسم غير موجود في قاعدة البيانات. الرجاء اختيار اسم صحيح.';\n";
    jsFile << "    resultCard.classList.add('show');\n";
    jsFile << "  }\n";
    jsFile << "}\n\n";
    jsFile << "function handleLogin() {\n";
    jsFile << "  const name = guestNameInput.value.trim();\n";
    jsFile << "  if (!name) {\n";
    jsFile << "    resultTitle.textContent = 'من فضلك اكتب اسما';\n";
    jsFile << "    resultText.textContent = 'ادخل اسما ثم اضغط عرض المعايدة.';\n";
    jsFile << "    resultCard.classList.add('show');\n";
    jsFile << "    return;\n";
    jsFile << "  }\n\n";
    jsFile << "  const greeting = greetings[name];\n";
    jsFile << "  showResult(name, greeting);\n";
    jsFile << "}\n\n";
    jsFile << "loginButton.addEventListener('click', handleLogin);\n";
    jsFile << "guestNameInput.addEventListener('keypress', event => {\n";
    jsFile << "  if (event.key === 'Enter') {\n";
    jsFile << "    event.preventDefault();\n";
    jsFile << "    handleLogin();\n";
    jsFile << "  }\n";
    jsFile << "});\n";

    jsFile.close();

    std::cout << "تم إنشاء ملف mine.js من خلال C++. الآن يمكنك تعديل أسماء المعايدات داخل mine.cpp ثم إعادة تشغيل البرنامج." << std::endl;
    return 0;
}
