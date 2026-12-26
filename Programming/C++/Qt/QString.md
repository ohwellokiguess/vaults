### toStdString
```c
QString name = "Иван";
QString surname = "Иванов";
std::string welcome_text = QString("Здравствуйте, %1 %2!").arg(name).arg(surname).toStdString();
```
```c
```
### formating
В `QString` встраиваются плейсхолдеры вида `%1`, `%2` и так далее. Затем с помощью метода `arg` они заменяются на заданное значение.
```c
QString result = "Сегодня %1.%2.%3! %4 %5.";

// По очереди подставляем аргументы:
QString formatted = result.arg(day).arg(month).arg(year).arg(name).arg(surname);

lbl_awesome.setText(formatted);
```

Дату мы привыкли видеть определённого формата: `11.06`, а не `11.6`. Чтобы получить такой формат, нужно дополнить параметр нулём с левой стороны до двух символов
```c
QString result = "Сегодня %1.%2.%3! %4 %5.";

// Передаём в arg такие параметры: 
//  - само число;
//  - желаемая длина (2 символа);
//  - система счисления (десятичная система);
//  - символ, которым хотим дополнить (ноль).
QString formatted = result
      .arg(day, 2, 10, QChar('0'))
      .arg(month, 2, 10, QChar('0'))
      .arg(year).arg(name).arg(surname);

lbl_awesome.setText(formatted);
```

Метод `arg` применяется только к `QString` и не применим к `std::string`. 
Чаще всего исходная строка задаётся литералом, который имеет тип `const char*`. 
Чтобы применить `arg`, преобразуем литерал в `QString`
```c
QString name = "Иван";
QString surname = "Иванов";
ui->lbl_welcome_text->setText(QString("Здравствуйте, %1 %2!").arg(name).arg(surname));
```

### to/from std::string
#### to
**toStdString**
```c
QString qstr = "Hello";

std::string str = qstr.toStdString();
```
#### from
**QString::fromStdString(str)**
```c
std::string str = "hello";

QString qstr = QString::fromStdString(str);
```