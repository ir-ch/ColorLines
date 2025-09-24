#include "PlayingField.h"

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
