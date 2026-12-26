Подключить `multimedia` в файле проекта с расширением .pro
```c
QT += multimedia
```

Подключить библиотеки `QMediaPlayer` и `QAudioOutput` в .h-файле
```c
#include <QMediaPlayer>
#include <QAudioOutput>
```

Добавить медиаплеер и аудиовыход в класс формы
`QMediaPlayer` — медиаплеер. Его объект может воспроизводить медиафайлы, например mp3, wav или avi. Сам по себе, объект класса QMediaPlayer не умеет проигрывать звук или видео. 
Чтобы это произошло, нужно соединить этот объект с другим объектом, который предназначен для воспроизведения определённого типа медиа.
`QAudioOutput` — аудиовыход. Используется для воспроизведения аудио. Если создать объект этого класса и соединить с объектом `QMediaPlayer`, то `QMediaPlayer` сможет воспроизводить звук. `QAudioOutput` позволяет регулировать параметры звука, например, установить его громкость.
### Audio output
```c
class MainWindow : public QMainWindow {
    // ...
MainWindow::MainWindow(QWidget *parent) {
	// ...
    // Привяжем аудиовыход к медиаплееру.
    player_.setAudioOutput(&audio_output_);
 
   // Установим максимальную громкость.
    audio_output_.setVolume(1.f);
 
    // Поместим файл в медиаплеер. Для этого нужно подключить <QUrl>.
    QString file_name = "C:\\Users\\Ivan\\music\\best_song_ever.mp3";
    player_.setSource(QUrl::fromLocalFile(file_name));
 
    // Воспроизводим песню.
    player_.play();
}
 
private:
    // Создаём два объекта и передаём указатель на форму (this) в их конструктор.
    QMediaPlayer player_{this};
    QAudioOutput audio_output_{this};

    // ...  
};
```
Если вставить команду `play()` в конструктор, файл `best_song_ever.mp3` начнёт воспроизводиться при запуске приложения

### Video output
Аудио воспроизводится через объект `QAudioOutput` в коде, а видео — через `QVideoWidget` в дизайнере

Добавьте `multimediawidgets` в файл проекта
```c
QT += core gui widgets multimedia openglwidgets multimediawidgets
```

Преобразуйте `QWidget`
![[Pasted image 20261217224523.png|593]]
Настройте преобразованный виджет.
воспользуйтесь методом `setVideoOutput` у `QMediaPlayer`
```c
player_.setVideoOutput(ui->video_output);
```

Привяжите видео к плееру и запустите его
```c
player_.setSource(QUrl::fromLocalFile("c:/users/Vasija/video/my_birthday.mov"));
player_.play();
```

настроить звук для видео. Для этого нужно задать видео- и аудиовыход одновременно

**Методы**:
- `int64_t duration()` – получить длительность медиа.
- `void setPosition(int64_t pos)` – установить позицию воспроизведения.
- `void pause()` – поставить на паузу.

>Метод `duration` будет работать только после того, как файл загрузился. Сразу после `setSource` или `play` он будет возвращать неверное значение

**Сигналы**
- `positionChanged(int64_t)` – при воспроизведении изменилась позиция.
- `mediaStatusChanged(QMediaPlayer::MediaStatus)` – изменился статус файла. Этот сигнал срабатывает, например, когда файл полностью загружен.
- `playbackStateChanged(QMediaPlayer::PlaybackState)` – изменилось состояние воспроизведения. Например, проигрывание закончено или поставлена пауза.