#include "HeapSort.h"

#include <QStringList>
#include <QMessageBox>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QRegularExpression>
#include <cmath>

HeapSort::HeapSort(QWidget *parent)
    : QMainWindow(parent), scene(new QGraphicsScene(this)), currentStep(0)
{
    ui.setupUi(this);

    ui.graphicsView->setScene(scene);

    connect(ui.loadButton, &QPushButton::clicked,
            this, [this]() { loadArray(); });

    connect(ui.nextButton, &QPushButton::clicked,
            this, [this]() { nextStep(); });

    connect(ui.resetButton, &QPushButton::clicked,
            this, [this]() { reset(); });
}

HeapSort::~HeapSort()
{
}

void HeapSort::loadArray()
{
    QString input = ui.inputLineEdit->text().trimmed();

    if (input.isEmpty())
    {
        QMessageBox::warning(this, "Input Error",
                             "Please enter some numbers.");
        return;
    }

    QStringList parts = input.split(
        QRegularExpression("\\s+"),
        Qt::SkipEmptyParts
    );

    if (parts.size() > 15)
    {
        QMessageBox::warning(this, "Input Error",
                             "Please enter no more than 15 numbers.");
        return;
    }

    std::vector<int> arr;

    for (const QString& part : parts)
    {
        bool ok;
        int number = part.toInt(&ok);

        if (!ok)
        {
            QMessageBox::warning(this, "Input Error",
                                 "Please enter integers only.");
            return;
        }

        arr.push_back(number);
    }

    steps = heapSort(arr);
    currentStep = 0;

    showStep();
}

void HeapSort::nextStep()
{
    if (steps.empty())
        return;

    if (currentStep < (int)steps.size() - 1)
    {
        currentStep++;
        showStep();
    }
    else
    {
        ui.statusLabel->setText("Sorting is complete!");
    }
}

void HeapSort::reset()
{
    if (steps.empty())
        return;

    currentStep = 0;
    showStep();
}