---
parent: "[[C++/Qt/Widgets.md]]"
---
#### AddItems
```c
void addItems(const QStringList &texts)
```
добавляет список строк значений в `QComboBox`


#### AddItem
```c
void addItem(const QString &text, const QVariant &userData = QVariant())

void addItem(const QIcon &icon, const QString &text, const QVariant &userData = QVariant())
```
`text` отвечает за надпись
`icon` позволяет добавить иконку рядом с надписью
`userData` — произвольные данные, которые программист зачем-то решил хранить прямо в графическом элементе

```c
// Перед добавлением новых элементов удалим все старые.
ui->cb_files->clear();
for (const QString& file : QDir(dir_name).entryList()) {
    ui->cb_files->addItem(file);
}
```

`QVariant` — специальный тип, который позволяет хранить в себе значения встроенных типов и большинства типов Qt.
Также `QVariant` хранит в себе значение, название и идентификатор типа

#### currentIndex
возвращает порядковый номер выбранного элемента. Если список пуст либо не выбран ни один элемент, то значение свойства `currentIndex` будет равно `-1`
```c
void QComboBox::currentIndexChanged(int index)
```
Этот сигнал генерируется:
- когда пользователь изменил текущий элемент выпадающего списка;
- когда текущий элемент изменился программно — через вызов `setCurrentIndex(value)`.
#### activated
Если есть необходимость реагировать на любой выбор элемента в `QComboBox`
```c
void QComboBox::activated(int index)
```
Этот сигнал не генерируется, если в программе где-то вызвали метод `setCurrentIndex(value)`