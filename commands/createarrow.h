#pragma once
#include "command.h"
#include "selectcollect.h"
#include <QUuid>

class CreateArrow: public Command{
private:
    Container& state;
    QUuid start_id;
    QUuid end_id;
    bool bidirection_flag;
    std::size_t pos = 0;
    SelectCollector select_collector;

public:
    CreateArrow(Container& state, const QUuid& start_id, const QUuid& end_id, bool bidirection_flag);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;

};