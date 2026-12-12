#include "MainWindow.h"

#include <QColor>
#include <QHeaderView>
#include <QLocale>
#include <QPalette>
#include <QTableWidgetItem>

#include <cmath>

const int DISPLAY_DECIMALS = 4;
const double DISPLAY_ZERO_TOLERANCE = 1e-10;
const double DEGREES_PER_RADIAN = 180.0 / PI;
const QColor ERROR_COLOR = QColor(220, 40, 40);

enum HistoryColumn {
    COLUMN_NUMBER,
    COLUMN_OPERATION,
    COLUMN_Z1,
    COLUMN_Z2_OR_N,
    COLUMN_RESULT
};

static QString formatNumber(double value)
{
    if (fabs(value) < DISPLAY_ZERO_TOLERANCE) {
        value = 0.0;
    }
    return QLocale().toString(value, 'f', DISPLAY_DECIMALS);
}

static QString formatComplex(Complex z)
{
    double im = z.im;
    if (fabs(im) < DISPLAY_ZERO_TOLERANCE) {
        im = 0.0;
    }
    if (im < 0.0) {
        return formatNumber(z.re) + " - " + formatNumber(-im) + "i";
    }
    return formatNumber(z.re) + " + " + formatNumber(im) + "i";
}

static QString formatTrigonometric(Complex z)
{
    if (isZeroComplex(z)) {
        return "0";
    }
    QString angle = formatNumber(argumentOf(z));
    return formatNumber(modulusOf(z)) + " · (cos " + angle + " + i sin " + angle + ")";
}

static QString formatAngle(double angleInRadians)
{
    return formatNumber(angleInRadians) + " rad = " + formatNumber(angleInRadians * DEGREES_PER_RADIAN) + "°";
}

static QString rootCountText(int count)
{
    if (count == 1) {
        return "1 pierwiastek";
    }
    if (count >= 2 && count <= 4) {
        return QString::number(count) + " pierwiastki";
    }
    return QString::number(count) + " pierwiastków";
}

static QString operationSymbol(Operation operation, int n)
{
    switch (operation) {
    case OP_ADD:
        return "z₁ + z₂";
    case OP_SUBTRACT:
        return "z₁ - z₂";
    case OP_MULTIPLY:
        return "z₁ · z₂";
    case OP_DIVIDE:
        return "z₁ / z₂";
    case OP_POWER:
        return "z₁<sup>" + QString::number(n) + "</sup>";
    case OP_ROOT:
        return "<sup>" + QString::number(n) + "</sup>√z₁";
    case OP_CONJUGATE:
        return "z₁*";
    case OP_MODULUS:
        return "|z₁|";
    case OP_ARGUMENT:
        return "arg z₁";
    default:
        return "";
    }
}

static QString formatResultSummary(Operation operation, CalcResult result)
{
    if (!result.ok) {
        return QString("Błąd: ") + result.errorText;
    }
    if (result.isReal) {
        if (operation == OP_ARGUMENT) {
            return formatAngle(result.realValue);
        }
        return formatNumber(result.realValue);
    }
    QString summary = formatComplex(result.values[0]);
    for (int k = 1; k < result.count; k++) {
        summary += ";   " + formatComplex(result.values[k]);
    }
    return summary;
}

static QString formatSecondOperand(Operation operation, Complex z2, int n)
{
    if (operation == OP_ADD || operation == OP_SUBTRACT || operation == OP_MULTIPLY || operation == OP_DIVIDE) {
        return formatComplex(z2);
    }
    if (operation == OP_POWER || operation == OP_ROOT) {
        return "n = " + QString::number(n);
    }
    return "-";
}

MainWindow::MainWindow(QWidget* parent) : QWidget(parent)
{
    ui.setupUi(this);
    historyCount = 0;

    setupOperationButtons();
    setupHistoryTable();

    connect(ui.btnClearHistory, &QPushButton::clicked, this, &MainWindow::onClearHistoryClicked);
}

void MainWindow::setupOperationButtons()
{
    operationButtons = new QButtonGroup(this);
    operationButtons->addButton(ui.btnAdd, OP_ADD);
    operationButtons->addButton(ui.btnSubtract, OP_SUBTRACT);
    operationButtons->addButton(ui.btnMultiply, OP_MULTIPLY);
    operationButtons->addButton(ui.btnDivide, OP_DIVIDE);
    operationButtons->addButton(ui.btnPower, OP_POWER);
    operationButtons->addButton(ui.btnRoot, OP_ROOT);
    operationButtons->addButton(ui.btnConjugate, OP_CONJUGATE);
    operationButtons->addButton(ui.btnModulus, OP_MODULUS);
    operationButtons->addButton(ui.btnArgument, OP_ARGUMENT);

    connect(operationButtons, &QButtonGroup::idClicked, this, &MainWindow::onOperationClicked);
}

