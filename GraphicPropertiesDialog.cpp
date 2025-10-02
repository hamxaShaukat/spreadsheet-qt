#include <QtGui>
#include "GraphicPropertiesDialog.h"

GraphicPropertiesDialog::GraphicPropertiesDialog(const QSize &os, const QSize &scaledSize, QWidget *parent)
    : QDialog(parent),originalSize(os)
{
    setupUi(this);

    connect(keepAspectRatioCheckBox, SIGNAL(stateChanged(int)),this, SLOT(keepAspectRatioSlot(int)));
    connect(originalSizeCheckBox, SIGNAL(stateChanged(int)),this, SLOT(originalSizeSlot(int)));
    connect(unitComboBox, SIGNAL(currentIndexChanged(int)),this, SLOT(unitChangedSlot(int)));

    widthSpinBox->setAnotherSpinBox(heightSpinBox);
    heightSpinBox->setAnotherSpinBox(widthSpinBox);
    widthSpinBox->setOriginalValue(originalSize.width());
    heightSpinBox->setOriginalValue(originalSize.height());
    widthSpinBox->setValue(scaledSize.width());
    heightSpinBox->setValue(scaledSize.height());
}

void GraphicPropertiesDialog::keepAspectRatioSlot(int ar)
{
    bool keepAspectRatio = (ar == Qt::Checked) ? true : false;
    widthSpinBox -> setKeepAspectRatio(keepAspectRatio);
    heightSpinBox -> setKeepAspectRatio(keepAspectRatio);

    if (keepAspectRatio)
    {
        widthSpinBox -> setInitialValueOfAspectRatio(widthSpinBox->value());
        heightSpinBox -> setInitialValueOfAspectRatio(heightSpinBox->value());
    }
}

void GraphicPropertiesDialog::originalSizeSlot(int os)
{
    bool status = (os == Qt::Checked) ? false : true;
    widthSpinBox -> setEnabled(status);
    heightSpinBox -> setEnabled(status);
    unitComboBox -> setEnabled(status);
    keepAspectRatioCheckBox -> setEnabled(status);
}

void GraphicPropertiesDialog::unitChangedSlot(int newUnit)
{
    newUnit = (newUnit == 0) ? MySpinBox::Pixel : MySpinBox::Percent;
    widthSpinBox -> setUnit(newUnit);
    heightSpinBox -> setUnit(newUnit);
}

QSize GraphicPropertiesDialog::getModifiedSizeProperty() const
{
    if (originalSizeCheckBox -> isChecked())
    {
        return originalSize;
    }
    else
    {
        return QSize(widthSpinBox->value(), heightSpinBox->value());
    }
}

