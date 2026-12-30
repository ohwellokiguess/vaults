---
parent: "[[C++/OOP/Operator overloading.md]]"
---
операции сравнения по умолчанию определены для таких типов, как строки, пары и векторы.
В этом случае они действуют **лексикографически**, то есть поэлементно.
Например, строки будут сравниваться посимвольно в соответствии с алфавитным порядком.

В парах будут сравниваться соответствующие элементы.
```
auto sportsman_1 = std::pair<int, int>{167, 52};
auto sportsman_2 = std::pair<int, int>{167, 66};

// Первые элементы равны, но 52 меньше 66.
if (sportsman_1 < sportsman_2) {
    std::cout << "Первый спортсмен меньше"s << std::endl;
} 
```

Операции сравнения можно переопределять как внутри класса, так и в виде свободных функций.
Как правило, второй способ предпочтительнее
Основная техническая причина — симметричность неявного преобразования типов
```c
class Number {
public:
    Number(int value) : value_(value) {}

    bool operator<(const Number& other) const {
        return value_ < other.value_;
    }

private:
    int value_;
};

int main() {
	Number a{10};
	Number b{20};
	
	// Левый операнд является объектом, у которого вызывается метод, а правый — аргументом метода
	// a.operator<(b);
	a < b;
	
	a < 20; // Работает
	10 < b; // Ошибка
}
```

В первом случае `20` неявно преобразуется в объект `Number` с помощью конструктора.
Во втором случае левый операнд имеет тип `int`, у которого нет соответствующего метода `operator<()`

преимущество заключается не в физическом расположении определения функции вне класса, а в том, что функция не является его методом и оба операнда передаются ей на равных условиях

### tie
Порой мы сталкиваемся с необходимостью сравнивать более сложные объекты, например структуры, имеющие несколько полей.

```c
struct Person {
    std::string first_name;  // Имя.
    std::string middle_name; // Отчество (среднее имя).
    std::string surname;     // Фамилия.
}; 
```

Нужно выполнять такое сравнение лексикографически, то есть сравнивать поля в определённом порядке: фамилия, имя, отчество.
Чтобы реализовать эту логику, требуется довольно много кода.

```c
bool operator<(const Person& lhs, const Person& rhs) {
    // Если фамилии не равны, возвращаем результат их сравнения.
    if (lhs.surname != rhs.surname) {   
        return lhs.surname < rhs.surname;
    }
    // Если имена не равны, возвращаем результат их сравнения.
    if (lhs.first_name != rhs.first_name) { 
        return lhs.first_name < rhs.first_name; 
    }
    // Возвращаем результат сравнения отчеств.
    return lhs.middle_name < rhs.middle_name;
} 
```

Этого можно избежать, преобразовав нужные поля структуры в единый объект с помощью функции `std::tie` из библиотеки `tuple`.
`std::tie()` создаёт объект типа `std::tuple`, содержащий **ссылки на переданные переменные**.
Сам тип `std::tuple` уже имеет перегруженные операторы сравнения.


```c
#include <tuple>

int a = 10;
int b = 20;

auto result = std::tie(a, b);
```

```c
// Подключаем библиотеку, чтобы использовать tie.
#include <tuple> 

struct Person {

	std::string first_name;  // Имя.
    std::string middle_name; // Отчество (среднее имя).
    std::string surname;     // Фамилия.
    
    auto ListToCompare() const {
        // Возвращает {фамилия, имя, среднее имя}.
        return std::tie(surname, first_name, middle_name); 
    }
};

bool operator<(const Person& lhs, const Person& rhs) {
    // Сравниваем объекты.
    return lhs.ListToCompare() < rhs.ListToCompare();
}

int main() {

	Person person_1("Richard"s, "Phillips"s, "Feynman"s);
	Person person_2("John"s, "Archibald"s, "Wheeler"s);
	
	if (person_1 < person_2) {
	    std::cout << "Первое имя идёт раньше"s;
	} 
}
```

### Spaceship

Достаточно переопределить только её, и компилятор автоматически выведет все остальные (`<`, `<=`, `>`, `>=`)
Операции равенства (`==` и `!=`) всё равно нужно определять отдельно, однако в C++20 достаточно написать только одну из них
```
auto operator<=>(const VectorInt& lhs, const VectorInt& rhs) {
    return lhs.GetLength() <=> rhs.GetLength();
}

auto operator==(const VectorInt& lhs, const VectorInt& rhs) {
    return lhs.GetLength() == rhs.GetLength();
}
// ...

VectorInt v1({1, 2});
VectorInt v2({0, 0, 0});

std::cout << "v1 больше? - "s << (v1 > v2 ? "да"s : "нет"s) << std::endl; // Нет.
std::cout << "v2 больше? - "s << (v1 < v2 ? "да"s : "нет"s) << std::endl; // Да.

// Операция == работает.
std::cout << "v1 и v2 равны? - "s << (v1 == v2 ? "да"s : "нет"s) << std::endl; // Нет.

// И операция != тоже.
std::cout << "v1 и v2 не равны? - " << (v1 != v2 ? "да" : "нет") << std::endl; // Да.
}
```

### Разные виды
Для `std::string` переопределить сравнение нельзя.
Одним из вариантов решения проблемы может быть создание собственного класса `String`

В таком формате для строк будет действовать заданное правило сравнения без учёта регистра.

```
class String {
public:
    String(std::string data = ""s): data_(data) {}
  
    // Переводит строку в нижний регистр.
    std::string ToLower() const { 
        std::string result = data_;
        for (char& ch : result) {
            ch = tolower(ch);
        }
        return result; 
    }
private:
    std::string data_;
};

// Перегрузка сравнения для String.
bool operator==(const String& lhs, const String& rhs) {
    return lhs.ToLower() == rhs.ToLower();
}
```