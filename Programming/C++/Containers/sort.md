---
parent: "[[C++/Containers/vector.md]]"
---
Для сортировки векторов существует функция `sort`, которая работает, если элементы поддерживают операцию `<`.
При этом используются методы `begin` и `end`, означающие сортировку от начала и до конца

```
// Подключаем для сортировки.
#include <algorithm> 

// ...
// Перегрузка для Point.
bool operator<(const Point& lhs, const Point& rhs) {
    if (lhs.x != rhs.x) { 
        return lhs.x < rhs.x; 
    }
    return lhs.y < rhs.y;
}

int main() {
    std::vector<Point> points{{4, 5}, {5, 7}, {4, 0}, {5, 0}};
    std::sort(points.begin(), points.end()); // Сортируем вектор.
  
    // Печатаем вектор. Результат: (4, 0) (4, 5) (5, 0) (5, 7).
    for (auto point : points) {
        std::cout << "("s << point.x << ", "s << point.y << ") "s;
    }
}
```