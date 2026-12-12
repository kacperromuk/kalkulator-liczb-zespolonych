#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QButtonGroup>
#include <QString>
#include <QWidget>

#include "ComplexMath.h"
#include "ui_MainWindow.h"

const int MAX_HISTORY = 50;

struct HistoryEntry {
    Operation operation;
    Complex z1;
    Complex z2;
    int n;
    CalcResult result;
};

class MainWindow : public QWidget {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void onOperationClicked(int id);
    void onClearHistoryClicked();

private:
    Ui::MainWindow ui;
    QButtonGroup* operationButtons;
    HistoryEntry history[MAX_HISTORY];
    int historyCount;

    void setupOperationButtons();
    void setupHistoryTable();
    Complex readZ1();
    Complex readZ2();
    void showResult(Operation operation, int n, CalcResult result);
    void showComplexResult(Operation operation, int n, CalcResult result);
    void showRealResult(Operation operation, CalcResult result);
    void showRootsResult(int n, CalcResult result);
    void showError(const char* errorText);
    void setErrorColor(bool isError);
    void addToHistory(Operation operation, Complex z1, Complex z2, int n, CalcResult result);
    void refreshHistoryTable();
};

#endif