void MainWindow::setupHistoryTable()
{
    QHeaderView* header = ui.tableHistory->horizontalHeader();
    header->setSectionResizeMode(COLUMN_NUMBER, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(COLUMN_OPERATION, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(COLUMN_Z1, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(COLUMN_Z2_OR_N, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(COLUMN_RESULT, QHeaderView::Stretch);
}

Complex MainWindow::readZ1()
{
    return makeComplex(ui.spinZ1Re->value(), ui.spinZ1Im->value());
}

Complex MainWindow::readZ2()
{
    return makeComplex(ui.spinZ2Re->value(), ui.spinZ2Im->value());
}




void MainWindow::onOperationClicked(int id)
{
    Operation operation = (Operation)id;
    Complex z1 = readZ1();
    Complex z2 = readZ2();
    int n = ui.spinN->value();

    CalcResult result = calculate(operation, z1, z2, n);

    showResult(operation, n, result);
    addToHistory(operation, z1, z2, n, result);
}




void MainWindow::showResult(Operation operation, int n, CalcResult result)
{
    if (!result.ok) {
        showError(result.errorText);
    } else if (result.isReal) {
        showRealResult(operation, result);
    } else if (operation == OP_ROOT) {
        showRootsResult(n, result);
    } else {
        showComplexResult(operation, n, result);
    }
}

void MainWindow::showComplexResult(Operation operation, int n, CalcResult result)
{
    setErrorColor(false);
    Complex value = result.values[0];
    ui.labelResult->setText(operationSymbol(operation, n) + " = " + formatComplex(value));
    ui.labelResultDetails->setText("Postać trygonometryczna:  " + formatTrigonometric(value));
}

void MainWindow::showRealResult(Operation operation, CalcResult result)
{
    setErrorColor(false);
    if (operation == OP_ARGUMENT) {
        ui.labelResult->setText(operationSymbol(operation, 0) + " = " + formatAngle(result.realValue));
        ui.labelResultDetails->setText("Kąt między dodatnią półosią Re a wektorem liczby z₁");
    } else {
        ui.labelResult->setText(operationSymbol(operation, 0) + " = " + formatNumber(result.realValue));
        ui.labelResultDetails->setText("Odległość punktu z₁ od początku układu współrzędnych");
    }
}

void MainWindow::showRootsResult(int n, CalcResult result)
{
    setErrorColor(false);
    ui.labelResult->setText(operationSymbol(OP_ROOT, n) + ":  " + rootCountText(result.count));

    QString details;
    for (int k = 0; k < result.count; k++) {
        if (k > 0) {
            details += "<br>";
        }
        details += "w<sub>" + QString::number(k) + "</sub> = " + formatComplex(result.values[k])
                   + "   &nbsp;&nbsp;(" + formatTrigonometric(result.values[k]) + ")";
    }
    ui.labelResultDetails->setText(details);
}

void MainWindow::showError(const char* errorText)
{
    setErrorColor(true);
    ui.labelResult->setText(QString("Błąd: ") + errorText);
    ui.labelResultDetails->setText("");
}

void MainWindow::setErrorColor(bool isError)
{
    if (isError) {
        QPalette errorPalette = ui.labelResult->palette();
        errorPalette.setColor(QPalette::WindowText, ERROR_COLOR);
        ui.labelResult->setPalette(errorPalette);
    } else {
        ui.labelResult->setPalette(QPalette());
    }
}

void MainWindow::addToHistory(Operation operation, Complex z1, Complex z2, int n, CalcResult result)
{
    if (historyCount == MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; i++) {
            history[i - 1] = history[i];
        }
        historyCount = MAX_HISTORY - 1;
    }

    history[historyCount].operation = operation;
    history[historyCount].z1 = z1;
    history[historyCount].z2 = z2;
    history[historyCount].n = n;
    history[historyCount].result = result;
    historyCount++;

    refreshHistoryTable();
}

void MainWindow::refreshHistoryTable()
{
    ui.tableHistory->setRowCount(historyCount);
    for (int i = 0; i < historyCount; i++) {
        HistoryEntry entry = history[i];
        ui.tableHistory->setItem(i, COLUMN_NUMBER, new QTableWidgetItem(QString::number(i + 1)));
        ui.tableHistory->setItem(i, COLUMN_OPERATION, new QTableWidgetItem(OPERATION_NAMES[entry.operation]));
        ui.tableHistory->setItem(i, COLUMN_Z1, new QTableWidgetItem(formatComplex(entry.z1)));
        ui.tableHistory->setItem(i, COLUMN_Z2_OR_N,
                                 new QTableWidgetItem(formatSecondOperand(entry.operation, entry.z2, entry.n)));
        QTableWidgetItem* resultItem = new QTableWidgetItem(formatResultSummary(entry.operation, entry.result));
        resultItem->setToolTip(resultItem->text());
        ui.tableHistory->setItem(i, COLUMN_RESULT, resultItem);
    }
    ui.tableHistory->scrollToBottom();
}

void MainWindow::onClearHistoryClicked()
{
    historyCount = 0;
    refreshHistoryTable();
}
