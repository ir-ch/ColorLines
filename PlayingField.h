#ifndef PLAYINGFIELD_H
#define PLAYINGFIELD_H

#include <QAbstractTableModel>
#include <QColor>
#include <QMap>
#include <QPair>

#define Cell QPair<int, int>

class PlayingField : public QAbstractTableModel
{
    Q_OBJECT

    Q_PROPERTY(unsigned int score READ score WRITE setScore NOTIFY scoreChanged)

public:
    PlayingField();

    ~PlayingField();

    int rowCount (const QModelIndex& = QModelIndex()) const override;

    int columnCount (const QModelIndex& = QModelIndex()) const override;

    QVariant data(const QModelIndex& anIndex, int aRole) const override;

    int& score();

    void setScore(const int aValue);

    Q_INVOKABLE void fillRandomCells();

    Q_INVOKABLE QColor getColor(int aRowIndex, int aColumnIndex);

    Q_INVOKABLE bool isEmptyCell(int aRowIndex, int aColumnIndex);

    Q_INVOKABLE QList<QVariant> findWay(int aFirstRowIndex,
                                        int aFirstColumnIndex,
                                        int aSecondRowIndex,
                                        int aSecondColumnIndex);

    Q_INVOKABLE void insertBall(int aRowIndex, int aColumnIndex, QColor aColor);

    Q_INVOKABLE QColor removeBall(int aRowIndex, int aColumnIndex);

protected:

    QColor generateRandomColor();

    void findNeighbours(QPair<int, int> aCurrentCell, QVector<QPair<int, int>>& aNeighbours);

signals:
    void scoreChanged();

private:
    int myScore;
    QMap<QPair<int, int>, QColor> myFilledCells;
};

#endif // PLAYINGFIELD_H
