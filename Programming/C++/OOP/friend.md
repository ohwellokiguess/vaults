### Дружественные функции
У свободной функции есть особенность — она не имеет доступа к приватным членам класса

```c
#include <iostream>

using namespace std::literals;

class Vector2I {
public:
    Vector2I(int x, int y) : x_{x}, y_{y} {};
  
private:
    int x_;
    int y_;
};

std::string operator+(const std::string &str, const Vector2I &value) {
    // Ошибка: нет доступа к приватным членам x_ и y_ класса Vector2I.
    return {str + "{"s + std::to_string(value.x_) + ", "s +
            std::to_string(value.y_) + "}"s};
}

std::string operator+(const Vector2I &value, const std::string &str) {
    // Ошибка: нет доступа к приватным членам x_ и y_ класса Vector2I.
    return {"{"s + std::to_string(value.x_) + ", "s + std::to_string(value.y_) +
            "}"s + str};
}
```

Для решения этой проблемы в языке предусмотрено ключевое слово `friend`.
Оно позволяет сообщить, что некоторая функция имеет доступ к приватным членам класса.
Функция декларируется через `friend` внутри класса, но считается не членом класса, а свободной функцией.
```c
#include <iostream>

using namespace std::literals;

class Vector2I {
    int x_;
    int y_;

    // Хотя мы объявляем operator внутри класса, из-за friend это свободная функция, а не метод.
    friend std::string operator+(const std::string &str, const Vector2I &value);
    friend std::string operator+(const Vector2I &value, const std::string &str);

public:
    Vector2I(int x, int y) : x_{x}, y_{y} {};
};

std::string operator+(const std::string &str, const Vector2I &value) {
    // Эта функция — друг класса Vector2I, она может обращаться к приватным членам.
    return {str + "{"s + std::to_string(value.x_) + ", "s +
            std::to_string(value.y_) + "}"s};
}

std::string operator+(const Vector2I &value, const std::string &str) {
    // Эта функция также дружит с Vector2I.
    return {"{"s + std::to_string(value.x_) + ", "s + std::to_string(value.y_) +
            "}"s + str};
}
```