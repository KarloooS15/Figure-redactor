#include "geometryobject.h"

QRectF GeometryObject::getPropertyResize(qreal new_value, Qt::Orientation dimension) const{
    QSizeF dimensions = size.size();
    if (haveConstraint()){
        dimensions = QSizeF(new_value, new_value);
    } else if (dimension == Qt::Horizontal){
        if (!getChildrens().empty() && size.width() > 0){
            dimensions.setHeight(size.height() * (new_value/size.width()));
        }
        dimensions.setWidth(new_value);
    } else {
        if (!getChildrens().empty() && size.height() > 0){
            dimensions.setWidth(size.width() * (new_value/size.height()));
        }
        dimensions.setHeight(new_value);
    }
    return QRectF(size.topLeft(), dimensions);
}
