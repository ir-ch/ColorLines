#ifndef PLAYINGFIELD_H
#define PLAYINGFIELD_H

#include <QAbstractTableModel>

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

signals:
    void scoreChanged();

private:
    int myScore;
};

#endif // PLAYINGFIELD_H
