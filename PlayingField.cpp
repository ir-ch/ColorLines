#include "PlayingField.h"

#include <QList>
#include <QRandomGenerator>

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
