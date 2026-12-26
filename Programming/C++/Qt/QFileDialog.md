- Программа вызывает один из статических методов класса `QFileDialog`, передавая определённые настройки.
- Метод открывает окно и показывает пользователю.
- Пользователь делает выбор, и метод заканчивается.

#### getOpenFileName
Если ваша задача — выбрать один файл, стоит применить метод `getOpenFileName`
Возвращает путь до файла
```c
// Подключим заголовочный файл.
#include <QFileDialog>
...
// Первый параметр — ссылка на родительский виджет, указывайте this, чтобы заблокировать окно на время показа диалога.
// Второй параметр — заголовок окна.
// Третий параметр — директория, открытая по умолчанию.
// Четвёртый параметр — фильтр файлов (для мелодий укажем расширения .wav и .mp3).
QString fileName = QFileDialog::getOpenFileName(this, QString("Открыть файл"), QDir::currentPath(), "*.wav;*.mp3");
```

#### getOpenFileNames
Можно разрешить пользователю выбрать сразу несколько существующих файлов.
Для этого есть функция `getOpenFileNames`, которая принимает аналогичные параметры
Но возвращаемое значение имеет другой тип — `QStringList`
 ```c
 QStringList files = QFileDialog::getOpenFileNames(this, QString("Выберите один или более файлов"), QDir::currentPath(), "*.wav;*.mp3");
 ```

#### getSaveFileName
В диалоговом окне сохранения пользователь может выбрать и существующий файл. И если это произойдёт, то система попросит подтвердить перезапись.
 ```c
 QString fileName = QFileDialog::getSaveFileName(this, QString("Сохранить файл"), QDir::currentPath(), "*.wav;*.mp3");
 ```
#### getExistingDirectory
Чтобы запросить выбор каталога, примените функцию `getExistingDirectory`.
Вместо маски файлов укажите специальные флаги, которые рекомендуются при выборе папки: `QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks`

Функция вернёт выбранный путь до директории
 ```c
 QString dir = QFileDialog::getExistingDirectory(this, QString("Открыть папку"), QDir::currentPath(), QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
 ```

#### Пример
 ```c
 void MainWindow::on_pb_choose_melody_clicked() {
    // Запустим диалог по выбору файла.
    QString fileName = QFileDialog::getOpenFileName(this,
                                QString::fromUtf8("Открыть файл"),
                                QDir::currentPath(),
                                "*.wav;*.mp3");
    // Проверим, был ли выбран файл.
    if(fileName.isEmpty()) {
        return;
    }
    
    // Если да, то выведем путь к нему в надпись.
    ui->lbl_melody->setText(fileName);
}
 ```