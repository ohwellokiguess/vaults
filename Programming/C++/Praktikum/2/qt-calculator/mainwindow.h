#pragma once

#include "calculator.h"

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

enum class Operation {
    NO_OPERATION,
    ADDITION,
    SUBTRACTION,
    MULTIPLICATION,
    DIVISION,
    POWER

};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private:
    void SetText(const QString& text);
    void AddText(const QString& suffix);
    void SetOperation(Operation op);

private slots:
    void onPb_zeroClicked();
    void onPb_oneClicked();
    void onPb_twoClicked();
    void onPb_threeClicked();
    void onPb_fourClicked();
    void onPb_fiveClicked();
    void onPb_sixClicked();
    void onPb_sevenClicked();
    void onPb_eightClicked();
    void onPb_nineClicked();

    void onPb_pointClicked();
    void onPb_negateClicked();
    void onPb_backspaceClicked();

    void onPb_addClicked();
    void onPb_subtractClicked();
    void onPb_multiplicateClicked();
    void onPb_divideClicked();
    void onPb_powerClicked();

    void onPb_equalClicked();
    void onPb_resetClicked();

    void onPb_mem_saveClicked();
    void onPb_mem_clearClicked();
    void onPb_mem_recallClicked();


private:
    Ui::MainWindow* ui;
    Calculator calculator_;
    QString input_number_;
    Number active_number_ = 0;
    Operation current_operation_ = Operation::NO_OPERATION;
    Number mem_number_ = 0;
    bool has_mem_ = false;
};
