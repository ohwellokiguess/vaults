Чтобы выполнить операцию рисования, мы создали рисователь — объект класса `QPainter`.
В конструктор передали форму — то есть виджет, на котором выполняется рисование

Любая фигура, которую рисует пользователь, определяется двумя основными параметрами: **кистью** и **пером**. Кисть отвечает за заливку, перо — за обводку. Они могут иметь разный стиль, цвет, толщину. Могут рисовать не постоянным цветом, а градиентом или даже произвольным изображением. Линия обводки может быть пунктирной, иметь различную толщину и стиль стыков

### Рисование прямоугольника
Прямоугольник мы нарисовали командой `painter.drawRect(100, 100, 50, 50)`. В ней задали вершину прямоугольника (x 100, y 100) и его размеры (ширина 50, высота 50).
```c
#include <QPainter>

class MainWindow : public QMainWindow {
    // ...
    void paintEvent(QPaintEvent*) {
        // Создаём рисователь — объект типа QPainter.    
        QPainter painter(this);
        
        // Выбираем чёрную кисть.
        painter.setBrush(Qt::black);
        painter.setPen(Qt::NoPen);
        
        // Рисуем прямоугольник.
        painter.drawRect(100, 100, 50, 50);
    }
}
```

### Шахматная доска
#### Поле
```c
// Также вынесем метод в .cpp-файл.
void MainWindow::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setPen(Qt::NoPen);

    // Ширина ячейки.
    constexpr int cell_w = 50;
    // Высота ячейки.
    constexpr int cell_h = 50;
    
    // Размеры доски.
    constexpr int board_width = 8;
    constexpr int board_height = 8;
    
    // Отступы доски от края. Для центровки
    // делим пополам разность размеров окна и доски.
    int x_offset = (width() - board_width * cell_w) / 2;
    int y_offset = (height() - board_height * cell_h) / 2;

    for(int i : std::views::iota(0, board_width)) {
        for(int j : std::views::iota(0, board_height)) {
            bool is_black = (i + j) % 2 != 0;
            if (is_black) {
                painter.setBrush(Qt::black);
            } else {
                painter.setBrush(Qt::white);
            }
            // Не используем магические числа.
            painter.drawRect(
                x_offset + i * cell_w,  
                y_offset + j * cell_h, 
                cell_w, cell_h );
        }
    }
}
```

#### Обводка
```c
// Создаём перо синего цвета (англ. blue) — объект класса QPen.
QPen border_pen{Qt::blue};

// Задаём толщину линии — 2 пикселя.
border_pen.setWidth(2);

// Задаём стиль соединений – скругления.
border_pen.setJoinStyle(Qt::RoundJoin);

// Устанавливаем перо в рисователь.
painter.setPen(border_pen);

// Убираем кисть.
painter.setBrush(Qt::NoBrush);

// Рисуем большой прямоугольник.
painter.drawRect(x_offset, y_offset, 
    cell_w * board_width, cell_h * board_height);
```

#### Координаты
```c
QFont font;
font.setPixelSize(20);
font.setBold(true);
painter.setFont(font);
```

Рисовать текст можно методом `drawText`
- координаты прямоугольника,
- флаги,
- сам текст.

Флаги позволяют регулировать положение текста.`Qt::AlignHCenter` центрирует его по горизонтали в прямоугольнике, а `Qt::AlignVCenter` — по вертикали.
```c
constexpr int box_size = 30;
    
for(int i : std::views::iota(0, board_width)) {
    // Прибавляя число к букве A, получим следующие
    // по порядку буквы: B, C, D, ...
    QChar letter = char('A' + i);
    painter.drawText(
        // Координаты прямоугольника.
        // Используем прямоугольник рядом с клеткой доски,
        // но выходящий за её пределы на расстояние box_size.
        x_offset + i * cell_w, 
        y_offset + board_height * cell_h, 
        cell_w, 
        box_size,
        // Флаги – поместить текст в центр.
        Qt::AlignHCenter | Qt::AlignVCenter, 
        // Сам текст.
        QString(letter)
    );
}
```

```c
for(int j : std::views::iota(0, board_height)) {
    QChar letter = char('8' - j);
    painter.drawText(x_offset - box_size, 
                     y_offset + j * cell_h, 
                     box_size, 
                     cell_h, 
                     Qt::AlignHCenter | Qt::AlignVCenter, 
                     QString(letter));
}
```

Чтобы в Qt использовать поворот, нужно применить **преобразование** в рисователе.
Преобразование действует сразу на всё, что вы рисуете: так можно менять масштаб, положение или искажать геометрию рисунка, не меняя код рисования.
Мы применим поворот на 180 градусов относительно центра рисунка
```c
// Метод save сохраняет текущее состояние.
// Когда преобразования больше не будут нужны, мы вызовем restore().
painter.save();
painter.translate(width() / 2, height() / 2);
painter.rotate(180);
painter.translate(-width() / 2, -height() / 2);
```