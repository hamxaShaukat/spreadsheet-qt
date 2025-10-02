#pragma once
#include<QRegularExpressionValidator>
#include <QSpinBox>
#include<QRegularExpression>


class QRegExpValidator;

class QRegularExpressionValidator;

class MySpinBox : public QDoubleSpinBox
{
    Q_OBJECT

public:

    MySpinBox(QWidget* = 0);

    void stepBy(int);

    QRegularExpressionValidator::State validate(QString&, int&) const;

    void setAnotherSpinBox(MySpinBox *asb)
    {
        anotherSpinBox = asb;
    }

    int getInitialValueOfAspectRatio() const
    {
        return initialValueOfAspectRatio;
    }

    void setInitialValueOfAspectRatio(int i)
    {
        initialValueOfAspectRatio = i;
    }

    int getOriginalValue() const
    {
        return originalValue;
    }

    void setOriginalValue(int i)
    {
        originalValue = initialValueOfAspectRatio = i;
    }

    void setKeepAspectRatio (bool kar)
    {
        keepAspectRatio = kar;
    }

    void setUnit(int u)
    {
        unit = u; setValue(value());
    }

    enum {Pixel, Percent};

protected:

    double valueFromText(const QString&) const;

    QString textFromValue(double) const;

private slots:

    void syncronizeSpinBoxes();

private:

    MySpinBox *anotherSpinBox;

    int initialValueOfAspectRatio;

    int originalValue;

    int unit;

    bool keepAspectRatio;

    QRegularExpressionValidator *validator;
};
