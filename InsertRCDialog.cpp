#include "InsertRCDialog.h"

InsertRCDialog::InsertRCDialog(int dialogType, QWidget *parent)
    : QDialog(parent)
{
    setupUi(this);
    setFixedSize(sizeHint());
    if (dialogType == InsertRows)
    {
        setWindowTitle("Insert Rows");
    }
    else if (dialogType == InsertColumns)
    {
        setWindowTitle("Insert Columns");
    }
}
