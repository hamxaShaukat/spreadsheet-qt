#include <QtGui>
#include "PictureGraphic.h"
#include "Table.h"

PictureGraphic::PictureGraphic(QWidget *parent, const QImage &i)
    : Graphic(parent),
    image(i)
{
}

QSize PictureGraphic::sizeHint() const
{
    return image.size();
}

void PictureGraphic::drawInImage(QImage &outPutImage)
{
    outPutImage = image;
}

void PictureGraphic::writeOutYourSelf(QDataStream &outStream) const
{
    outStream << qint16(Table::ImageType)
              << image;
}

void PictureGraphic::readInYourSelf(QDataStream &inStream)
{
    inStream >> image;
}

QSize PictureGraphic::getOriginalSize() const
{
    return image.size();
}


