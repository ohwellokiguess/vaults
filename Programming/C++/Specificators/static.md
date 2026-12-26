**Локальная статическая переменная** — это переменная, которая расположена внутри функции (и поэтому она считается локальной), но объект внутри переменной не пересоздаётся при каждом вызове. Такая переменная инициализируется при первом вызове функции и сохраняет своё значение до конца программы.
```c
QString GetAnimalForEastCalendar(int year) {
    // Используем static-переменную. Это значит, что
    // при любом вызове в ней будет один и тот же объект.
    static const std::vector<QString> years = {
        QStringLiteral("Обезьяны"), QStringLiteral("Петуха"),
        QStringLiteral("Собаки"),   QStringLiteral("Свиньи"),
        QStringLiteral("Крысы"),    QStringLiteral("Быка"),
        QStringLiteral("Тигра"),    QStringLiteral("Кролика"),
        QStringLiteral("Дракона"),  QStringLiteral("Змеи"),
        QStringLiteral("Лошади"),   QStringLiteral("Овцы"),
    };
    assert(year > 0);
    return years[year % 12];
}
```

>если изменить объект, он может испортиться при следующем вызове. Поэтому важно использовать `const`

Иногда изменяемые `static`-переменные могут быть полезны. Вот пример функции, которая считает свои вызовы
```c
int CountCalls() {
    static int cur_count = 0;
    return ++cur_count;
}

int main() {
    cout << CountCalls() << endl; // 1.
    cout << CountCalls() << endl; // 2.
    cout << CountCalls() << endl; // 3.
}
```