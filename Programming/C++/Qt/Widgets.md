### setText
Устанавливает заданный текст в виджет
```c
void MainWindow::on_btn_hello_clicked() {

    ui->lbl_greetings->setText("Button pressed!");
}
```

### setFixedSize
Задаёт виджету размер
```c
setFixedSize(int w, int h)
```