#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    connect(ui->pb_mem_recall, &QPushButton::clicked, this, &MainWindow::onPb_mem_recallClicked);
    connect(ui->pb_mem_clear, &QPushButton::clicked, this, &MainWindow::onPb_mem_clearClicked);
    connect(ui->pb_mem_save, &QPushButton::clicked, this, &MainWindow::onPb_mem_saveClicked);
    connect(ui->pb_reset, &QPushButton::clicked, this, &MainWindow::onPb_resetClicked);
    connect(ui->pb_equal, &QPushButton::clicked, this, &MainWindow::onPb_equalClicked);
    connect(ui->pb_power, &QPushButton::clicked, this, &MainWindow::onPb_powerClicked);
    connect(ui->pb_divide, &QPushButton::clicked, this, &MainWindow::onPb_divideClicked);
    connect(ui->pb_multiplicate, &QPushButton::clicked, this, &MainWindow::onPb_multiplicateClicked);
    connect(ui->pb_subtract, &QPushButton::clicked, this, &MainWindow::onPb_subtractClicked);
    connect(ui->pb_add, &QPushButton::clicked, this, &MainWindow::onPb_addClicked);
    connect(ui->pb_backspace, &QPushButton::clicked, this, &MainWindow::onPb_backspaceClicked);
    connect(ui->pb_negate, &QPushButton::clicked, this, &MainWindow::onPb_negateClicked);
    connect(ui->pb_point, &QPushButton::clicked, this, &MainWindow::onPb_pointClicked);
    connect(ui->pb_nine, &QPushButton::clicked, this, &MainWindow::onPb_nineClicked);
    connect(ui->pb_eight, &QPushButton::clicked, this, &MainWindow::onPb_eightClicked);
    connect(ui->pb_seven, &QPushButton::clicked, this, &MainWindow::onPb_sevenClicked);
    connect(ui->pb_six, &QPushButton::clicked, this, &MainWindow::onPb_sixClicked);
    connect(ui->pb_five, &QPushButton::clicked, this, &MainWindow::onPb_fiveClicked);
    connect(ui->pb_four, &QPushButton::clicked, this, &MainWindow::onPb_fourClicked);
    connect(ui->pb_three, &QPushButton::clicked, this, &MainWindow::onPb_threeClicked);
    connect(ui->pb_two, &QPushButton::clicked, this, &MainWindow::onPb_twoClicked);
    connect(ui->pb_one, &QPushButton::clicked, this, &MainWindow::onPb_oneClicked);
    connect(ui->pb_zero, &QPushButton::clicked, this, &MainWindow::onPb_zeroClicked);
    ui->l_result->setText("0");
    ui->l_memory->setText("");
    ui->l_formula->setText("");
}

MainWindow::~MainWindow() {
    delete ui;
}

QString RemoveTrailingZeroes(const QString &text) {
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text[i] != '0') {
            return text.mid(i);
        }
    }
    return "";
}

QString NormalizeNumber(const QString &text) {
    if (text.isEmpty()) {
        return "0";
    }
    if (text.startsWith('.')) {
        return NormalizeNumber("0" + text);
    }
    if (text == "-" || text == "-0") {
        return "0";
    }
    if (text.startsWith('-')) {
        return "-" + NormalizeNumber(text.mid(1));
    }
    if (text.startsWith('0') && !text.startsWith("0.")) {
        return NormalizeNumber(RemoveTrailingZeroes(text));
    }
    return text;
}

QString OpToString(Operation op) {
    switch(op) {
        case Operation::NO_OPERATION: return "";
        case Operation::ADDITION: return "+";
        case Operation::SUBTRACTION: return "−";
        case Operation::MULTIPLICATION: return "×";
        case Operation::DIVISION: return "÷";
        case Operation::POWER: return "^";
    }
    return "";
}

void MainWindow::SetText(const QString &text) {
    QString normalized = NormalizeNumber(text);
    input_number_ = normalized;
    ui->l_result->setText(input_number_);
    active_number_ = input_number_.toDouble();
}

