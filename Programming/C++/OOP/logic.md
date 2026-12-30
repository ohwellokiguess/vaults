---
parent: "[[C++/OOP/Operator overloading.md]]"
---
Мы можем использовать логическое И (`&&`) для нахождения общей части двух диапазонов
```
class Interval {
// ...
    Interval operator&&(const Interval& other) {
        int new_start = std::max(start_, other.start_);
        int new_end = std::min(end_, other.end_);
        
        if (new_start <= new_end) {
            return Interval(new_start, new_end);
        }
        return Interval();
    }
private:
    int start_, end_;
};
// ...

	Interval inter = Interval(2, 6) && Interval(4, 19); // [4, 6].
```

при выполнении логических операций в C++ используются **ленивые вычисления**: если посчитанная часть выражения позволяет предсказать результат, остальные части не вычисляются.
Перегруженные логические операции работают без этой оптимизации: выражения всегда будут рассчитываться целиком.