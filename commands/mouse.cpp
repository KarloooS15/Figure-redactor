#include "mouse.h"

bool MouseCommand::move(const QPointF& new_position){
    d = new_position-last_position;
    if (d.isNull()){
        return false;
    }
    bool execute_flag = execute();
    d = {};
    if (execute_flag){
        last_position = new_position;
    }
    return execute_flag;
}