#pragma once
#include <QTableWidget>
#include <QTableWidgetSelectionRange>
#include "Graphic.h"
#include <QMessageBox>
#include <QList>
#include<QtAlgorithms>
#include <QVector>

#include <QRegularExpressionValidator>
#include<QRegularExpression>

class QUndoStack;
class QMimeData;
class TableSort;
using namespace std;
#define GRAPHIC_TYPE "Graphic"
#define CELL_TYPE    "Cell"

class Table : public QTableWidget
{
    Q_OBJECT

public:
    Table(QWidget* = 0);

    void newSheet(int = 10, int = 10);
    bool writeSheet(const QString&);
    bool readSheet(const QString&);


    QString getItemText(int, int, int = Qt::DisplayRole) const;

    QString getCurrentItemText(int = Qt::DisplayRole) const;

    QString getItemsText(const QTableWidgetSelectionRange&, int = Qt::DisplayRole) const;

    bool setItemText(int, int, const QString &);

    QByteArray getItemInByteArray(int, int) const;

    QByteArray getItemsInByteArray(const QTableWidgetSelectionRange&) const;

    int getItemEditor(int, int) const;

    bool setItemEditor(int, int, int);

    QString getCurrentItemLocation() const;

    QFont getItemFont(int, int) const;

    void setItemFont(int, int, const QFont&);

    int getItemAlignment(int, int) const;

    void setItemAlignment(int, int, int);

    QBrush getItemBackground(int, int) const;

    void setItemBackground(int, int, const QBrush&);

    QBrush getItemForeground(int, int) const;

    void setItemForeground(int, int, const QBrush&);

    Graphic* getGraphic(int) const;

    Graphic* getSelectedGraphic() const;

    QByteArray getGraphicInByteArray(const Graphic*) const;

    Graphic* createGraphic(int) const;

    int getGraphicCount() const;

    void deleteGraphic(int);

    void deleteGraphic(Graphic*);

    void addGraphic(Graphic*);

    void findNext(QString&, Qt::CaseSensitivity, int);

    void findPrevious(QString&, Qt::CaseSensitivity, int);

    void sort(TableSort);

    void insertRows(int, int);

    void insertColumns(int, int);

    void deleteContents(const QTableWidgetSelectionRange&);

    void deleteEntireRows(int, int);

    void deleteEntireColumns(int, int);

    void cut(QMimeData&);

    void copy(QMimeData&);

    bool paste(const QMimeData&, int, int);


    static void encodePosition(QString&, int);

    static void encodePosition(QString&, int, int);

    static void encodeRange(QString&, QTableWidgetSelectionRange);

    static bool decodePosition(QString, int&, int&);

    static bool decodeRange(QString, QTableWidgetSelectionRange&);

    QUndoStack* getUndoStack() const;

    QTableWidgetSelectionRange getSelectedRange();

    enum {InsertAfter, InsertBefore};

    enum {FindInFormula, FindInDisplayText};

    enum {EditorRole = 32};

    enum {TextLineEditor=0, DateEditor, TimeEditor, IntegerEditor, DecimalEditor};

    enum {ImageType};

public slots:

    void selectAll();

    void selectCurrentRow();

    void selectCurrentColumn();

private slots:

    void someThingChanged();

    void graphicDraggedSlot(Graphic*, QPoint, QPoint);

    void graphicResizedSlot(Graphic*, QSize, QSize, Graphic::BoundaryPosition);

    void graphicSelectedSlot(Graphic*);

signals:

    void userChangedItemDataSignal(int, int, QString&, QString&);

    void graphicContextMenuSignal(QPoint);

    void modified();

protected:

    void paintEvent(QPaintEvent*);

    void mousePressEvent(QMouseEvent*);

private:

    enum {Selected, Changed};

    enum {MagicWord = 0x93FE584F};

    void adjustHorizontalHeader();

    QTableWidgetItem* createGetItem(int, int);

    QUndoStack *undoStack;

    QList<Graphic*> graphics;

    Graphic* selectedGraphic;
};

class TableSort
{
public:

    enum SortDirection {SortRows, SortColumns};

    TableSort(const QTableWidgetSelectionRange&, const QList<int>&,
              const QList<bool>&, SortDirection,
              Qt::CaseSensitivity, const QString&);

    bool operator()(int, int) const;

    void setTable(Table *t)
    {
        table = t;
    }
    QTableWidgetSelectionRange getRange() const
    {
        return range;
    }
    SortDirection getSortDirection() const
    {
        return sortDirection;
    }

private:

    Table *table;

    QTableWidgetSelectionRange range;

    QList<int> sortKeys;

    QList<bool> ascending;

    SortDirection sortDirection;

    Qt::CaseSensitivity caseSensitivity;

    QStringList customOrder;

    int compare(const QString&, const QString&) const;
};

