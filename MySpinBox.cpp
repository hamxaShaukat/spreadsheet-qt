#include "MySpinBox.h"

MySpinBox::MySpinBox(QWidget *parent)
    : QDoubleSpinBox(parent)
{
    validator = new QRegularExpressionValidator(this);
    anotherSpinBox = 0;
    originalValue = initialValueOfAspectRatio = 0;
    unit = Pixel;
    setValue(0.0);
    keepAspectRatio = false;
    connect(this, SIGNAL(editingFinished()), this, SLOT(syncronizeSpinBoxes()));
}

void MySpinBox::stepBy(int steps)
{
    if (unit == Pixel)
    {
        setValue(value()+steps*singleStep());
    }
    else if (unit == Percent)
    {
        setValue(value()+steps*originalValue/100.0);
    }
    syncronizeSpinBoxes();
}

QValidator::State MySpinBox::validate(QString &text, int &pos) const
{
    if (unit == Pixel)
    {
        validator -> setRegularExpression(QRegularExpression("[1-9][0-9]{0,}"));
    }
    else if (unit == Percent)
    {
        validator -> setRegularExpression(QRegularExpression("[1-9][0-9]{0,}\\.{0,1}[0-9]{0,2}"));
    }
    return validator->validate(text, pos);
}

double MySpinBox::valueFromText(const QString &text) const
{
    if (unit == Pixel)
    {
        return text.toDouble();
    }
    else
    {
        return text.toDouble()*originalValue/100;
    }
}

QString MySpinBox::textFromValue(double value) const
{
    if (unit == Pixel)
    {
        return QString::number(static_cast<int>(value));
    }
    else
    {
        return QString::number(value*100/originalValue);
    }
}

void MySpinBox::syncronizeSpinBoxes()
{
    if (keepAspectRatio)
    {
        anotherSpinBox -> setValue(value()/initialValueOfAspectRatio
                                 *anotherSpinBox->getInitialValueOfAspectRatio());
    }
}

