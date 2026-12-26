---
parent: "[[C++/Libraries/utility.md]]"
---
Шаблон `pair` позволяет хранить два значения в одном объекте. Он похож на структуру с двумя полями
 ```c
 // Подключим utility, чтобы использовать pair.
#include <utility>
#include <iostream>

int main() {
    std::pair<std::string, int> person2{"Alexey"s, 20};
    
    std::cout << person2.first << std::endl;
    std::cout << person2.second << std::endl;
}
 ```
 
Один из сценариев использования — возможность возвращать из функции сразу два значения
 ```c
#include <algorithm>
#include <iostream>
#include <utility>

using namespace std::literals;

// Определим пару.
auto GetCount(char lookup_ch, std::string str) {
    return std::pair{lookup_ch, std::count(str.begin(), str.end(), lookup_ch)};
}

int main() {
    auto [first, second] = GetCount('c', "Here exactly 3 chars 'c'!"s);

    // Выведем элементы пары.
    std::cout << first << " "s << second << std::endl;
}
 ```
### Лексикографическое сравнение
Для пар определены операции сравнения. Например, `pair("ann"s, 15) < pair("bob"s, 42)`.
Сравнение ориентируется на первые элементы пары.
Так, например, `pair("ann"s, 100000) < pair("bob"s, 1)`, несмотря на то что 100000 > 1, а `pair("bob"s, 1) > pair("ann"s, 100000)`.
Вторые элементы принимаются во внимание, только если первые элементы равны: `pair("ann"s, 100000) > pair("ann"s, 1)`, `pair("ann"s, 15) < pair("ann"s, 10000)`

Поскольку для пар есть операции сравнения, есть смысл говорить о сортировке вектора пар. Например, так можно проверить отсортирован ли вектор
 ```c
#include <iostream>
#include <utility>
#include <vector>

// Функция принимает вектор пар по константной ссылке.
bool IsSorted(const std::vector<std::pair<int,int>>& pairs) {
    for (auto i{1}; i < pairs.size(); i++) {
        if (pairs[i - 1] > pairs[i]) {
            return false;
        }
    }
    return true;
}
 ```
>Пары могут содержать любые типы — не только примитивные
 ```c
// Функция разделит числа на чётные и нечётные и вернёт два вектора 
// в виде пары.
pair<vector<int>, vector<int>> SplitIntoEvenAndOdd(vector<int> numbers) {
    vector<int> even, odd;
    for (int i : numbers) {
        if (i % 2 == 0) {
            even.push_back(i);
        } else {
            odd.push_back(i);
        }
    }
    return {even, odd};
}
 ```
  ```c

  ```