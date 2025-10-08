#include "PlayingField.h"

#include <QList>
#include <QPair>
#include <QRandomGenerator>
#include <QQueue>
#include <QVariant>

#include <QDebug>

PlayingField::PlayingField()
    : myScore(0)
{
}

PlayingField::~PlayingField()
{
}

int PlayingField::rowCount (const QModelIndex& anIndex) const
{
    (void)anIndex;
    return 9;
}

int PlayingField::columnCount (const QModelIndex& anIndex) const
{
    (void)anIndex;
    return 9;
}

QVariant PlayingField::data(const QModelIndex& anIndex, int aRole) const
{
    switch (aRole)
    {
    case Qt::DisplayRole:
        return QString("%1, %2").arg(anIndex.column()).arg(anIndex.row());
    default:
        break;
    }
    return QVariant();
}

int& PlayingField::score()
{
    return myScore;
}

void PlayingField::setScore(const int aValue)
{
    myScore = aValue;
    emit scoreChanged();
}

void PlayingField::fillRandomCells()
{
    beginResetModel();
    int newSize = 0;
    if (myFilledCells.size() == 0)
    {
        newSize = 10;
    }
    else {
        newSize = myFilledCells.size() + 3;
    }

    while (myFilledCells.size() < newSize && myFilledCells.size() < columnCount()*rowCount())
    {
        int aRow = QRandomGenerator::global()->bounded(rowCount());
        int aColumn = QRandomGenerator::global()->bounded(columnCount());

        if (isEmptyCell(aRow, aColumn))
        {
            myFilledCells.insert({aRow, aColumn}, generateRandomColor());
            if (myFilledCells.size() > 4)
            {
                // check lines
            }
        }
    }
    emit dataChanged(index(0, 0), index(rowCount() - 1, columnCount() - 1));
    endResetModel();
}

QColor PlayingField::getColor(int aRowIndex, int aColumnIndex)
{
    auto anIter = myFilledCells.find({aRowIndex, aColumnIndex});
    return anIter == myFilledCells.end() ? QColor("transparent") : anIter.value();
}

QColor PlayingField::generateRandomColor()
{
    const QList<QColor> aColors = {"#8B0000", "#0000CD", "#008000", "#8B008B"};
    int anIndex = QRandomGenerator::global()->bounded(aColors.size());
    return aColors[anIndex];
}

bool PlayingField::isEmptyCell(int aRowIndex, int aColumnIndex)
{
    return myFilledCells.find({aRowIndex, aColumnIndex}) == myFilledCells.end() ? true : false;
}

QList<QVariant> PlayingField::findWay(int aFirstRowIndex, int aFirstColumnIndex,
                                      int aSecondRowIndex, int aSecondColumnIndex)
{
    QPair<int, int> aFirstCell(aFirstRowIndex, aFirstColumnIndex);
    QPair<int, int> aSecondCell(aSecondRowIndex, aSecondColumnIndex);

    QQueue<QPair<int, int>> aCellsQueue;
    QSet<QPair<int, int>> aCheckedCells;
    QList<QVariant> aWay;
    QVector<QVector<QPair<int, int>>> aFromArray;
    aFromArray.resize(9);
    for (auto& anElem : aFromArray)
    {
        anElem.resize(9);
    }

    aCheckedCells.insert(aFirstCell);
    aCellsQueue.push_back(aFirstCell);

    while (!aCellsQueue.isEmpty()) {
        QPair<int, int> aCurCell = aCellsQueue.front();
        if (aCurCell == aSecondCell)
        {
            break;
        }

        QVector<QPair<int, int>> aNeighbours;
        findNeighbours(aCurCell, aNeighbours);
        if (aNeighbours.empty())
        {
            aCellsQueue.pop_front();
            continue;
        }

        for (auto anElem : aNeighbours)
        {
            if (aCheckedCells.find(anElem) == aCheckedCells.end())
            {
                aCellsQueue.push_back(anElem);
                aCheckedCells.insert(anElem);
                aFromArray[anElem.first][anElem.second] = aCurCell;
            }
        }
        aCellsQueue.pop_front();
    }

    QPair<int, int> anEnd = aFromArray[aSecondCell.first][aSecondCell.second];
    while(anEnd.first != 0 && anEnd.second != 0)
    {
        aWay.append({anEnd.first, anEnd.second});
        anEnd = aFromArray[anEnd.first][anEnd.second];
    }

    return aWay;
}

void PlayingField::findNeighbours(QPair<int, int> aCurrentCell, QVector<QPair<int, int>>& aNeighbours)
{
    if (aCurrentCell.first != 0)
    {
        if (isEmptyCell(aCurrentCell.first - 1, aCurrentCell.second))
        {
            aNeighbours.push_back({aCurrentCell.first - 1, aCurrentCell.second});
        }
    }
    if (aCurrentCell.first != columnCount() - 1)
    {
        if (isEmptyCell(aCurrentCell.first + 1, aCurrentCell.second))
        {
            aNeighbours.push_back({aCurrentCell.first + 1, aCurrentCell.second});
        }
    }
    if (aCurrentCell.second != 0)
    {
        if (isEmptyCell(aCurrentCell.first, aCurrentCell.second - 1))
        {
            aNeighbours.push_back({aCurrentCell.first, aCurrentCell.second - 1});
        }
    }
    if (aCurrentCell.second != rowCount() - 1)
    {
        if (isEmptyCell(aCurrentCell.first, aCurrentCell.second + 1))
        {
            aNeighbours.push_back({aCurrentCell.first, aCurrentCell.second + 1});
        }
    }
}

void PlayingField::insertBall(int aRowIndex, int aColumnIndex, QColor aColor)
{
    QPair<int, int> aTargetCell = {aRowIndex, aColumnIndex};
    auto anIter = myFilledCells.find(aTargetCell);
    if (anIter == myFilledCells.end())
    {
        myFilledCells.insert(aTargetCell, aColor);
        emit dataChanged(index(0, 0), index(rowCount() - 1, columnCount() - 1));
    }
    // TO DO check lines
}

QColor PlayingField::removeBall(int aRowIndex, int aColumnIndex)
{
    QPair<int, int> aCell = {aRowIndex, aColumnIndex};
    auto anIter = myFilledCells.find(aCell);
    if (anIter != myFilledCells.end())
    {
        QColor aColor = anIter.value();
        myFilledCells.erase(anIter);
        emit dataChanged(index(0, 0), index(rowCount() - 1, columnCount() - 1));
        return aColor;
    }
}
