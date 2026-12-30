Ключевое слово `explicit` применяется в C++ к двум основным видам функций:
- Конструкторам.
- Операторам преобразования типов.

В обоих случаях оно ограничивает возможность **неявного преобразования типов**.

### Constructor

```
class Counter {
public:
    explicit Counter(int value) : value_(value) {}

private:
    int value_;
};
```

Без `explicit` компилятор мог бы неявно преобразовать `int` в `Counter`.
```
Counter a(10);  // Допустимо
Counter b{10};  // Допустимо
Counter c = 10; // Ошибка
```

С `explicit` необходимо явно указать создание объекта:
```
Counter c = Counter(10); // Допустимо
```

### Conversion operator
Оператор преобразования позволяет преобразовать объект пользовательского типа в другой тип.

```
class Counter {
public:
    Counter(int value) : value_(value) {}

    explicit operator int() const {
        return value_;
    }

private:
    int value_;
};
```

Здесь `explicit` запрещает неявное преобразование `Counter` в `int`
```
Counter counter{10};

int a = counter;                   // Ошибка
int b = static_cast<int>(counter); // Допустимо
int c(counter);                    // Допустимо
```

| Объявление                       | Направление преобразования |
| -------------------------------- | -------------------------- |
| `explicit Counter(int value)`    | `int` → `Counter`          |
| `explicit operator int() const`  | `Counter` → `int`          |
| `explicit operator bool() const` | `Counter` → `bool`         |

### explicit operator bool
У `std::istream` через базовый класс предусмотрен оператор преобразования:
```
explicit operator bool() const;
```

Несмотря на наличие `explicit`, допустим следующий код:
```
if (std::cin) {
    // Поток не находится в состоянии ошибки
}
```

Это связано с тем, что условия допускают **контекстное преобразование** в `bool`, которое учитывает и явный оператор преобразования.
```
bool a = std::cin;                    // Ошибка
bool b = static_cast<bool>(std::cin); // Допустимо

if (std::cin) {}                     // Допустимо
while (std::cin) {}                  // Допустимо
```