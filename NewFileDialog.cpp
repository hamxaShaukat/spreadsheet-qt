#include "NewFileDialog.h"

NewFileDialog::NewFileDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUi(this);
    setFixedSize(sizeHint());
}


