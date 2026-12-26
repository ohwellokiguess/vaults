чтобы у функций не возникало циклической зависимости можно создать булево поле
```c
void MainWindow::on_le_c_textChanged(const QString &str) {
    // Если значение true, значит, его установил другой слот.
    if (editing_now_) {
        return;
    }

    double new_val = str.toDouble() * 9 / 5 + 32;

    // Устанавливаем true, чтобы другой слот ничего не делал.
    editing_now_ = true;
    ui->le_f->setText(QString::number(new_val));

    // Устанавливаем обратно false.
    editing_now_ = false;
}

void MainWindow::on_le_f_textChanged(const QString &str) {
    // Если значение true, значит, его установил другой слот.
    if (editing_now_) {
        return;
    }

    double new_val = (str.toDouble() - 32) * 5 / 9;

    // Устанавливаем true, чтобы другой слот ничего не делал.
    editing_now_ = true;
    ui->le_c->setText(QString::number(new_val));

    // Устанавливаем обратно false.
    editing_now_ = false;
}
```