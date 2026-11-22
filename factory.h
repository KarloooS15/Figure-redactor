#pragma once
#include "objects.h"

class Factory{
public:
    virtual ~Factory() = default;
    virtual Object* createObject(const QString& code) const = 0;
    Object* readObject(QTextStream& stream) const;
};
