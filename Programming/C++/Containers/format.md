---
parent: "[[C++/Containers/string.md]]"
---
```c
// В современных компиляторах доступно:
std::cout << std::format("Сегодня {}.{}.{}! {} {}.\n", day, month, year, name, surname);
                         
// В самых современных (со стандартом C++23):
std::print("Сегодня {}.{}.{}! {} {}.\n", day, month, year, name, surname);
```