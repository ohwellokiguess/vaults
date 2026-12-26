### QTime
Задаёт текущее время в течение суток с точностью до миллисекунды. Он состоит из четырёх компонентов: часов, минут, секунд и миллисекунд
#### currentTime
возвращает текущее время

### QDate
Задаёт дату и состоит из трёх компонентов: года, месяца, дня
#### currentDate
возвращает текущую дату

### QDateTime
Состоит из времени типа `QTime` и даты типа `QDate`, поэтому может задавать дату и время одновременно
#### currentDateTime
```c
#include <QDateTime>

// ...

QDateTime now = QDateTime::currentDateTime();

// Извлекаем время из QDateTime.
QTime time = now.time();
// Используем toString для преобразования времени в строку.
lbl_time.setText(QString("Текущее время %1").arg(time.toString()));

// Извлекаем дату из QDateTime.
QDate date = now.date();
// Используем toString для преобразования даты в строку.
lbl_date.setText(QString("Текущая дата %1").arg(date.toString()));
```

Ошибка возникнет, если между вызовом функции `QTime::currentTime` и `QDate::currentDate` произошла смена даты.
Например, программа работала 14 февраля в 23:59:59. Вы получили время — 23:59:59.
Затем вы вызвали `QDate::currentDate`, но дата уже успела смениться.
Склеив время и дату, вы получите значение 15 февраля 23:59:59, хотя на самом деле дата 15 февраля 00:00:00.
Ошибка составила почти сутки

### add
```c
// Строим объект, содержащий 0 часов 0 минут 0 секунд.
QTime zero{0,0,0};

// Прибавляем 10000 секунд.
QTime seconds = zero.addSecs(10000);

// Используем toString для преобразования времени в строку.
lbl_info1.setText(QString("В 10000 секунд — %1 часов, %2 минут, %3 секунд")
      .arg(seconds.hours())
      .arg(seconds.minutes())
      .arg(seconds.seconds())
);

QDateTime now = QDateTime::currentDateTime();
auto tomorrow = now.addDays(1);
lbl_info1.setText(QString("Завтра будет %1").arg(tomorrow.date().toString()));
```

Можно вычислить разницу между двумя моментами времени. Для этого их вычитают.
```c
QDateTime before = QDateTime::currentDateTime();
DoJob();
QDateTime after = QDateTime::currentDateTime();

// Вычитаем два момента времени.
auto elapsed = after - before;

// Полученный объект имеет метод count(), возвращающий
// количество миллисекунд.
lbl_info.setText(QString("Прошло %1 миллисекунд").arg(elapsed.count()));
```
