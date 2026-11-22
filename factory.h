#pragma once
#include "objects.h"

class Factory{
public:
    virtual Object* createObject(const QString& code) const = 0;
    Object* readObject(QTextStream& stream) const;
};
