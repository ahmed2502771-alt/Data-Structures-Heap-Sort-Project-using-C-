#include "HeapSort.h"

#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QColor>
#include <QFont>
#include <QPen>
#include <QBrush>
#include <QString>
#include <cmath>
#include <vector>

void HeapSort::showStep()
{
    if (steps.empty())
        return;

    const Step& step = steps[currentStep];

    scene->clear();

    drawArray(step);
    drawTree(step);

    QString message = QString("Step %1 / %2    Heap Size: %3")
        .arg(currentStep + 1)
        .arg(steps.size())
        .arg(step.heapSize);

    ui.statusLabel->setText(message);
}

void HeapSort::drawArray(const Step& step)
{
    int x = 30;
    int y = 25;
    int boxWidth = 45;
    int boxHeight = 40;

    QFont font;
    font.setPointSize(11);

    for (int i = 0; i < (int)step.values.size(); i++)
    {
        QColor color = Qt::white;

        if (i >= step.heapSize)
            color = QColor(120, 210, 120);
        else if (i == step.first || i == step.second)
            color = QColor(255, 170, 80);
        else
            color = QColor(120, 180, 240);

        scene->addRect(x, y, boxWidth, boxHeight,
                       QPen(Qt::black), QBrush(color));

        QGraphicsTextItem *number =
            scene->addText(QString::number(step.values[i]), font);

        number->setPos(x + 10, y + 8);

        x += boxWidth + 8;
    }
}

void HeapSort::drawTree(const Step& step)
{
    int n = step.heapSize;

    if (n <= 0)
        return;

    int startY = 150;
    int levelGap = 85;

    for (int i = 0; i < n; i++)
    {
        int level = (int)std::floor(std::log2(i + 1));
        int firstIndex = (1 << level) - 1;
        int position = i - firstIndex;
        int nodesAtLevel = 1 << level;

        int horizontalGap = 700 / (nodesAtLevel + 1);
        int x = 50 + (position + 1) * horizontalGap;
        int y = startY + level * levelGap;

        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n)
        {
            int childLevel = level + 1;
            int childFirst = (1 << childLevel) - 1;
            int childPosition = left - childFirst;
            int childGap = 700 / ((1 << childLevel) + 1);
            int childX = 50 + (childPosition + 1) * childGap;
            int childY = startY + childLevel * levelGap;

            scene->addLine(x, y + 20, childX, childY + 20);
        }

        if (right < n)
        {
            int childLevel = level + 1;
            int childFirst = (1 << childLevel) - 1;
            int childPosition = right - childFirst;
            int childGap = 700 / ((1 << childLevel) + 1);
            int childX = 50 + (childPosition + 1) * childGap;
            int childY = startY + childLevel * levelGap;

            scene->addLine(x, y + 20, childX, childY + 20);
        }

        QColor color = QColor(120, 180, 240);

        if (i == step.first || i == step.second)
            color = QColor(255, 170, 80);

        scene->addEllipse(x - 20, y, 40, 40,
                          QPen(Qt::black), QBrush(color));

        QGraphicsTextItem *number =
            scene->addText(QString::number(step.values[i]));

        number->setPos(x - 10, y + 8);
    }
}