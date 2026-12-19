#ifndef HEAPSORT_H
#define HEAPSORT_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <vector>
#include "HeapAlgorithm.h"
#include "ui_HeapSort.h"

class HeapSort : public QMainWindow
{
public:
    explicit HeapSort(QWidget* parent = nullptr);
    ~HeapSort();

private:
    Ui::HeapSortClass ui;
    QGraphicsScene* scene;

    std::vector<Step> steps;
    int currentStep;

    void loadArray();
    void nextStep();
    void reset();
    void showStep();
    void drawArray(const Step& step);
    void drawTree(const Step& step);
};

#endif#pragma once
