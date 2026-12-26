#### Конструктор класса
```c
ImageWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::ImageWimdow) {
    
    ui->setupUi(this);
    
    // Сохранение абсолютного пути в переменную
    QString absolute_path_file = "E:/Folder/Subfolder/file";

    // Сохранение пути через файл ресурсов
    QString image_path = ":/images/images/i-love-qt.png";
    
	SetPixmap(ui->lbl_pixmap, image_path);
}

```

#### Метод установки изображения в label
```c
void SetPixmap(QLabel *label_pix, const QString path) {
	// Создание объекта для хранения изображения
    QPixmap pix{path};

    // Убедимся, что изображение загрузилось.
    Q_ASSERT(!pix.isNull());

	// Установка изображения в label методом setPixmap
    label_pix->setPixmap(pix);
}
```

#### Метод выравнивания label и main window
```c
void FitToImage(QLabel *label) {
	// Перемещение в левый верхний угол
    label->move(0, 0);
    
    // Получение объекта pixmap из label
    QPixmap pixmap = label->pixmap();
    
    // Подгон размеров main window и label под изображение
    setFixedSize(pixmap.width(), pixmap.height());
    label->setFixedSize(pixmap.width(), pixmap.height());
}
```

#### События
Qt реагирует на действия пользователя двумя способами. Один — сигналы и слоты. Другой — события.
Например, существует событие `resizeEvent` — изменение размеров окна. 
Чтобы реагировать на это событие, нужно определить в классе окна метод `void resizeEvent(QResizeEvent* event)`. 
Он определяется как обычный метод, но при декларации добавляется слово `override`

```c
private:
    void resizeEvent(QResizeEvent* event) override;
```

Класс `MainWindow` имеет базовый класс `QMainWindow`. Это значит, что в нём доступно всё, что есть в `QMainWindow`, в том числе метод `resizeEvent`.
Слово `override` показывает, что мы заменяем метод базового класса своим методом.
Оно нужно, чтобы компилятор проверил, что мы нигде не ошиблись, и метод базового класса действительно заменился

Как только пользователь изменит размер формы, вызовется метод `resizeEvent`. В единственный параметр `event` будет передан указатель на объект события