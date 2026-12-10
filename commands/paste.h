#pragma once
#include "command.h"
#include "selectcollect.h"
#include <QRectF>

class Factory;
class QClipboard;

class Paste: public Command{
private:
    Container& state;
    const Factory& factory;
    const QClipboard& clipboard;
    QRectF borders;
    SelectCollector select_collector;
    std::size_t first_position = 0;

public:
    Paste(Container& state, const Factory& factory, const QClipboard& clipboard, const QRectF& borders);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;

};