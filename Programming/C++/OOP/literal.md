---
parent: "[[C++/OOP/Operator overloading.md]]"
---
Литерал — это константа, записанная в коде.

- целочисленные (например, -42, 55UL, 0x1f);
- с плавающей точкой (например, 3.14, -1.e-15);
- строковые (например, `"Hello, Oleg"`);
- символьные (например, `'a'`, `'\0'`).

Ещё есть **пользовательские** литералы. В этом случае к стандартному литералу добавляется суффикс.

так можно получить строку типа `std::string`: 
	`"Hello, Oleg"s` (суффикс `s`).

так — 15 миллисекунд: 
	`15ms` (суффикс `ms`).

Для использования этих литералов нужно написать `using namespace std::literals`.
Можно создавать собственные пользовательские литералы, определяя новые суффиксы.
Но есть одно требование — они должны начинаться с подчёркивания `_`.
```
// Литерал для задания килобайтов.
unsigned long long operator"" _Kb(unsigned long long x) { return x * 1024; }

// Литерал для задания мегабайтов.
unsigned long long operator"" _Mb(unsigned long long x) { return x * 1024 * 1024; }

// Литерал, обращающий строку.
std::string operator"" _Rev(const char* ptr, size_t size) {
    std::string str(ptr, size);
    std::reverse(str.begin(), str.end());
    return str;
}

int main() {
    // 10 килобайт.
    std::cout << 10_Kb << std::endl; // 10 * 1024 = 10240.

    // Сколько килобайт в 500 мегабайтах:
    std::cout << (500_Mb / 1_Kb) << std::endl; // 512000.
    
    std::cout << "telefon"_Rev << std::endl; // nofelet.
}
```