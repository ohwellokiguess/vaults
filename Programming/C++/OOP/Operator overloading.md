Все операции могут быть перегружены, за исключением четырёх:

- доступа к элементу области видимости (`::`),
- доступа к полю класса (`.`),
- тернарной (`?:`),
- доступа к полю класса через указатель (`.*`).

```c
struct Vector2I {
    int x;
    int y;

    // Переопределяем операции +, * и -.
    Vector2I operator+(const Vector2I &other) const {
        return {x + other.x, y + other.y};
    }

    Vector2I operator*(const Vector2I &other) const {
        return {x * other.x, y * other.y};
    }

    Vector2I operator-(const int value) const { 
        return {x - value, y - value};
    }
};

int main() {
    using namespace std;

    Vector2I a{1, 4};
    Vector2I b{2, 2};
    Vector2I c{3, 6};

    // Используем переопределённые операции.
    auto x = a + b * (c - 1);
}
```

### Свободные функции
Перегрузка операции с использованием метода класса требует использования экземпляра класса в качестве первого аргумента
```c
// Экземпляр класса.
Vector2I c{3, 6};

// Запись через использование операции.
с - 1;

// Запись через явный вызов метода.
c.operator-(1);
```

Иногда мы хотим использовать оператор для другого типа с использованием нашего класса в качестве второго операнда
```c
// Экземпляр класса.
Vector2I c{3, 6};

// Запись через использование оператора.
1 - с;

// Запись через явный вызов функции.
operator-(1, с);
```

Такой подход предполагает использование вызова перегруженной операции с помощью **свободной функции**

Свободные функции удобнее использовать для бинарных операций, поскольку они могут быть симметричными.
Если операция `x @ y` работает, то операция `y @ x` также должна работать для всех соответствующих типов
```c
using namespace std::literals;

using Vector2I = std::pair<int, int>;

std::string operator+(const std::string &str, const Vector2I &vec) {
    return {str + "{"s + std::to_string(vec.first) + ", "s +
            std::to_string(vec.second) + "}"s};
}

std::string operator+(const Vector2I &vec, const std::string &str) {
    return {"{"s + std::to_string(vec.first) + ", "s +
            std::to_string(vec.second) + "}"s + str};
}
```

Если бы потребовалось использовать функцию-член для перегрузки операции сложения `string` и `Vector2I`, пришлось бы добавлять метод в класс `std::string`, что сделать невозможно