void MainWindow::AddText(const QString &suffix) {
    input_number_ += suffix;
    if (current_operation_ == Operation::NO_OPERATION) {
        ui->l_formula ->setText("");
    }
    SetText(input_number_);
}

void MainWindow::SetOperation(Operation op) {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        input_number_ = "";
    }
    current_operation_ = op;
    ui->l_formula->setText(QString("%1 %2")
                               .arg(calculator_.GetNumber())
                               .arg(OpToString(current_operation_)));
}

void MainWindow::onPb_zeroClicked() {
    AddText("0");
}

void MainWindow::onPb_oneClicked() {
    AddText("1");
}

void MainWindow::onPb_twoClicked() {
    AddText("2");
}

void MainWindow::onPb_threeClicked() {
    AddText("3");
}

void MainWindow::onPb_fourClicked() {
    AddText("4");
}

void MainWindow::onPb_fiveClicked() {
    AddText("5");
}

void MainWindow::onPb_sixClicked() {
    AddText("6");
}

void MainWindow::onPb_sevenClicked() {
    AddText("7");
}

void MainWindow::onPb_eightClicked() {
    AddText("8");
}

void MainWindow::onPb_nineClicked() {
    AddText("9");
}

void MainWindow::onPb_pointClicked() {
    if (input_number_.contains(".")) {
        return;
    }
    AddText(".");
}

void MainWindow::onPb_negateClicked() {
    if (input_number_.isEmpty()) {
        return;
    }
    if (input_number_.contains("-")) {
        SetText(input_number_.mid(1));
    } else {
        input_number_.push_front("-");
        SetText(input_number_);
    }
}

void MainWindow::onPb_backspaceClicked() {
    if (input_number_.isEmpty()) {
        return;
    }
    input_number_.chop(1);
    SetText(input_number_);
}

void MainWindow::onPb_addClicked() {
    SetOperation(Operation::ADDITION);
}

void MainWindow::onPb_subtractClicked() {
    SetOperation(Operation::SUBTRACTION);
}

void MainWindow::onPb_multiplicateClicked() {
    SetOperation(Operation::MULTIPLICATION);
}

void MainWindow::onPb_divideClicked() {
    SetOperation(Operation::DIVISION);
}

void MainWindow::onPb_powerClicked() {
    SetOperation(Operation::POWER);
}

void MainWindow::onPb_equalClicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        return;
    }
    ui->l_formula->setText(QString("%1 %2 %3 =")
                                 .arg(calculator_.GetNumber())
                                 .arg(OpToString(current_operation_))
                                 .arg(active_number_));
    switch (current_operation_) {
        case Operation::ADDITION: calculator_.Add(active_number_); break;
        case Operation::SUBTRACTION: calculator_.Sub(active_number_); break;
        case Operation::MULTIPLICATION: calculator_.Mul(active_number_); break;
        case Operation::DIVISION: calculator_.Div(active_number_); break;
        case Operation::POWER: calculator_.Pow(active_number_); break;
        case Operation::NO_OPERATION:; break;
    }
    active_number_ = calculator_.GetNumber();
    ui->l_result->setText(QString::number(active_number_));
    input_number_ = "";
    current_operation_ = Operation::NO_OPERATION;
}

void MainWindow::onPb_resetClicked() {
    current_operation_ = Operation::NO_OPERATION;
    ui->l_formula->setText("");
    SetText("");
}

void MainWindow::onPb_mem_saveClicked() {
    mem_number_ = active_number_;
    has_mem_ = true;
    ui->l_memory->setText("M");
}

void MainWindow::onPb_mem_clearClicked() {
    if (!has_mem_) {
        return;
    }
    has_mem_ = false;
    ui->l_memory->setText("");
}

void MainWindow::onPb_mem_recallClicked() {
    if (!has_mem_) {
        return;
    }
    active_number_ = mem_number_;
    if (current_operation_ == Operation::NO_OPERATION) {
        ui->l_formula ->setText("");
    }
    ui->l_result->setText(QString::number(mem_number_));
    input_number_ = "";
}

