#pragma once

#include <cmath>
#define PI 3.14159265358979323846

class Table;

class Calculator
{
public:
    static Calculator* calculator();

    static bool isFormula(const QString&);

    QString calculate(Table*, int, int);

private:
    int checkSyntax(const QString&, QString&, int);

    double calculateSentences(const QString&, int&);

    double calculateASentence(const QString&, int&);

    double evaluateFactor(const QString&, int&);

    double evaluateFunction(const QString&);

    int checkFunctionSyntax(const QString&, QString&);

    void deleteSpaces(QString&);

    void ignoreSpaces(const QString&, int&);

    bool isVariable(const QString&, int&);

    bool isRange(const QString&, int&);

    bool isNumber(const QString&, int&);

    bool isFunction(const QString&, int&);

    bool isOperator(const QString&, int&);

    bool isOpenParenthesis(const QString&, int&);

    bool isCloseParenthesis(const QString&, int&);

    int countParenthesis(const QString&);

    QString getNextArgumentOfFunction(const QString&, int&);

    double valueOfCell(const QString&);

    QList<double> extractData(const QStringList&, const QList<double>&);

    double degToRad(double angle)
    {
        return 180*angle/PI;
    }
    double radToDeg(double angle)
    {
        return PI*angle/180;
    }

    Calculator()
    {
        table = 0;
        currentRow = currentColumn = 0;
    }

    static Calculator *_calculator;

    Table *table;

    int currentRow;   

    int currentColumn;

    double func_sin(double);

    double func_cos(double);

    double func_tan(double);

    double func_cot(double);

    double func_fabs(double);

    double func_log(double);

    double func_log10(double);

    double func_sqrt(double);

    double func_pow(double, double);

    double func_row();

    double func_column();

    double func_pi();

    double func_sum(const QStringList&, const QList<double>&);

    double func_product(const QStringList&, const QList<double>&);

    double func_min(const QStringList&, const QList<double>&);

    double func_max(const QStringList&, const QList<double>&);

    double func_average(const QStringList&, const QList<double>&);

    double func_median(const QStringList&, const QList<double>&);

    double func_mode(const QStringList&, const QList<double>&);
};


